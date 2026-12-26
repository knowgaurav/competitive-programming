# Obsidian navigation and revision plan

This workspace uses `Study_Home.md` as its entry point, topic roadmaps at `topics/<kebab-case>/README.md`, shared technique notes at `patterns/<kebab-case>.md`, and problem folders containing `problem.md`, `solution.cpp`, guides, and optional `assets/` SVGs. Practice sequences are grouped under `practice-sets/{minimal,standard,achiever}/set-01/` while algorithm classification remains in the topic and pattern metadata.

## Navigation

Use explicit relative Markdown links with readable labels. Each topic roadmap should link to its problem notes and prerequisite patterns. Each problem should link back to its topic roadmap and relevant patterns. Companion guides should link to their parent problem and sibling guides. Keep link targets valid when folders are renamed.

Suggested frontmatter for a canonical problem:

```yaml
---
title: Cherry Pickup
type: problem
topic: dynamic-programming
patterns:
  - state-space-reduction
first_learn_min: 25
recall_min: 8
solve_min: 20
---
```

Budgets are optional numeric estimates in minutes. Missing or invalid values mean no estimate is set. Guides can use `type: guide` and a `parent_problem` link. Do not infer algorithm topic from course set names.

## Revision tracker

The optional desktop plugin is installed at `.obsidian/plugins/dsa-revision-tracker`. It records explicit read, learn, recall, and solve attempts, with measured, self-timed, or manual timing. It reports estimates alongside actual time, supports checkpoints and reading coverage, and can render daily/problem/topic summaries and a heatmap. Tracking is opt-in; opening a note alone does not start an attempt. Records are stored under the plugin's own data directory, not in problem notes by default.

Start with a small set of notes and confirm links and metadata before expanding coverage. The tracker supports notes with missing metadata and labels them uncategorized or without an estimate. Use explicit user confirmation for ambiguous guide-to-problem relationships. Exported reports are derived views; session records remain the source of truth.
