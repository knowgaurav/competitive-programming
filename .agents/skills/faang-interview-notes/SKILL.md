---
name: faang-interview-notes
description: >-
  Use when a DSA solution is created, updated, or saved, or its interview notes are refreshed. Preserve code, organize the kebab-case problem folder, and write compact problem.md revision sheets covering Concept, Framework, Form, Tactics, and Mistakes. Keep revision under 10 minutes, preserve Obsidian navigation and review properties, and commit only target problem files. Generates ONLY problem.md. Strictly NEVER create notes.md, approach guides, visual assets, SVGs, or diagram files.
---

# Big Tech Interview Notes & Problem Organizer

Create notes that help the learner recognize the pattern, explain the key decision, and recall the implementation in **less than 10 minutes per problem**. Prefer a small, accurate revision sheet over a comprehensive tutorial.

## Strict Scope Policy: Only `problem.md`, Never `notes.md` or Visual Assets

- **Generates ONLY `problem.md` and places `solution.cpp`**: `faang-interview-notes` must **NEVER create `notes.md`** or any approach guide files. Creating `notes.md` / approach guides is solely the responsibility of `visual-notes`.
- **NEVER create visual assets, SVG files, or `assets/` folders**: `faang-interview-notes` is strictly text-based and Markdown-driven.
- **NEVER invoke Excalidraw MCP tools** (`export_svg`, `create_view`, etc.) or generate graphic diagrams.
- Graphic SVG diagrams and pedagogical teacher walkthrough guides (`notes.md`) belong exclusively to `visual-notes` and must only be generated when `visual-notes` is explicitly invoked.

## Revision budget and writing rules

- Target **350–500 words; hard ceiling 600 words** for the entire `problem.md` rendered text, including tables, questions, captions, and navigation. Exclude YAML properties and code syntax; do not use code blocks or linked notes to hide extra explanation.
- Aim for **2–3 minutes reading + 4–6 minutes active recall**, at most 9 minutes combined. These are adjustable mentor targets for revision after learning, not a promise of mastery or a complete coding attempt.
- Use plain language, short bullets, and one idea per bullet. Name standard patterns accurately; explain an unfamiliar term once in a short phrase. Avoid motivational filler, dramatic dialogue, long analogies, and repeated explanations.
- Explain the problem-specific decision, not the entire topic. Include only facts that change recognition, correctness, implementation, or a likely interview answer.
- No full solution dump. Link the implementation; include a tiny snippet only when it makes an otherwise easy-to-miss detail clearer.
- Do not generate company stories, long mock interviews, follow-up catalogs, or exhaustive alternatives by default. If explicitly requested or required by repository instructions, compress them into the same word budget; label fictional scenarios as analogies, not company interview claims.
- Counts below are maximums, not quotas. Never add weak points just to fill a section. If the problem needs deeper first-learning material, add it only when requested; the revision path stays short.

## Required `problem.md` layout

After frontmatter, title, compact navigation, and study budgets, use this order. Keep the five numbered categories visibly named in every problem.

**Problem + Quick pitch:** State the input, required output, and important constraints in 1–2 sentences. Give one sentence the candidate can say before coding.

### 1. Concept — what knowledge applies?

Name 1–2 relevant concepts, such as cycle detection or multi-source BFS. These are the underlying ideas; avoid a list of every related topic. Topic and pattern metadata should agree with these choices.

### 2. Framework — how do I recognize it?

Give 2–3 problem-specific links from evidence to reasoning:

`Question clue or constraint → what it implies → useful concept or test`

Extract the objective, relationships, allowed operations, and input limits that actually matter. Explain why the selected approach fits. Keywords are clues, not proof: for example, shortest paths imply BFS only when edges have equal cost. Do not reproduce a generic problem-solving checklist.

### 3. Form — which reusable solution shape?

Name the precise pattern: binary search on answer, digit DP, interval/MCM DP, prefix remainders, or another pattern supported by the implementation. Concept and Form can overlap; do not invent a distinction when they do.

Give the **key invariant or state meaning**, then at most 3–5 algorithm steps. Include a recurrence, feasibility test, or greedy justification only when it is central. Add at most one tiny worked example or state trace when it reveals the tricky decision.

### 4. Tactics — what should I reuse elsewhere?

List at most 3 concrete tricks with their trigger or purpose. Examples: reverse edges to process sinks; insert the zero prefix to count ranges starting at index zero; normalize negative remainders. Skip generic advice such as “use a heap” without explaining what choice it controls.

### 5. Mistakes & distinctions — what could go wrong?

Use at most 4 concise bullets or rows: **trigger → failure → correct action**. Choose implementation hazards and special edge cases found in this problem, with expected behavior rather than a bare list of inputs.

When a tempting alternative fails, include a small counterexample and the reason. Explain why greedy fails and DP works only when that distinction is relevant; never claim all greedy approaches fail. Separate a real bug in the submitted code from a hypothetical pitfall. Document defects without rewriting the user's solution.

**Complexity:** Give time and auxiliary space bounds plus one short reason based on actual operations or states. State assumptions when they affect the bounds. No unmeasured wall-clock or RAM claims.

**Recall check:** End with at most 3 short questions and brief answers, focused on recognition, the invariant, and the biggest trap. Hide answers in one collapsed Markdown details block where supported. Avoid repeating whole sections. This is the rapid revision flashcard, not another explanation.

Keep the interviewer tone in quick pitch and recall prompts: “Why this direction?” / “Which choice is safe?” Answers should sound like a clear candidate, with at most two short sentences each. Extended probing Q&A, trade-off tables, and curveballs are optional unless explicitly required.

## Obsidian navigation and study budgets

Before generating or refreshing problem documentation, read [the shared Obsidian contract](references/obsidian-contract.md). Preserve its flat frontmatter, real home/topic/pattern links, approach index for existing guides, and link validation. Keep navigation compact and do not duplicate content from guides.

For this skill's compact revision format, the under-10-minute target above replaces the contract's longer default revision ranges. Set `note_read_min` for reading/tracing and `recall_min` for the complete read-and-recall revision session, at most 9 minutes. Explain that reading is included in recall, so the two are not added again. Estimate from the actual notes and essential trace; shorten the revision path if it exceeds the target rather than assigning an implausible budget.

Keep `first_learn_min` and `solve_min` as separate, realistic budgets; they need not fit under 10 minutes. Preserve user-owned progress, dates, actual study times, and custom budgets. Do not lower reported times to satisfy a target. Do not schedule dates merely because notes were generated. Shared hub maintenance remains outside the automatic problem commit scope.

## Directory placement and code preservation

- For a loose solution, create a folder inside its current parent named after its filename stem in lowercase kebab-case. Example: `practice-sets/minimal/set-01/string-compression.cpp` becomes `practice-sets/minimal/set-01/string-compression/solution.cpp`. Never rename the problem folder.
- Move the solution into that directory, then remove the original loose file. Verify the destination contains the preserved code before cleanup. Preserve the language extension for non-C++ solutions.
- For an already organized `solution.cpp`, update its existing problem directory; never create a nested `solution/` directory. Alternative implementations there belong to the same problem.
- Never rewrite, replace, or alter the user's solution logic, functions, or structure. Only add helpful comments when necessary; do not add a long explanation block that repeats the notes.
- New C++ code and Markdown C++ snippets use `using namespace std;` and no explicit `std::` prefixes. Do not rewrite existing user code to enforce style.
- On refresh, retain useful user-authored content and review properties. Condense generated repetition; do not silently discard unique personal notes to meet the cap. If personal material exceeds it, preserve that material and report the exception.

## Git automation and scope

Automatically stage and commit **only** files for the current problem and explicitly stage a tracked original-file removal when moving it. Never use `git add .`, `git commit -a`, or include unrelated pre-staged changes. Use a path-scoped commit; if safe scoping is unavailable, leave the commit pending and explain why. Necessary shared navigation edits remain unstaged and are reported separately.

```bash
git add <problem_directory>/
git commit --only -m "feat(dsa): add <problem_name> " -- <problem_directory>/ <tracked_original_path_if_moved>
```

Omit the original path when no tracked loose file was moved. This automation covers solution/problem documentation work, **not skill maintenance or plan-only requests**.

## Final check

Before finishing generated notes, count words, check that the essential reading/recall path fits within 9 minutes, and confirm all five categories are specific to the code and statement. Remove duplicate claims and optional filler before cutting correctness details. Verify code preservation, real links, and unchanged personal review data. Report any preservation-related budget exception plainly.
