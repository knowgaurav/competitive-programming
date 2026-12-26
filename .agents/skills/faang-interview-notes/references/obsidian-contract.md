# Obsidian navigation and revision contract

Read this when creating or refreshing DSA documentation with faang-interview-notes or visual-notes. The repository root is the vault root. Apply it to the requested problem and necessary navigation entries; ordinary problem work does not authorize a workspace-wide rewrite.

## Preserve existing work

- Preserve exact problem folder stems, solution.cpp, problem.md, existing named guides, and useful legacy notes.md/discussion.md content. If the input is already an organized solution.cpp, update its existing problem; never create a nested solution/ folder. Alternative implementations inside a problem folder belong to that problem.
- Never change solution logic to fit the documentation. Keep the interviewer persona in problem.md and the teacher persona in guides.
- problem.md is the canonical problem and sole owner of problem-level review progress.
- Merge properties/navigation on refresh; retain user content, aliases, actual study times, status, and dates. Do not duplicate frontmatter or navigation.

## Shared navigation

Reuse equivalent existing hubs before creating another name for the same concept.

| Path | Purpose |
| --- | --- |
| Study_Home.md | Start here: topic/track hubs and revision instructions |
| topics/<kebab-case>/README.md | Prerequisites, ordered problems, patterns, and topic budget |
| patterns/<kebab-case>.md | A reusable technique, its invariant, and actual examples |
| practice-sets/<minimal|standard|achiever>/set-01/ | Optional course/set index for Minimal, Standard, or Achiever |

Classify from the statement and code, not just the folder name. The kebab-case problem folder under a practice set belongs to that course track; classify its algorithm topic and patterns from the statement and implementation.

For a new problem, create missing home/topic/pattern hubs needed by its links with concise real content. Add a deduplicated problem entry to its topic/pattern hubs and link those hubs from home. A topic hub gives an order and prerequisites; a pattern hub explains when a technique applies and its invariant. Link topic to relevant pattern hubs when useful. Do not pre-create every possible topic.

For a plan-only request, describe the hub network without moving problem notes or creating all hubs.

## Reliable links

- Prefer standard Markdown body links with explicit paths relative to the source note and descriptive labels. They work in Obsidian and repository previews. Use forward slashes and URL-encode spaces.
- Never use bare `[[problem]]`, `[[notes]]`, `[[solution]]`, or basename-only links to repeated filenames. Wikilinks, if used, must specify the full vault-relative path: `[[topics/linked-lists/copy-list-with-random-pointers/problem|Copy list with random pointers]]`.
- YAML links must be quoted full vault-relative wikilinks, such as `parent_problem: "[[topics/linked-lists/copy-list-with-random-pointers/problem]]"`.
- Link actual files only; create required hubs before linking them. Missing/hypothetical approaches are not link targets.
- Use problem-qualified aliases on guides, such as "Copy random-pointer list — interweaving". Aliases help discovery; do not promise they rename the core graph's repeated filename labels.
- Keep SVG embeds relative: `![Meaningful description](./assets/interweaving_diagram1_deep_copy.svg)`. Source links use `[Source implementation](./solution.cpp)`; do not rely on Obsidian rendering C++ as Markdown.
- Backlinks arise from real note links; no manually copied backlinks list is needed. Add a small number of meaningful related-problem links with the shared invariant or differing constraint explained. Do not fully interconnect every problem in a topic.

Near the top of each canonical problem, after frontmatter and heading, include home/topic/pattern navigation, an applicable track link, a guide table linking its actual approach/support notes with bounds and reading budgets, and a visible study budget.

Each approach/support note links to home/topic, its canonical problem, and relevant siblings, and shows its own reading budget. Example for a guide two levels below the root:

```markdown
[Study home](../../Study_Home.md) · [Linked lists](../../topics/linked-lists/README.md) · [Problem and interview Q&A](./problem.md)

**Read and trace:** about 15 minutes. **Optional focused recall:** 5 minutes.
```

Compute relative paths from the actual location; nested sets/subtopics have different depths.

## Flat YAML properties

Use frontmatter at the very beginning of every study Markdown file. Use flat fields, numeric minute values, lists for tags/aliases, and ISO dates (YYYY-MM-DD). Do not use nested budget objects. Leave unknown personal progress/dates unset; saved code does not prove mastery.

Every study note has title, aliases, type, topic, patterns, tags, note_read_min, and estimate_basis. Allowed types: problem, approach, support, topic, pattern, track, home. topic is a stable slug; patterns is a list of stable slugs. Cross-topic hubs may also use a topics list. Global home/support notes can leave topic empty and use patterns: []. Tags use dsa/type/<type>, dsa/topic/<topic>, and applicable dsa/pattern/<pattern> values, without leading # in YAML.

This example is an estimate for a particular problem, not a default to copy unchanged:

```yaml
---
title: "Copy list with random pointers"
aliases:
  - "Copy random-pointer list"
type: problem
topic: linked-list
patterns:
  - interweaving
  - pointer-rewiring
tags:
  - dsa/type/problem
  - dsa/topic/linked-list
  - dsa/pattern/interweaving
note_read_min: 10
first_learn_min: 75
recall_min: 12
solve_min: 35
estimate_basis: "Initial mentor estimate; includes node identity and input ownership"
status: unassessed
last_reviewed:
next_review:
---
```

Approach/support notes belonging to a problem add `parent_problem: "[[<vault-path>/problem]]"`; approaches also add approach: <slug>. They own their note_read_min, not copies of the parent's first_learn_min, recall_min, solve_min, status, or dates. Optional focus_recall_min refers only to that approach and is not another complete problem review.

Topic hubs add intro_min; problem totals are visible tables derived from canonical notes. Home/pattern hubs carry their own small reading estimates, not every linked problem's study time.

User-owned status on problem.md uses unassessed, learning, review, or confident. last_reviewed, next_review, and optional actual_learn_min/actual_recall_min/actual_solve_min change only after reported activity or an explicit user request. Preserve existing meaningful values and conventions.

## Estimate the actual study work

Assume a returning DSA learner unless told otherwise. Estimates are adjustable mentor budgets, not measured reading speeds, verified difficulty ratings, or company interview limits. Inspect the statement, implementation, guide length, approach count, and diagram-tracing burden.

| Budget | Meaning | Starting range |
| --- | --- | --- |
| note_read_min | Read this file and trace examples/diagrams; no complete coding attempt | 5–12 min for short Q&A; 10–20 for a visual guide; 20–30 for dense state reasoning |
| first_learn_min | Understand, read selected notes, trace, code one approach, test | 25–45 min for a familiar primitive; 45–75 for several steps; 75–120 for subtle DP/proofs |
| recall_min | Explain invariant, complexity, and edge cases without looking, then check | 5–8 min for a primitive; 10–15 for several steps; 15–25 for subtle reasoning |
| solve_min | A separate timed implementation from a blank editor, including tests | 15–25 min for a primitive; 25–40 for several steps; 40–60 for subtle reasoning |

Store rounded numeric targets; show ranges or uncertainty in prose where useful. Never assign from filenames, word counts, course tiers, or a default shared by every problem. Extra approaches are optional extensions unless the selected learning path includes them.

First learning already includes selected reading and an initial implementation: do not add all note-read budgets or solve_min again. Review-only sessions sum recall_min; timed re-solves sum solve_min. Topic first pass = intro_min + first_learn_min for each unique canonical problem in its selected roadmap. Deduplicate by vault-relative problem path across topics, patterns, and tracks. Label incomplete hub totals as partial. Source code and SVG reading belong to their associated note/problem budgets.

Show the budget near the top:

```markdown
**Study budget (mentor estimate):** learn 60–75 min · recall 10–12 min · timed re-solve 30–35 min.
**This file:** about 10 min to read; included in the learning budget.
```

Offer an adjustable revisit rhythm of roughly 1, 3, 7, 14, and 30 days after actual learning. Revisit sooner after missed invariants and later after fluent recall. Do not populate dates just because notes were generated.

## Validate and finish

- Parse frontmatter: unique keys, valid types, nonnegative numeric minutes, consistent property types across the vault.
- Resolve real note links and SVG embeds from their source files, including case, depth, aliases, and headings where used. Exclude fenced/inline code examples from link checks.
- Confirm problem-to-guide and guide-to-problem links, reachable home/topic/pattern navigation, and deduplicated hub entries.
- Check topic totals against unique canonical problems. Preserve user progress/content. A second refresh must not duplicate frontmatter, navigation, aliases, or table rows.
- Do not change .obsidian settings, install plugins, or draw diagrams solely for this contract. Existing Markdown links, Backlinks, Properties, and Graph suffice. Configure Bases only during a requested dashboard task.

## Git scope

The strict repository rule stages only the current problem's actual files and explicitly tracked original removal. Necessary shared home/topic/pattern/track maintenance is outside that automatic commit scope: leave those edits unstaged and report exact paths. Do not widen a problem commit or include unrelated pre-staged files; use a path-scoped commit, or leave the commit pending and explain the state if it cannot be scoped safely.

Planning documents and skill maintenance do not trigger automatic problem commits. Commit shared navigation separately only when the user authorizes that scope.
