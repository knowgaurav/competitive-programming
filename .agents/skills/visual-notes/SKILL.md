---
name: visual-notes
description: >-
  Create compact DSA visual revision guides using concrete Excalidraw SVG traces. Use for DSA visual notes, diagrams, or concept explanations. Load excalidraw-diagram before drawing. Allow three or four focused diagrams per approach, with plain language, short named guides, and a complete problem revision path under 10 minutes. Preserve code, Obsidian navigation, and review progress.
---

# DSA Visual Revision Notes

Help the learner remember the key mechanism by seeing it happen. The default is **quick revision after learning**, not a complete first-time tutorial. Teach through a small worked example and visible state changes; keep the surrounding text brief.

## Scope and time budget

- Target **200–350 words per approach guide; hard ceiling 450 words**. Count all rendered prose, navigation, captions, tables, and recall answers. Exclude YAML and code syntax; do not hide extra explanation in code blocks or linked files.
- Use **up to 3–4 focused diagrams per approach** when they make the mechanism easier to grasp. Fewer are fine for simple problems; the count is not a quota. Each diagram should reveal a distinct transition, invariant, or concrete trap. Prefer several small, easy-to-follow scenes over one crowded canvas. Do not create diagrams just to fill categories.
- The complete question's core revision path, including selected `problem.md` sections, the main guide, diagram tracing, and active recall, must fit in **at most 9 minutes**. Target at most **900 rendered words across the selected reading path**. Diagram tracing consumes time too; a small word count alone is insufficient.
- Suggested session: 1–2 minutes recognizing the pattern, 3–4 tracing the main example, and 2–3 recalling the invariant and traps. Adjust within 9 minutes to the actual mechanism. First learning and coding from scratch have separate budgets.
- Identify one main approach for routine revision. Link other implemented approaches as **optional comparisons**, with their own reading budgets. Do not imply the learner must read every file or trace every approach in each review.
- Expand beyond these limits only when the user explicitly asks for a deeper tutorial or more diagrams. On refresh, preserve unique user-authored notes; if they exceed the cap, report the exception instead of silently deleting them.

## Read the implementation first

Read the actual statement and solution. Identify the entry function, state, traversal order, mutations, guards, and time/space costs. Trace one small input manually before designing. Every pictured state must match the implementation, including ties, aliasing, and copied containers.

For distinct implemented approaches, create separate, clearly named guides such as `tarjan_dfs.md`, `component_impact.md`, or `min_heap.md`, each with its own short trace. Use algorithm names rather than vague labels such as `optimal.md` when several approaches share the best bound. Do not create new generic `notes.md` files, invent additional implementations, or duplicate the same explanation across guides.

Reuse useful existing diagrams and guides when refreshing. Retire redundant generated assets only after checking their references and preserving useful content; do not remove old material simply because it exceeds the new diagram count. Do not rename unrelated files or change solution code during documentation work.

## Compact guide layout

After flat frontmatter and the title, add compact home/topic/problem navigation, optional sibling links, the source implementation link and function name, and this guide's reading-and-tracing budget. State whether this guide is the main revision path or an optional comparison.

### Recognition

Use three short lines, specific to this problem:

- **Concept:** the underlying idea, such as cycle detection or multi-source BFS.
- **Framework:** question clue or constraint → what it implies → useful concept. Give evidence, not keyword guessing.
- **Form:** the precise reusable solution shape, such as binary search on answer or interval DP.

Keep these as brief visual orientation; leave the fuller interview explanation in `problem.md`. Concept and Form may overlap; do not invent new terminology to distinguish them.

### Visual trace

Embed up to 3–4 concrete SVGs as a short visual sequence when useful. Keep the same example across the sequence and fit all explanations within the guide's existing word limit. For each diagram:

- Give a one-sentence anchor: what the learner should watch change.
- Use **1–3 short numbered steps** referring to the diagram's actual values and variable names; explain only changes that need clarification.
- End with one sentence stating the invariant or state meaning that makes the transition safe.

Explain the hard transition, not every loop iteration or syntax detail. The SVG shows the objects and changes; the prose explains why the important change is valid. Do not repeat the same explanation in captions, paragraphs, and tables.

### Tactics & mistakes

Use at most **3 combined bullets** for reusable tricks, code hazards, special edge cases, or a relevant distinction between approaches. Prefer `trigger → action/reason`. Give expected behavior for an edge case. Include a tiny counterexample only when it reveals a tempting wrong choice; do not force a greedy-vs-DP story onto an unrelated problem.

Distinguish actual submitted-code defects from hypothetical pitfalls. Never rewrite user code to match the explanation.

**Cost:** time and auxiliary space with one short reason grounded in the implementation. No unmeasured runtime or memory claims.

### 30-second recall

Finish with a small Markdown flashcard table, at most 3 rows: **Prompt | Short answer**. Test pattern recognition, the crucial state change, and the biggest trap. Answers are one sentence or shorter. Do not generate a separate flashcard SVG.

## Plain teacher voice

Be warm, direct, and patient without a long introduction. Say what changes and why: “When node 4 returns, update node 2's earliest reachable discovery time.” Define a necessary standard term once; keep exact code variable names so the learner can connect picture to implementation.

Avoid jargon chains, invented nicknames, dramatic metaphors, company stories, difficulty/company badges, repeated “aha” sections, full mock interviews, exhaustive trade-off tables, and copied implementations. Do not replace a useful algorithm name with a cute label the learner must also memorize. Link source code instead; use a tiny C++ snippet only when essential, with `using namespace std;` and no explicit `std::` prefixes.

## Diagram design: show one mechanism clearly

Before drawing, read and follow [excalidraw-diagram](../excalidraw-diagram-skill/SKILL.md). Apply its palette, meaningful shapes, and render-view-fix process to a **small concrete scene**. A revision request does not require a comprehensive architecture or a collection of unrelated panels.

- Use one revealing numerical example throughout the guide. Usually 4–7 array cells or graph/tree nodes suffice; use the smallest example that exposes the key transition.
- Show **before → operation → after**, or a short sequence of 2–4 states. Keep stable values, indices, node identities, and positions. Highlight only the changed cells, links, selected item, or frontier.
- Draw the actual structure: numbered cells, pointers, graph edges, queue order, stack frames, heap relationships, or DP dependencies. Show auxiliary state only when needed to understand the decision. A sorted display of heap candidates must be identified as such, not drawn as the heap's exact internal layout.
- Keep text to values, indices, exact variable names, step numbers, and short local labels. No paragraph cards, bullet lists, theory summaries, code dumps, formula lists, or text tables inside SVGs. Put explanations in Markdown.
- **Silent Whiteboard Test:** after removing prose labels, the concrete objects, values, arrows, and changed state still demonstrate the mechanism. A grid of abstract boxes does not pass.
- Use a white canvas, `roughness: 0`, `opacity: 100`, dark outlines, and light semantic fills. Pair colors with position, shape, or labels. Use the loaded palette consistently across the problem.
- Prefer a compact `800×600` scene; use `1200×900` only when needed. **All text is at least 16px, including indices**. Titles 28–32px, values 22–28px, short labels 18–22px. Shorten text or simplify the scene rather than shrinking fonts.
- Use clear connectors with visible endpoints; route arrows around text. No decorative icons or containers around prose. Data cells and node compartments are meaningful shapes.
- Use readable Unicode symbols instead of raw LaTeX in SVG labels. Do not substitute ASCII art for diagrams.

## MCP export and visual verification

Use Excalidraw MCP for every diagram creation, edit, and re-export. Read the server's `read_me` before the first drawing; call `export_svg` with elements or a checkpoint and an absolute output path. Verify its successful response for each asset.

Prefer exposed MCP tools. If unavailable, inspect the configured Excalidraw server, for example `.vscode/mcp.json`, and use an MCP SDK transport bridge for actual `callTool` requests; explain the bridge to the user. JSON preparation is allowed, but the MCP server must generate the SVG. Never substitute hand-written SVG, Python drawing, a local renderer, or a copied exporter. If MCP remains unreachable, report the connection blocker; do not claim drawings are complete or silently change rendering methods.

Export to `<problem_directory>/assets/<approach>_<mechanism>.svg` and embed with `![Meaningful description](./assets/<approach>_<mechanism>.svg)`. Keep **only SVG files in `assets/`**. Keep temporary JSON, screenshots, and helpers in a task scratch directory, and remove only task-created scratch files after verification.

Fit the viewport/camera to the content. Screenshot each exported SVG with available browser tools or headless Edge/Chrome, then view the image. Check:

1. The trace matches the code and shows the crucial change without surrounding prose.
2. Values, labels, and arrows are readable, unclipped, and unambiguous.
3. There are no overlaps, incorrect connections, or extra panels that add tracing burden.

Fix the Excalidraw input and re-export through MCP until those checks pass. Do not repair SVG output by hand. Verify exporter behavior rather than assuming every style or alignment feature is supported.

## Obsidian integration

Read [the shared Obsidian contract](../faang-interview-notes/references/obsidian-contract.md) when generating or refreshing documentation. Keep flat frontmatter, problem-qualified title/aliases, `type: approach`, the quoted canonical `parent_problem` link, and real navigation links. Each guide owns `note_read_min`, which includes tracing its diagrams; optional `focus_recall_min` covers only that guide.

Update `problem.md`'s approach index with actual guide links, costs, and reading budgets; identify the main guide and optional comparisons. Keep problem-level learning, complete revision/recall, re-solve, and personal progress on `problem.md`. Do not duplicate them in guides or invent completed reviews. State that the canonical recall budget includes selected reading and tracing, so those minutes are not added twice.

The under-10-minute core revision target replaces the contract's longer default revision ranges for this compact format. Preserve user-owned progress, dates, reported times, and custom budgets. Longer first-learning and re-solve estimates remain realistic and separate. Necessary shared hub maintenance stays outside automatic problem commits. Validate real links and relative SVG embeds; a second refresh must not duplicate frontmatter, navigation, or guide rows.

## Git scope and final check

For generated problem documentation, stage only the actual changed guide/SVG files, a specifically updated canonical approach index, and any verified removal of a superseded guide. Never use `git add .`, `git commit -a`, or include unrelated pre-staged changes. Use a path-scoped commit with message `docs(dsa): add <problem_name> visual notes and Excalidraw diagrams`. Shared navigation edits remain unstaged and are reported separately. Skill maintenance does not trigger this automation.

Before finishing: count guide and selected-path words, check the combined revision budget including diagram tracing, verify the pictured execution, inspect every exported SVG, and confirm code preservation and real links. Cut repeated explanation and redundant panels before cutting correctness details. Report preservation-related budget exceptions plainly.
