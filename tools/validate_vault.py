#!/usr/bin/env python3
"""Validate Markdown links and selected Obsidian/YAML conventions in a vault."""
from __future__ import annotations

import argparse
import re
import sys
import uuid
from collections import defaultdict
from pathlib import Path
from urllib.parse import unquote, urlsplit

try:
    import yaml
except ImportError:  # Keep the link checker usable if PyYAML is not installed.
    yaml = None


FENCE = re.compile(r"^\s{0,3}(`{3,}|~{3,})")
INLINE = re.compile(r"(`+)(.*?)\1", re.S)
MD_LINK = re.compile(r"!?\[[^\]\n]*\]\(\s*(?:<([^>]+)>|([^\s)]+))(?:\s+['\"].*?['\"])?\s*\)")
REF_DEF = re.compile(r"(?m)^\s{0,3}\[[^\]]+\]:\s*(?:<([^>]+)>|(\S+))")
WIKI = re.compile(r"!?\[\[([^\]\n]+)\]\]")
HTML_ATTR = re.compile(r"(?is)<(?:img|image|use|a)\b[^>]*?\b(?:src|href|xlink:href)\s*=\s*(?:\"([^\"]*)\"|'([^']*)'|([^\s>]+))")
FRONT = re.compile(r"\A---\s*\n(.*?)\n(?:---|\.\.\.)\s*(?:\n|\Z)", re.S)
UUID_KEY = "revision_problem_id"
SKIP_DIRS = {".git", ".obsidian", "templates", "template", "examples", "example"}


def clean_markdown(text: str) -> str:
    """Remove fenced and inline code while preserving line positions roughly."""
    out, fence_char, fence_len = [], None, 0
    for line in text.splitlines(keepends=True):
        m = FENCE.match(line)
        if fence_char is not None:
            if m and m.group(1)[0] == fence_char and len(m.group(1)) >= fence_len:
                fence_char = None
            out.append(" " * (len(line) - (1 if line.endswith("\n") else 0)) + ("\n" if line.endswith("\n") else ""))
        elif m:
            fence_char, fence_len = m.group(1)[0], len(m.group(1))
            out.append(" " * (len(line) - (1 if line.endswith("\n") else 0)) + ("\n" if line.endswith("\n") else ""))
        else:
            out.append(INLINE.sub(lambda x: " " * len(x.group(0)), line))
    return "".join(out)


def line_no(text: str, pos: int) -> int:
    return text.count("\n", 0, pos) + 1


def iter_targets(text: str):
    for regex, groups, kind in ((MD_LINK, (1, 2), "link"), (REF_DEF, (1, 2), "link"), (HTML_ATTR, (1, 2, 3), "html")):
        for m in regex.finditer(text):
            dest = next((m.group(g) for g in groups if m.group(g) is not None), "")
            yield dest, m.start(), kind
    for m in WIKI.finditer(text):
        val = m.group(1).split("|", 1)[0].strip()
        yield val, m.start(), "wiki"


def slug(s: str) -> str:
    s = s.casefold().strip()
    s = re.sub(r"[^\w\- ]", "", s, flags=re.UNICODE)
    return re.sub(r"-+", "-", re.sub(r"\s+", "-", s)).strip("-")


def headings(text: str) -> set[str]:
    result, counts = set(), defaultdict(int)
    for ln in text.splitlines():
        m = re.match(r"^\s{0,3}#{1,6}\s+(.+?)\s*#*\s*$", ln)
        if m:
            base = slug(re.sub(r"[`*_~]", "", m.group(1)))
            counts[base] += 1
            result.add(base if counts[base] == 1 else f"{base}-{counts[base]}")
    return result


class VaultValidator:
    def __init__(self, root: Path):
        self.root = root.resolve()
        self.files = [p for p in self.root.rglob("*") if p.is_file() and not any(part.startswith(".") or part.lower() in SKIP_DIRS for part in p.relative_to(self.root).parts[:-1]) and not p.name.startswith(".")]
        self.md_files = [p for p in self.files if p.suffix.lower() == ".md"]
        self.case_index = {str(p.relative_to(self.root)): p for p in self.files}
        self.md_cache = {}
        self.errors = []

    def read(self, path: Path) -> str:
        if path not in self.md_cache:
            try: self.md_cache[path] = path.read_text(encoding="utf-8")
            except (OSError, UnicodeError): self.md_cache[path] = ""
        return self.md_cache[path]

    def err(self, source: Path, ln: int, msg: str):
        self.errors.append(f"{source.relative_to(self.root)}:{ln}: {msg}")

    def resolve_case(self, base: Path, raw: str):
        """Resolve a path component-by-component to catch case errors on macOS."""
        want = (base / raw).resolve(strict=False)
        try: rel = want.relative_to(self.root)
        except ValueError: return None, None
        parts, actual = rel.parts, self.root
        for i, part in enumerate(parts):
            if not actual.exists() or not actual.is_dir(): return None, None
            names = {p.name: p for p in actual.iterdir()}
            if part in names: actual = names[part]
            else:
                match = next((p for p in names.values() if p.name.casefold() == part.casefold()), None)
                if match: return None, f"path case mismatch: `{raw}` (found `{match.name}`)"
                return None, None
        return actual, None

    def resolve_wiki(self, source: Path, target: str):
        target = unquote(target).strip()
        if not target: return source, ""
        if target.startswith("/"): target = target[1:]
        candidates = []
        direct = self.root / target
        if not Path(target).suffix: direct = direct.with_suffix(".md")
        candidates.extend([direct, source.parent / target])
        if not Path(target).suffix: candidates.append(source.parent / (target + ".md"))
        for c in candidates:
            found, case_err = self.resolve_case(c.parent, c.name) if c.parent.exists() else (None, None)
            if found and found.is_file(): return found, ""
            if case_err: return None, case_err
        # Obsidian also resolves a bare note name by basename anywhere in vault.
        if "/" not in target:
            matches = [p for p in self.md_files if p.stem.casefold() == Path(target).stem.casefold()]
            if len(matches) == 1: return matches[0], ""
            if len(matches) > 1: return None, f"ambiguous wiki link `{target}`"
        return None, f"missing wiki target `{target}`"

    def check_link(self, source: Path, raw: str, ln: int, wiki=False):
        raw = unquote(raw.strip())
        if not raw or raw.startswith("#"): 
            if raw.startswith("#"):
                if re.sub(r"-+", "-", raw[1:].casefold()) not in headings(self.read(source)): self.err(source, ln, f"missing anchor `{raw}`")
            return
        if raw.startswith("//") or urlsplit(raw).scheme: return
        pathpart, _, anchor = raw.partition("#")
        pathpart = pathpart.split("?", 1)[0]
        if wiki:
            target, problem = self.resolve_wiki(source, pathpart)
        else:
            target, problem = self.resolve_case(source.parent, pathpart)
            if target is not None and not target.is_file(): target = None
            # Markdown links commonly omit .md; support explicit file only to avoid guessing.
            if target is None and not problem: problem = f"missing target `{pathpart}`"
        if problem: self.err(source, ln, problem); return
        if target is None: self.err(source, ln, f"missing target `{pathpart}`"); return
        if anchor and target.suffix.lower() == ".md" and re.sub(r"-+", "-", anchor.casefold()) not in headings(self.read(target)):
            self.err(source, ln, f"missing anchor `#{anchor}` in `{target.relative_to(self.root)}`")

    def check_yaml(self, path: Path, text: str):
        m = FRONT.match(text)
        if not m: return
        if yaml is None:
            self.err(path, 1, "PyYAML unavailable; cannot validate frontmatter")
            return
        class Loader(yaml.SafeLoader): pass
        def construct_mapping(loader, node, deep=False):
            mapping = {}
            for key_node, value_node in node.value:
                key = loader.construct_object(key_node, deep=deep)
                if key in mapping: raise ValueError(f"duplicate YAML key `{key}`")
                mapping[key] = loader.construct_object(value_node, deep=deep)
            return mapping
        Loader.add_constructor(yaml.resolver.BaseResolver.DEFAULT_MAPPING_TAG, construct_mapping)
        try: data = yaml.load(m.group(1), Loader=Loader)
        except Exception as e:
            self.err(path, 1, f"invalid YAML frontmatter: {e}"); return
        if path.name == 'problem.md' and isinstance(data, dict) and UUID_KEY not in data:
            self.err(path, 1, 'Missing revision_problem_id')
        if isinstance(data, dict) and UUID_KEY in data:
            try: parsed = uuid.UUID(str(data[UUID_KEY]))
            except (ValueError, AttributeError, TypeError): self.err(path, 1, f"`{UUID_KEY}` must be a UUID")
            else:
                if parsed in UUIDS: self.err(path, 1, f"duplicate `{UUID_KEY}` also used by `{UUIDS[parsed].relative_to(self.root)}`")
                else: UUIDS[parsed] = path

    def run(self):
        global UUIDS
        UUIDS = {}
        for path in self.md_files:
            rawtext = self.read(path)
            self.check_yaml(path, rawtext)
            text = clean_markdown(rawtext)
            for dest, pos, kind in iter_targets(text):
                ln = line_no(rawtext, pos)
                if kind == "wiki":
                    target, _, anchor = dest.partition("#")
                    self.check_link(path, target + ("#" + anchor if anchor else ""), ln, wiki=True)
                else: self.check_link(path, dest, ln)
        return self.errors


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("root", nargs="?", type=Path, help="vault directory (default: parent of tools)")
    args = ap.parse_args()
    root = args.root or Path(__file__).resolve().parents[1]
    if not root.is_dir(): ap.error(f"not a directory: {root}")
    errors = VaultValidator(root).run()
    if errors:
        print("\n".join(errors), file=sys.stderr)
        print(f"{len(errors)} issue(s) found", file=sys.stderr)
        return 1
    print(f"Vault OK: {sum(1 for p in root.rglob('*.md') if not any(part.startswith('.') or part.lower() in SKIP_DIRS for part in p.relative_to(root).parts[:-1]) and not p.name.startswith('.'))} Markdown files checked in {root}")
    return 0


if __name__ == "__main__": raise SystemExit(main())
