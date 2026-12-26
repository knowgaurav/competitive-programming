# DSA workspace rules

## Canonical layout

- Topic roadmaps live at `topics/<kebab-case>/README.md`.
- Each problem lives below its topic as `<problem>/problem.md` and `solution.cpp`. Keep explanatory companion guides next to them with kebab-case names; keep original SVG filenames under that problem's `assets/` directory.
- Course sets live at `practice-sets/{minimal,standard,achiever}/set-01/<problem>/...`.
- Shared reusable techniques live in `patterns/<kebab-case>.md`; `Study_Home.md` is the navigation entry point.

## Editing

Preserve existing solution logic and useful explanations. Use explicit relative Markdown links. Generate diagrams only when requested; keep SVG source files in the problem's `assets/` directory. Do not write tracking data into notes unless the user requests it. The optional Obsidian tracker stores its records under its own plugin data area.

## Tool safety

`tools/sync_to_anki.py` previews by default. Live Anki operations require an explicit `--apply`; the tool never deletes notes. Test with dry-run or offline fixtures only unless live use is explicitly requested.
