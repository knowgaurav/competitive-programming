---
title: "Obsidian DSA navigation and revision plan"
aliases:
  - "DSA vault update plan"
type: support
topic:
patterns: []
tags:
  - dsa/type/support
  - dsa/planning
note_read_min: 12
estimate_basis: "Mentor estimate for reading this plan"
---

# Make this repo easy to revise in Obsidian

Keep your folders, code, interview notes, and visual guides. Add a navigation layer and consistent study budgets. Pilot this on Linked List, then update the remaining notes.

This is the plan: existing problem notes and Obsidian configuration have not been updated in this pass. Both note-generation skills now read a shared [Obsidian contract](.agents/skills/faang-interview-notes/references/obsidian-contract.md) for future work.

## What the audit found

Snapshot: 4 October 2026, before this plan was added.

- **105 canonical problem.md files** and **27 companion guides/discussions**: 132 study Markdown files. AGENTS.md is a separate instruction file.
- **No frontmatter** in those study notes, so no structured reading budgets or review dates.
- Excluding fenced/inline code, a scan found **9 study files with note links** and **123 without**. Current links mostly join a problem to its companion; there is no home/topic/pattern hub system.
- Graph, Backlinks, Properties, Bookmarks, and Bases are already enabled in .obsidian/core-plugins.json. Adding a repo to a vault does not create conceptual connections: graph edges come from internal note links, and incoming links produce backlinks. [Graph documentation](https://obsidian.md/help/plugins/graph), [Backlinks documentation](https://obsidian.md/help/plugins/backlinks).
- Repeated filenames (problem.md, notes.md, discussion.md) need explicit paths and readable labels. Existing `[[...]]` matches in sampled notes are arrays inside code, not knowledge links.

| Storage group | Problems | Interpretation |
| --- | ---: | --- |
| Linked_List | 18 | Topic, including 3 Basics problems |
| Dynamic_Programming | 10 | Topic with grid, string, bitmask, and state-reduction subtopics |
| Sliding_Window | 11 | Topic |
| Prefix_Sum | 6 | Topic |
| Sweep_Line | 2 | Topic |
| Minimal | 22 | Course track; classify each problem by its actual topic/pattern |
| Standard | 31 | Course track; classify each problem by its actual topic/pattern |
| Achiever | 5 | Course track; classify each problem by its actual topic/pattern |
| **Total** | **105** | Count each canonical problem once |

## Navigation: a way in and a way out

Create these shared files alongside the existing topic folders:

| Planned path | What you find there |
| --- | --- |
| Study_Home.md | Topic roadmaps, course tracks, and instructions for today's revision |
| Topics/Linked_List.md | Prerequisites, ordered problems, guide links, and time totals |
| Other Topics/<Topic>.md files | Actual algorithm topics, including Arrays and Dynamic Programming |
| Patterns/<pattern_slug>.md | One reusable idea, its invariant, and examples across folders |
| Tracks/Minimal.md, Tracks/Standard.md, Tracks/Achiever.md | Course/set order without treating course labels as algorithms |
| Revision_Queue.base | Later: canonical problems filtered by topic, status, next review, and budget |

Use real static links on home/topic/pattern/problem notes. A dashboard provides filtered views on top of those connections. Built-in Bases can view, edit, sort, and filter properties stored in Markdown, so the queue does not require a community plugin. [Bases documentation](https://obsidian.md/help/bases).

Every problem.md gets a short navigation row, study budget, and approach table before its existing interview content. Every approach guide gets a return link and sibling links. Preserve useful notes.md and discussion.md files; use descriptive names for newly generated approach guides.

Example navigation for the current interweaving guide:

```markdown
[Study home](../../Study_Home.md) · [Linked lists](../../Topics/Linked_List.md) · [Problem](./problem.md)

[Pointer rewiring](../../Patterns/pointer_rewiring.md) · [Interweaving](../../Patterns/interweaving.md)
```

Create the target hubs before inserting these proposed links. Standard Markdown links and wikilinks both work in Obsidian; prefer explicit relative Markdown paths for repository compatibility. Use forward slashes and encode spaces. Bare `[[problem]]` is ambiguous here. [Internal-link documentation](https://obsidian.md/help/links).

Use descriptive titles and unique problem-qualified aliases for search/link suggestions. Do not assume aliases rename the core graph's filename labels: retaining problem.md means a detailed global graph can still have repeated labels. Use clearly named hubs for the overview and local graphs for problem-level work.

## Connections should teach something

Give each problem a few meaningful pattern links and related-problem links with a short reason. Tags help filtering; real links connect notes.

Examples grounded in this repo:

- **Fast/slow pointers:** middle of a list, cycle detection, and merge sort's split stage. Explain their different stopping conditions.
- **Pointer rewiring:** reversal, Reorder List II's alternate extraction, and random-pointer interweaving. Explain which old link must be saved before mutation.
- **Divide and conquer:** merge sort, merge-k-lists, and the implemented recursive pairwise intersection guide. Compare decomposition/combine work rather than assuming equal complexity.
- **Frequency-map windows:** longest distinct subarray and the shortest window covering every globally distinct value. Contrast shrinking when invalid with shrinking while valid. The latter is this repo's shortest_subarray problem.
- **State reduction:** Cherry Pickup's synchronized steps. Connect other DP notes only when their state/dependency comparisons are useful.

A pattern hub explains the invariant and links concrete examples. Avoid blanket connections between every problem in a topic.

## Time estimates: four different jobs

Assume a returning DSA learner comfortable with basic syntax/data structures. These are initial mentor budgets; adjust after a few sessions from actual experience.

| Field | Meaning | Owner |
| --- | --- | --- |
| note_read_min | Read this file and trace its examples/diagrams | Every study Markdown file, including hubs/discussions |
| first_learn_min | Understand, read selected guides, trace, implement one approach, test | Canonical problem.md |
| recall_min | Recall invariant, edge cases, and complexity without looking; check gaps | Canonical problem.md |
| solve_min | Later timed implementation from a blank editor, including tests | Canonical problem.md |
| intro_min | Learn/revisit topic prerequisites and reusable primitives | Topic hub |

First learning already includes reading and initial coding. Do not add every guide's reading time and a timed re-solve again. Additional approaches are optional extensions unless deliberately included. Source files and SVGs are covered by their associated budgets, not separate revision tasks.

| Work involved | First learning | Recall | Timed re-solve |
| --- | ---: | ---: | ---: |
| Familiar primitive, one invariant | 25–45 min | 5–8 min | 15–25 min |
| Several transformations or unfamiliar invariant | 45–75 min | 10–15 min | 25–40 min |
| Subtle DP state/proof or coupled decisions | 75–120 min | 15–25 min | 40–60 min |

Store one rounded numeric target in YAML and show useful ranges in prose. Inspect each implementation/guide individually; a filename or course tier alone is insufficient.

Initial pilot examples and a later DP example:

| Existing problem | Learn | Recall | Re-solve | Reason |
| --- | ---: | ---: | ---: | --- |
| [Middle of a linked list](Linked_List/middle_of_linked_list/problem.md) | 30 min | 6 min | 15 min | Speed ratio and even-length convention |
| [Random-pointer copy](Linked_List/copy_ll_with_random_pointers/problem.md) | 75 min | 12 min | 35 min | Three passes, identities, and deletion of original nodes in this code |
| [Reorder List II](Linked_List/reorder_list_2/problem.md) | 60 min | 12 min | 30 min | Extract, reverse, stitch, pointer guards |
| [Cherry Pickup](Dynamic_Programming/State_Space_Reduction/cherry_pickup/problem.md) | 105 min | 20 min | 50 min | Synchronized walkers, state reduction, impossible states |

Suggested reading budgets for your active notes:

| File | Read and trace |
| --- | ---: |
| [Random-pointer copy interview note](Linked_List/copy_ll_with_random_pointers/problem.md) | 10 min |
| [Interweaving guide](Linked_List/copy_ll_with_random_pointers/interweaving.md) | 15 min |
| [Reorder II interview note](Linked_List/reorder_list_2/problem.md) | 10 min |
| [Iterative guide](Linked_List/reorder_list_2/iterative_reversal.md) | 15 min |
| [Recursive reversal guide](Linked_List/reorder_list_2/recursive_reversal.md) | 12 min; optional after the primary iterative path |

These estimates live in this plan for now; update will put fields into the individual existing notes.

Topic totals have three modes: intro_min + sum(first_learn_min), sum(recall_min), and sum(solve_min), each over unique canonical problems in the selected roadmap. Do not count approach notes as extra problems or duplicate a problem across topic/track/pattern indexes.

Before individual classification, a broad capacity allowance of 45–75 minutes for each of 18 Linked List problems plus a 45–60 minute refresher gives **about 14–24 hours for a first pass**. This is a planning allowance, not the final topic estimate: Basics problems and current familiarity can take less. A later recall-only allowance at 10–15 minutes each gives **3–4.5 hours**. Replace both with sums of individualized targets after the pilot.

## Properties and review progress

Use flat frontmatter. Obsidian supports numbers, lists, text, and dates; nested properties are unsupported. Quote YAML link values. [Properties documentation](https://obsidian.md/help/properties).

problem.md owns progress. Companions use type: approach or support, their own note_read_min, and a quoted parent_problem link. This keeps the revision queue to one row per problem.

```yaml
---
title: "Copy list with random pointers"
aliases:
  - "Copy random-pointer list"
type: problem
topic: linked_list
patterns:
  - interweaving
  - pointer_rewiring
tags:
  - dsa/type/problem
  - dsa/topic/linked_list
note_read_min: 10
first_learn_min: 75
recall_min: 12
solve_min: 35
estimate_basis: "Initial mentor estimate; adjust after actual practice"
status: unassessed
last_reviewed:
next_review:
---
```

Use unassessed, learning, review, or confident; saved code does not prove current mastery. Leave dates empty until actual study. Optionally log actual_learn_min, actual_recall_min, and actual_solve_min.

A starting review rhythm is roughly days 1, 3, 7, 14, and 30 after learning. Adjust: repeat sooner after missed invariants and stretch gaps after fluent recall. "Confident" means explaining the invariant, handling edge cases, and implementing under your chosen budget.

For a 60-minute revision session, try 20 minutes of due recalls, 30 minutes re-solving one weak problem, and 10 minutes checking errors/logging the next review. Select fewer tasks when budgets are larger.

## Obsidian setup during the pilot

Bookmark Study_Home.md once created. Enable automatic internal-link updates; select "Relative path to file" for generated Markdown links. Exclude instruction/tooling folders from study discovery where appropriate. These are Files and links settings; this planning pass leaves configuration unchanged. [Settings documentation](https://obsidian.md/help/settings).

Show Backlinks via the command palette. Use local graph depth 1 for direct links or 2 for siblings through pattern hubs. Turn attachments off and existing-files-only on. Filter the global overview to home/topic/pattern/track hubs and use topic tags for detailed views. [Backlinks documentation](https://obsidian.md/help/plugins/backlinks), [Graph documentation](https://obsidian.md/help/plugins/graph).

## Rollout and acceptance checks

1. **Linked List pilot:** create home, Linked List hub, and needed pattern hubs; annotate its 18 canonical problems and existing companions. Roadmap: basics, reversal/middle, composed operations. Preserve code/SVGs.
2. **Verify navigation:** from interweaving reach its problem, topic, and pattern in one click. From the topic find the next problem and budget. Check incoming backlinks, local graph, and ordinary repository Markdown preview.
3. **Update the rest:** repeat topic folders, then individually classify Minimal/Standard/Achiever and build track indexes. Cover all 105 canonical notes and 27 companions without assigning from folder names alone.
4. **Revision queue:** create a Base filtered to type = problem, with title/topic/status/recall/solve/dates. Add an unassessed/undated view so new problems remain discoverable alongside a due-date view.
5. **Maintain:** both skills apply the shared contract to future target problems/navigation. Preserve personal progress; repeated refreshes must not duplicate entries.

Check YAML types, real note destinations, parent/sibling links, SVG embeds, and unique-problem totals per batch. Never manufacture review dates. Instruction files, skills, and .obsidian preferences are outside the study-time catalog.

Strict automatic git targeting remains limited to the current problem and a tracked original removal. Shared navigation edits remain unstaged until separately authorized for a shared-navigation commit. Planning and skill updates do not trigger automatic solution commits.

## Revision extension: tracking connected to these estimates

The agent-ready build specification is in [Revision Tracker Implementation Plan](./REVISION_TRACKER_IMPLEMENTATION_PLAN.md), with ordered tasks, data/timing rules, acceptance tests, and pinned API references.

Build an Obsidian community plugin provisionally called **DSA Revision Tracker**. Its core job is to show what you planned, what time you actually spent, and what you could recall afterward. Keep the navigation/metadata update and plugin development as separate workstreams within this plan.

The first version targets desktop Obsidian and keeps data in your vault. Use the official TypeScript sample plugin as the starting point. Obsidian exposes metadata access, workspace/file events, lifecycle-managed DOM listeners, custom views, and vault file operations; those provide the proposed integration points. Scroll measurement still needs a prototype against the actual Markdown view and Obsidian version. [Official sample plugin](https://github.com/obsidianmd/obsidian-sample-plugin), [API declarations](https://github.com/obsidianmd/obsidian-api/blob/master/obsidian.d.ts), [Vault API guidance](https://docs.obsidian.md/Plugins/Vault).

### What a revision session feels like

1. Open a problem or guide and select **Read**, **Learn**, **Recall**, or **Re-solve**.
2. The sidebar resolves the canonical problem and shows the relevant budget from frontmatter.
3. Start the timer. While revising, see active minutes, budget remaining, reading coverage, and checkpoints.
4. Pause/resume as needed. Switching guides within the same problem retains the attempt; switching to another problem pauses it.
5. Finish with a short outcome: completed/partial, independent/needed hints, and optional confidence.
6. The session contributes to the daily heatmap and problem/topic reports. A completed recall or re-solve can explicitly update the problem's last/next review dates.

Example using the proposed interweaving estimates: the sidebar shows **This guide: 8 / 15 reading minutes**, and during Learn mode also **This problem attempt: 28 / 75 learning minutes**. The guide's eight minutes are already part of those 28 minutes.

### Use the correct budget for the selected activity

| Activity | Estimate source | Comparison |
| --- | --- | --- |
| Read a note | Active note's note_read_min | This note's reading attempt against its own budget |
| Learn a problem | Canonical problem's first_learn_min | Whole learning attempt across selected notes against the problem budget |
| Recall | Canonical problem's recall_min | One recall attempt against the recall budget |
| Re-solve | Canonical problem's solve_min | One coding attempt against the re-solve budget |

For a guide, follow parent_problem to the canonical note. Read topic/pattern metadata there for attribution. For a legacy guide without that property, offer its sibling problem.md as a mapping candidate; never silently guess from a repeated basename. Notes without a valid budget show **No estimate set** and can still be tracked. The existing estimates currently live in this plan; update must add them to notes before automatic budget comparisons work throughout the repo.

Budget remaining = max(estimate minus tracked minutes, zero). Also show overtime and actual/estimated ratio when the estimate is positive. Keep timing independent of completion: 100% of a time budget does not mean 100% learned, and finishing sooner does not prove mastery.

Snapshot the budget when an attempt starts. Later estimate edits affect future attempts; historical reports retain the estimate actually used. Show paused/resumed segments together as one attempt. Compare attempts of the same activity, not lifetime minutes against a single-session budget. Completed attempts can show a median actual/estimate ratio; incomplete attempts remain visible and are excluded from that completion comparison.

### What to measure

| Signal | Purpose | How it is interpreted |
| --- | --- | --- |
| Active reading/recall time | Estimate engaged minutes inside Obsidian | Foreground activity with configurable idle handling |
| Self-timed coding/thinking time | Capture work with little scrolling or in the IDE | Explicit timer/manual entry; labeled separately |
| Maximum scroll depth | Where you reached in the current note | Position signal, not proof that intervening content was read |
| Sections visited | Approximate reading coverage | Record sections visible long enough, not only reaching the bottom |
| Explicit checkpoints | Record what you practiced | User-confirmed milestones with timestamps |
| Attempt outcome | Distinguish effort from recall success | Completed/partial and independent/with hints |

Start tracking only after an explicit Start command by default; automatic start can be a later opt-in setting. Track one active note/attempt at a time, even with split panes. Ignore plans, tooling, reports, and hubs unless deliberately selected.

For activity-based timing, pause when the app loses focus, the study note is no longer eligible, or activity is idle beyond a configurable threshold, initially 90 seconds. Listen to scrolling, keyboard, touch/click, and explicit "still studying" actions; mouse movement alone should not keep a session alive. Offer a deliberate thinking/coding mode so stationary work is not repeatedly interrupted.

Sleep, app suspension, and long delayed timer callbacks must not add the whole elapsed gap. Store timed segments and exclude ineligible gaps. After restarting, recover saved segments and ask the user to resume; never assume the app's closed time was study time. Periodic persistence should limit crash loss to a small, documented interval, initially around 10–15 seconds.

An Obsidian plugin cannot verify what happened in VS Code. Use an explicitly started self-timer or a labeled manual entry for coding outside Obsidian in the first version. Keep measured in-app minutes and self-reported minutes distinguishable in reports.

### Scroll coverage and checkpoints

Prototype scroll tracking in Reading view first. Isolate its view-specific adapter so theme/layout changes do not affect the session engine. Add Live Preview/source support after verifying its editor APIs; unsupported views show coverage unavailable while timing still works.

Show maximum depth and sections visited separately. Jumping straight to the bottom may produce 100% depth but low section coverage. Opening a short note that fits on screen should not automatically complete it. Content edits start a new coverage version; otherwise changed document length could make old percentages misleading. Capture section IDs and aggregate coverage, not every scroll event.

Default problem checkpoints:

- Explain the invariant without looking.
- Trace a revealing example.
- State the edge cases.
- Explain time and auxiliary space.
- Implement and test, when relevant to the activity.

Approach-specific checkpoints can be added later, such as random-target translation and ownership/deletion behavior for interweaving. A section being visited can suggest a checkpoint, but only user confirmation marks it complete. Keep checkpoints in session logs; do not mutate interview notes into progress checklists.

### Heatmap and reports

Use a GitHub-style annual calendar with one cell per day. Color by tracked study minutes, not session count. Initial buckets: zero, under 15, 15–29, 30–59, and 60+ minutes. Preserve seconds internally; display under-one-minute activity honestly rather than rounding it into a full minute.

Each cell opens that day's sessions with problem links, activity, minutes, checkpoints, and estimated-versus-actual comparisons. Support date-range and topic filters. Default to all study activity, with a **revision-only** filter for Recall and Re-solve; keep learning and reading distinguishable. Add a text/table alternative and keyboard-accessible day selection.

| Report | Useful output |
| --- | --- |
| Daily/weekly | Minutes by activity, active days, attempts, completed checkpoints |
| Per problem | Time across its guides, attempt history, budgets, outcomes, last review |
| Per topic | Unique problems studied, activity minutes, completed-attempt budget comparisons, due/unassessed problems |
| Per pattern | Problems practicing an invariant and their outcomes, as a later extension |
| Estimate calibration | Repeated completed attempts that take more/less time than their corresponding budget |

Attribute every timed segment once to its canonical problem and primary topic. Guide time rolls up to the problem without being added a second time. Pattern/secondary-topic reports are overlapping lenses and must not be summed to claim a larger overall total. Report missing topic/budget metadata as an uncategorized bucket rather than dropping those minutes.

For topic comparisons, compare time and budget for the same attempted/completed set. Keep the full roadmap estimate separate: five revised problems should not be compared against the entire topic's first-learning budget. Avoid inferring topic mastery from minutes spent.

### Save locally in Obsidian

Keep settings in the plugin's settings data and study records as ordinary vault files. A proposed storage layout is:

| Path | Contents |
| --- | --- |
| Revision/Data/<device-id>/<session-id>.json | Versioned session/segment records; one writer per device |
| Revision/Reports/Daily/<date>.md | On-demand human-readable daily report |
| Revision/Reports/Problems/<problem-id>.md | On-demand problem history and budget comparison |
| Revision/Reports/Topics/<topic>.md | On-demand topic summary |

Raw records are the source of truth; reports are regenerable Markdown with real links back to problems. Avoid rewriting all reports on every scroll event. Exclude raw data from graph/study discovery; keep report links when useful.

Each record needs a schema version, unique session/attempt/device IDs, canonical problem identity and path, guide paths, activity, UTC segment timestamps/durations, estimate snapshots, attribution, coverage/checkpoints, outcome, and entry source (measured/self-timed/manual). Keep stable problem identity separate from the filename. A future optional revision_problem_id on canonical notes can preserve history through renames; retain paths for clickable navigation and detect accidental duplicated IDs.

Store dates in UTC and group reports in a configured timezone, initially **Asia/Kolkata** for this vault. Split tracked intervals at local midnight so a late session allocates minutes to the correct days. Daily heatmaps must use those split intervals, not put the whole session on its start date.

Serialize writes and checkpoint recovery state. Multi-device sync needs dedicated testing: separate writers and unique IDs avoid a single shared counter, but do not alone resolve simultaneous overlapping study sessions. Multi-device aggregation should detect overlaps/conflicts before adding all minutes. First release supports reliable single-device tracking.

Keep raw activity local; record interaction timestamps/categories without key contents or continuous text capture. Provide export and correction/manual-entry controls so mistakes can be fixed with provenance. Do not silently overwrite mentor estimates or review progress.

### Build order and effort allowance

These are engineering planning estimates for a developer familiar with TypeScript, including meaningful tests and a pilot, not delivery promises.

| Phase | Deliverable | Focused effort |
| --- | --- | ---: |
| 1. Metadata and timing | Canonical mapping, budget selection, timer/pause, logs and recovery | 10–16 hours |
| 2. Dashboard | Daily heatmap, day detail, budget-aware problem/topic reports | 10–16 hours |
| 3. Progress signals | Reading-view coverage, explicit checkpoints, Markdown exports | 8–14 hours |
| 4. Pilot and robustness | Exercise real notes, idle/sleep/rename/midnight/reload cases, accessibility | 6–10 hours |
| **Desktop pilot total** | **Phases 1–4** | **34–56 focused hours, roughly 5–8 working days at 7 hours/day** |

Ship phases 1–2 first if the main priority is the heatmap and estimate comparison. Mobile, Live Preview coverage, multi-device synchronization, sophisticated scheduling, and automatic estimate recalibration belong after the pilot; scope and estimate them separately.

Success checks: an 8-minute reading session records about eight eligible minutes; a long idle gap adds none beyond the chosen allowance; sibling guide switches never duplicate problem totals; recall uses recall_min rather than note_read_min; a budget change preserves history; bottom-jumping does not complete checkpoints; midnight allocates to two days; reload recovers persisted data; reports sum to the heatmap for the same filters.

When development starts, keep plugin source outside the DSA problem catalog, such as a separate plugin project. Install its built files into this vault only for the pilot. The current plan-only task creates no plugin code, installs nothing, and starts no tracking.
