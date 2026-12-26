---
title: "DSA Revision Tracker — implementation handoff"
aliases:
  - "Revision plugin implementation tasks"
type: support
topic:
patterns: []
tags:
  - dsa/type/support
  - dsa/planning
note_read_min: 35
estimate_basis: "Initial estimate for reading this implementation specification"
created: 2026-10-05
status: completed
---

# DSA Revision Tracker: implementation handoff

Build an Obsidian plugin for tracked revision time, estimate comparisons, checkpoints, reading coverage, a GitHub-style heatmap, and problem/topic reports. This is an implementation specification for another agent; no implementation, installation, or tracking has been performed by this document.

Read [the product and vault plan](./obsidian-plan.md), [the note metadata contract](../.agents/skills/faang-interview-notes/references/obsidian-contract.md), and [the repository instructions](../AGENTS.md). This document resolves implementation choices left open by the product plan. Its behavioral rules are product decisions; the linked API references document available building blocks.

## 1. Agent entry point and scope

Give the implementing agent this prompt:

> Implement the desktop pilot described in revision-tracker-implementation-plan.md. Follow tasks T00–T12 in dependency order. Keep the plugin project outside the DSA repository, preserve existing notes and code, and use a disposable test vault first. Record task status, evidence, dependency versions, and unresolved limitations in the plugin project's IMPLEMENTATION_STATUS.md. Do not mark a checkpoint complete without its listed validation. Prepare build artifacts and a local installation guide; installing in my real vault requires that installation be included in my request. Do not publish the plugin.

Keep plugin source in a dedicated project directory chosen by the maintainer. Preserve existing work when preparing a development checkout. DSA TypeScript solution organization rules apply to DSA solutions; this plugin is application code outside that catalog and must not be converted into solution.cpp/problem folders.

Default plugin ID: **dsa-revision-tracker**. Version: **0.1.0**. Name: **DSA Revision Tracker**. Set isDesktopOnly to true. Set minAppVersion to the lowest actual Obsidian release used for the acceptance run; do not claim untested backward compatibility.

The implementer may create plugin source, tests, fixtures, and a disposable vault under that separate project. Preserve this repo's current uncommitted skills, plans, and .obsidian preferences. Plugin work does not trigger an automatic DSA commit. Stage only intentional files in the plugin repository; do not use git add . or commit unrelated staged changes.

**Pilot scope:** desktop main window; manual Start; Read/Learn/Recall/Re-solve; measured and explicit self-timed/manual time; pause/recovery; estimate snapshots; Reading-view coverage; explicit checkpoints; dashboard and embedded heatmap; daily/problem/topic reports; local exports and basic correction.

**Deferred:** mobile, popout-window tracking, source/Live Preview coverage, automatic session start, VS Code instrumentation, synchronized multi-device aggregation, sophisticated spaced-repetition scheduling, automatic estimate changes, and public distribution. Timing still works in the main-window source/Live Preview view; coverage is unavailable there. Pause on a popout study view with an explanatory message.

The plugin must work with missing metadata. Workspace-wide metadata coverage is a separate task, not a prerequisite for developing the plugin.

## 2. Reference index: verified 5 October 2026

Use the pinned sources below rather than assuming a remembered API or an unchanged master branch. Revalidate against installed types during T00. No API guarantees comprehension, idle detection, reading percentage, or atomic crash-safe journaling; those behaviors are implemented and tested by us.

| ID | Source | Implementation use |
| --- | --- | --- |
| R1 | [Pinned official sample plugin](https://github.com/obsidianmd/obsidian-sample-plugin/tree/07ceb81d1fb3384af611ebf665a1ec42a7e5926d), [entry point](https://github.com/obsidianmd/obsidian-sample-plugin/blob/07ceb81d1fb3384af611ebf665a1ec42a7e5926d/src/main.ts), [build scripts](https://github.com/obsidianmd/obsidian-sample-plugin/blob/07ceb81d1fb3384af611ebf665a1ec42a7e5926d/package.json), [sample instructions](https://github.com/obsidianmd/obsidian-sample-plugin/blob/07ceb81d1fb3384af611ebf665a1ec42a7e5926d/AGENTS.md) | TypeScript/esbuild starter, lifecycle, artifact layout; read its instructions if copied |
| R2 | [Pinned Obsidian API declarations](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts) | Authoritative method signatures; symbol-specific links below |
| R3 | [Obsidian Vault guidance](https://docs.obsidian.md/Plugins/Vault) | File access and preserving existing files |
| R4 | [performance.now](https://developer.mozilla.org/en-US/docs/Web/API/Performance/now) | Monotonic elapsed time; read its sleep/OS caveats |
| R5 | [Page Visibility API](https://developer.mozilla.org/en-US/docs/Web/API/Page_Visibility_API), [focus](https://developer.mozilla.org/en-US/docs/Web/API/Window/focus_event), [blur](https://developer.mozilla.org/en-US/docs/Web/API/Window/blur_event) | Visibility/focus signals; they are different checks |
| R6 | [scrollTop](https://developer.mozilla.org/en-US/docs/Web/API/Element/scrollTop), [scrollHeight](https://developer.mozilla.org/en-US/docs/Web/API/Element/scrollHeight), [clientHeight](https://developer.mozilla.org/en-US/docs/Web/API/Element/clientHeight), [IntersectionObserver](https://developer.mozilla.org/en-US/docs/Web/API/Intersection_Observer_API) | Scroll geometry and visible-section observations |
| R7 | [Luxon API](https://moment.github.io/luxon/api-docs/index.html) | IANA zones, calendar days, midnight boundaries; docs currently identify 3.7.2 |
| R8 | [Vitest guide](https://vitest.dev/guide/), [timer testing](https://vitest.dev/guide/mocking/timers) | Pure-core tests and fake-time integration |
| R9 | [Obsidian properties](https://obsidian.md/help/properties), [internal links](https://obsidian.md/help/links) | Flat frontmatter and note link conventions |
| R10 | [crypto.randomUUID](https://developer.mozilla.org/en-US/docs/Web/API/Crypto/randomUUID), [ResizeObserver](https://developer.mozilla.org/en-US/docs/Web/API/ResizeObserver), [localStorage](https://developer.mozilla.org/en-US/docs/Web/API/Window/localStorage) | IDs, layout observation, and installation-local device identity; feature-detect |
| R11 | [Plugin submission repository](https://github.com/obsidianmd/obsidian-releases) | Future distribution reference only; not a pilot task |

Pinned R2 symbol locations:

| Feature | Exact source location |
| --- | --- |
| Lifecycle-managed listeners/timers | [registerDomEvent / registerInterval](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L3048) |
| Preview container and mode | [MarkdownPreviewView](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L5953), [MarkdownView](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L6132) |
| Metadata and link resolution | [getFirstLinkpathDest / getFileCache](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L6446) |
| Safe frontmatter editing | [processFrontMatter](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L4450) |
| Markdown embed parsing/rendering | [parseYaml](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L7025), [code-block processor](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L7266), [MarkdownRenderChild](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L6010) |
| Dashboard and settings | [registerView](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L7210), [loadData / saveData](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L7329) |
| Note changes | [file-open / active-leaf-change](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L11025), [vault modify / rename](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L10430) |
| Vault reads/writes | [cachedRead](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L10281), [modify / process](https://github.com/obsidianmd/obsidian-api/blob/06b4f1b0a58cfa01d02919a4ba35b92087046c18/obsidian.d.ts#L10330) |

These links document primitives, not a promise that preview DOM selectors remain unchanged. T01 must verify actual scroll-container behavior. Do not interpret getScroll() as a documented percentage.

## 3. Fixed defaults and modules

| Setting | Pilot default |
| --- | --- |
| Start | Explicit command/button; never on mere note open |
| Activity | read, learn, recall, solve |
| Source | measured, self_timed, manual |
| Heartbeat | 1,000 ms |
| Idle cutoff | 90,000 ms after last qualifying activity |
| Long-gap cutoff | More than 5,000 ms between accounting samples |
| Clock-jump tolerance | More than 1,000 ms divergence between wall and monotonic deltas |
| Persistence interval | 10,000 ms plus state transitions |
| Section dwell | 5,000 ms continuously intersecting while eligible |
| Report timezone | UTC |
| Heatmap week | Monday first |
| Default heatmap filter | All activities and sources, source breakdown visible |
| Tracking identity | One running attempt per device |
| Coverage | Main-window Reading view only |
| Date updates | Explicit "Record review" action after successful recall/solve; no silent schedule |
| Data/report roots | revision/data and .obsidian/dsa-revision-tracker/Reports |

Allow validated user settings for idle cutoff, dwell, timezone, and display filters. Keep the accounting heartbeat/gap policy fixed for the pilot. Reject negative/NaN values and invalid zones without losing existing settings.

Suggested module boundaries, all within the separate plugin project:

| Module | Responsibility |
| --- | --- |
| src/main.ts | Plugin lifecycle, commands, view/processor registration |
| src/core/types.ts, validation.ts | Runtime schema checks and shared types |
| src/core/session-engine.ts | Pure state transitions and interval accounting |
| src/core/budgets.ts | Estimate selection, snapshots, comparisons |
| src/core/aggregate.ts, calendar.ts | Deduplication, filters, timezone splitting, totals |
| src/obsidian/note-resolver.ts | Metadata, parent mapping, IDs, rename handling |
| src/obsidian/activity-adapter.ts | Main-window input/focus/view events |
| src/obsidian/reading-adapter.ts | Geometry, visible sections, content revisions |
| src/storage/session-store.ts | Serialized persistence, recovery, validation |
| src/ui/tracker-view.ts, dashboard-view.ts | Controls, progress, reports |
| src/ui/heatmap.ts, heatmap-processor.ts | Shared calendar renderer and note embed |
| src/reports/export.ts | Derived Markdown with real links |
| tests/core, tests/adapters, fixtures | Behavioral tests and disposable notes |

Use strict TypeScript, npm, and the pinned sample's esbuild configuration. Bundle runtime dependencies except Obsidian's host-provided module. Use Luxon 3.7.2 for timezone calendar arithmetic; add its matching TypeScript declarations. Resolve the test/development dependencies in T00, save exact versions/lockfile, and record the Node version that satisfies their engines. Do not leave the sample's obsidian: latest declaration unpinned in the finished project. Do not use npm version's sample script, which stages files as a side effect. Add a test script executing vitest run. Run npm ci thereafter.

## 4. Note identity and budgets

### 4.1 Resolution rules

1. A Markdown note with type: problem is canonical. Legacy problem.md is a canonical candidate, scoped by its full path.
2. An approach/support note with parent_problem must point to an existing canonical Markdown file. Parse the wiki target, excluding display alias; reject heading/block targets for parent identity. Full vault-relative targets are preferred.
3. A legacy guide with no parent property offers its actual sibling problem.md for user confirmation. Save a confirmed mapping in the registry; do not silently pick the first problem.md in the vault.
4. Unresolved parent or duplicate identity blocks a canonical mapping, but allows explicitly labeled uncategorized timing. Do not attribute minutes to an arbitrary topic.
5. Read topic and patterns from the canonical problem. Topic is a primary slug; patterns is a list. Missing topic is uncategorized. Missing titles fall back to the problem directory stem, not "problem".
6. Exclude .agents, .git, .obsidian, assets, Revision, AGENTS.md, and planning notes from implicit candidates. Manual selection can track ordinary uncategorized notes; selecting reports does not accidentally start another session.

Prefer an existing unique revision_problem_id when present. Otherwise generate a UUID and keep it in a plugin-owned registry without editing the source note. Track canonical path changes using vault rename events and update the registry; historical records retain their path snapshot. Offline renames not witnessed by the plugin require an explicit remap; never infer identity from matching stems. Detect duplicate declared IDs and report the conflicting paths.

Generate a device UUID and retain it in installation-local browser localStorage under dsa-revision-tracker/device-id/v1, with the same value recorded in that device's registry. Do not put the identity solely in synced plugin settings: that would copy the writer identity to another machine. If localStorage is unavailable, expose the persistence error instead of silently generating a different identity every reload. If records from another device or overlapping writers are detected, preserve them but keep their aggregation disabled with an explanation. Reclaiming data after reinstall/device replacement is an explicit future import workflow. Do not imply sync support.

### 4.2 Budget selection

| Activity | Primary owner/field | Scope |
| --- | --- | --- |
| read | Starting note / note_read_min | That note's reading attempt |
| learn | Canonical problem / first_learn_min | Learning across its selected guides |
| recall | Canonical problem / recall_min | Whole recall attempt |
| solve | Canonical problem / solve_min | Whole re-solve attempt |

Only finite numeric values greater than zero create a comparison. Zero, strings, missing values, and invalid values are unavailable, shown as "No estimate set"; preserve an unavailable reason. Never parse a prose range into a budget or assume the proposed plan estimates are already in notes.

At Start, snapshot the primary field/value and canonical topic/patterns. On first visiting each guide, snapshot its note_read_min separately. Later source changes affect new attempts, not this attempt's comparisons. All attempts have a fixed activity. Changing activity ends the old attempt as partial and starts a new one through an explicit command.

For Learn, the sidebar may display note time against the note's reading budget alongside problem learning time. Label it "Time on this note / reading budget"; it is an allocation within the same attempt, not a second session. For Recall/Solve, omit this secondary comparison unless explicitly opening reading details.

remainingMs = max(budgetMs - actualMs, 0); overtimeMs = max(actualMs - budgetMs, 0); ratio = actualMs / budgetMs when available. Percent may exceed 100%; completion remains a separate user-confirmed outcome. Display unrounded totals internally and rounded labels only in the UI.

Read attempts bind to one note. Switching notes pauses them, even if the next guide has the same parent. Learn/Recall/Solve may switch between guides of the same canonical problem: close one interval and open the next without resetting the attempt budget. Another problem always pauses the existing attempt; no automatic new attempt.

## 5. Timing state machine and accounting

States: ready, running, paused, finished. Pause reason: user, idle, blur, hidden, note_switch, unsupported_window, long_gap, clock_jump, recovered, or storage_error.

- Start requires an activity, source, and confirmed canonical/uncategorized target. It snapshots metadata and resets last qualifying input to Start time.
- Resume preserves attempt/estimates/checkpoints and creates a fresh clock anchor.
- User Pause never resumes on incidental input.
- Idle/blur/hidden pauses may resume on qualifying input once the main-window bound note is eligible. Returning focus alone does not resume.
- long_gap, clock_jump, recovered, unsupported_window, and storage_error require explicit Resume after conditions are resolved.
- Finish persists outcome and closes the attempt. Recovered attempts are paused; closed-app time is never appended.
- Opening/focusing our sidebar controls retains the bound study note. Another actual study file replaces that binding only according to the note-switch rules. Split panes do not create parallel timers.

The engine accepts an injected clock and event stream; it must not import Obsidian or read the real DOM.

### 5.1 Accounting algorithm

Call accountTo(now) before changing eligibility, note binding, source, or last-input time on every event. A new input must not retroactively make the preceding idle interval eligible.

Use performance.now() for elapsed durations and Date.now() for UTC anchors (R4). On each sample, compute monotonicDelta and wallDelta from previous samples:

1. If either clock went backward, absolute wallDelta - monotonicDelta exceeds 1,000 ms, or either forward delta exceeds 5,000 ms: credit zero for the entire uncertain gap, record the reason, pause, and reset sampling anchors. This deliberately sacrifices uncertain foreground time during a stall rather than crediting sleep.
2. Otherwise intersect the interval with the old state’s eligibility. For measured source, require running, a foreground visible main-window study view, and time no later than lastInput + 90,000 ms.
3. Credit only that intersection. Timestamp it by the running anchor's UTC time plus monotonic offset; start a new anchor on resume. Adjacent compatible intervals may be merged; separate gaps, note/source changes, and clock discontinuities.
4. Process the new event. Scroll, keydown, pointerdown, and touchstart qualify only when originating from the bound study viewport. Explicit Start/Resume, checkpoint, and "Still studying" actions also qualify. Mousemove, unrelated dashboard interactions, and our own heartbeat do not.
5. Persist accumulated intervals at the fixed interval and on transitions.

Use half-open intervals [start, end). Durations are integer milliseconds and equal endUtcMs - startUtcMs for each stored interval. Quantize monotonically so rounding does not create negative or overlapping intervals. Active idle checking uses the eligibility cutoff even when the heartbeat is slightly late.

self_timed source is explicitly selected, disables focus/idle gating, and may count external IDE work. It still excludes clock/suspension gaps. Keep its provenance visible. manual entries provide an explicit start time and duration, are user-reported, have no scroll coverage, and reject overlap with included existing local intervals until the user excludes/corrects the conflicting record. The plugin cannot verify actual IDE activity.

Document the idle allowance: a person who leaves without blurring can accrue up to 90 seconds after their last interaction. This is an estimate of activity, not an assertion that all those seconds were attentive study.

## 6. Data schema, persistence, and corrections

Source-of-truth files:

| Path | Meaning |
| --- | --- |
| .obsidian/dsa-revision-tracker/Data/<device-id>/registry.json | Schema version, canonical-ID/path mappings, confirmed legacy mappings |
| .obsidian/dsa-revision-tracker/Data/<device-id>/sessions/<attempt-id>.json | Versioned attempt snapshot, intervals, checkpoints, coverage, outcome |
| .obsidian/dsa-revision-tracker/Data/<device-id>/recovery/<attempt-id>.json | Latest recoverable running/paused snapshot, never separately aggregated |
| .obsidian/dsa-revision-tracker/Data/<device-id>/amendments/<amendment-id>.json | Audited exclusion/reinclusion of a finalized attempt |
| .obsidian/dsa-revision-tracker/Reports/... | Derived on-demand Markdown reports |

V1 treats session and attempt as the same logical unit: sessionId equals attemptId. One record spans pauses and resumes. Report loading deduplicates by attemptId; copies/conflicts with the same ID are surfaced, not counted twice. Do not load recovery files as additional study sessions.

Create runtime validators and a documented JSON schema in the plugin project. The following complete minimal record fixes required fields and units; extend coverage/checkpoint shapes according to the rules immediately below it:

```json
{
  "schemaVersion": 1,
  "sessionId": "11111111-1111-4111-8111-111111111111",
  "attemptId": "11111111-1111-4111-8111-111111111111",
  "deviceId": "22222222-2222-4222-8222-222222222222",
  "revision": 1,
  "state": "finished",
  "pauseReason": null,
  "activity": "learn",
  "createdAt": "2026-10-05T13:30:00.000Z",
  "finishedAt": "2026-10-05T13:38:00.000Z",
  "timezoneAtStart": "UTC",
  "problem": {
    "id": "33333333-3333-4333-8333-333333333333",
    "pathAtStart": "topics/linked-lists/copy-list-with-random-pointers/problem.md",
    "titleAtStart": "Copy list with random pointers",
    "topicAtStart": "linked_list",
    "patternsAtStart": ["interweaving", "pointer_rewiring"]
  },
  "budget": {
    "field": "first_learn_min",
    "ownerPath": "topics/linked-lists/copy-list-with-random-pointers/problem.md",
    "minutes": 75,
    "unavailableReason": null
  },
  "noteBudgets": [{
    "path": "topics/linked-lists/copy-list-with-random-pointers/interweaving.md",
    "field": "note_read_min",
    "minutes": 15
  }],
  "intervals": [{
    "id": "44444444-4444-4444-8444-444444444444",
    "notePath": "topics/linked-lists/copy-list-with-random-pointers/interweaving.md",
    "source": "measured",
    "startUtcMs": 1791207000000,
    "endUtcMs": 1791207480000,
    "durationMs": 480000
  }],
  "coverage": [],
  "checkpoints": [],
  "interruptions": [],
  "outcome": {
    "completion": "partial",
    "assistance": "unreported",
    "confidence": null
  }
}
```

The example uses fixed valid UUIDs for a fixture; generate fresh runtime UUIDs. An uncategorized record uses problem: null. An unavailable budget has minutes: null and a nonempty unavailableReason. Paused records require pauseReason; running/finished records use null. Paused/running records have finishedAt/outcome null; finished outcome uses completion: completed or partial, assistance: independent, hints, or unreported, and confidence: null or integer 1–5. An interruption entry has reason and atUtcMs. No completion is inferred from time or scroll.

Checkpoint events require eventId, checkpointId, checked boolean, and atUtcMs. Use stable IDs invariant, trace, edge_cases, complexity, implement_test. Read defaults to trace; Learn to all five; Recall to the first four; Solve to all five. Latest event for each checkpoint determines its current state; preserve unchecked events in history. Completion remains explicit even with all checks selected.

Coverage entries require notePath, contentHash, maxDepthPct, sectionIds, visitedSectionIds, and updatedAtUtcMs. Store one summary per note/content hash; percentages are 0–100 or null when unavailable. No raw keys, scroll-event stream, or note content is stored. Source notes are only read for identity and content-version calculation.

Persist writes serially. For the pilot, keep two alternating validated recovery generations and an explicit revision number, select the highest valid generation on startup, and never claim crash safety from an unverified rename/write primitive. The table's recovery filename is a logical base; use <attempt-id>.a.json and .b.json. Finalize to sessions first, validate readback, then retire recovery only after success. Treat a recovered already-finalized ID as the same attempt.

At startup, load validated finalized records lazily; recover the latest valid unfinished snapshot paused. Malformed/newer-schema files remain untouched and appear in an errors panel. If storage fails, stop accruing new time, retain in-memory data, and show retry/export actions. Do not report unsaved time as durable.

A basic correction writes an amendment with ID, targetAttemptId, action exclude or include, reason, and timestamp. Reports resolve the latest local amendment and preserve excluded records. A manual replacement is a new record referencing replacedAttemptId; include it only after the prior attempt is excluded. Do not edit someone else's data file or silently erase history.

## 7. Coverage and checkpoint adapter

Use MarkdownView's public preview container/mode (R2). Inside that container discover the actual scroll element by runtime geometry/computed overflow and verify it in T01; do not spread a private CSS selector throughout the plugin. Exclude nested code-block scrollers. Rebind after note/mode/layout changes and remove old listeners.

Depth = clamp(scrollTop / (scrollHeight - clientHeight) * 100, 0, 100) when there is positive scrollable height. Otherwise show "Fits on screen" with depth unavailable. Maximum depth is the largest observed depth for that content version. Bottom-jumping does not imply visited sections.

Build the expected section list from Markdown heading metadata, including an introductory section when present. IDs use heading text, duplicate ordinal, and content version. Observe rendered section anchors inside the verified scroll root using IntersectionObserver plus dwell timers (R6). A section is visited only after at least 5,000 continuous eligible ms while its anchor/sentinel is visible; reset dwell when hidden/out of view/paused. This deliberately measures observed sections, not comprehension of every paragraph.

Preview rendering can be virtualized; absence from the rendered DOM does not mean the note has fewer sections. Keep the denominator from metadata and mark observation unavailable if no reliable mapping exists. Test long sections, duplicate headings, short notes, SVG-heavy guides, lazy loading, and layout resize. Coverage must fail gracefully while the timer continues.

Hash source content using a stable browser-compatible implementation. Edits invalidate the previous coverage version; retain previous summaries for history and show current-version coverage separately. Resizing does not reset the version. Do not create persistent markers in original Markdown.

Checkpoint buttons record explicit events. Suggesting a checkpoint after visiting a section is optional and off by default. Never auto-check a recall milestone.

## 8. Aggregation, heatmap, and reports

### 8.1 Shared query contract

All views/exporters call the same aggregation functions. Query fields: startDate/endDate inclusive local ISO dates; timezone; optional primary topic; optional problemId; activities; sources. Internally convert the dates to a UTC half-open range and clip intervals to it. The pilot aggregates only finalized, included records; finishing an attempt updates the calendar. Unfinished/recovered drafts appear in a separate current-attempt panel, not calendar totals. Finish a recovered attempt as partial to include its saved activity. This keeps exports and dashboard totals comparable without counting recovery snapshots twice.

Keep durations in ms through filtering, clipping, and daily allocation. Each included interval contributes once to its problem and primary topic. Note-level breakdown is a subdivision, not an additional amount. Missing topic/problem remains an explicit uncategorized group. Historical grouping uses topicAtStart; current names/paths may be used for display via the registry. Do not silently rewrite old classification.

Split intervals at calendar midnights in the requested IANA zone using Luxon: startOf("day"), plus({days: 1}), and UTC millisecond conversion. Do not add a fixed 24 hours. Changing report timezone may move dates but must preserve total duration. Skip zero-length intervals.

Activity totals are clipped to the date window. Estimate-comparison tables instead select completed attempts whose finishedAt falls in the window, applying the same topic/activity/source filters. Use each entire attempt only when its included intervals all match the selected source filter; otherwise omit its ratio and explain the partial-source comparison. Label comparison totals separately from calendar activity because attempts can span dates.

Show ratios per attempt and median ratio grouped by the same activity and estimate field. Missing budgets produce no ratio. A topic's completed-attempt planned total may include repeat attempts; label it "Budget for completed attempts", distinct from the unique-problem roadmap. Never compare lifetime minutes to one first-learning budget.

### 8.2 Heatmap

Render a seven-row Monday-first CSS grid with real button cells, week columns, month labels, legend, tooltip, and keyboard navigation. Start at the Monday preceding/on January 1; include enough columns for all dates through December 31, including leap years. Out-of-year cells are disabled and uncolored.

Intensity by raw milliseconds: 0; >0 and <900,000; 900,000–<1,800,000; 1,800,000–<3,600,000; >=3,600,000. Labels use "<1 min" below 60,000 ms and one decimal minute elsewhere. A day tooltip includes date, total, source/activity breakdown, and unique problems. Click opens the identical filtered day query.

Use theme-compatible CSS, visible focus, text alternatives, and no remote chart scripts. Embed the same component in notes with a registered code-block processor:

```revision-heatmap
year: 2026
topic: linked_list
activity: recall
source: all
```

Embed grammar: optional year integer 1900–2100, topic nonempty slug, problem UUID, activity all/read/learn/recall/solve/revision, source all/measured/self_timed/manual. activity: revision means recall + solve. Defaults are current year in report timezone and all filters. Reject unknown keys/types with a readable inline error; never evaluate arbitrary JavaScript. Register render children/subscription cleanup so note rerenders do not duplicate listeners. Note embeds render in Reading view for the pilot; dashboard works independently.

### 8.3 Reports and exports

Dashboard tabs: Calendar, Problems, Topics. Add day details and attempt details. Include measured/self-timed/manual breakdown, available budget comparisons, outcome/checkpoints, and missing-metadata warnings.

Export on command to .obsidian/dsa-revision-tracker/Reports/Daily/<date>.md, problems/<problem-id>.md, or topics/<kebab-case>/README.md. Put filters/timezone/generated timestamp in report frontmatter and use correct relative Markdown links to the canonical note. Include a plugin-generated marker; do not overwrite an existing unmarked/user-authored file. Choose a new filename on collision. Generated report content is disposable; raw logs are authoritative.

A "Record review" action appears only after a user-finished Recall/Solve. It asks for an explicit review date and optional next date, defaults review date to the local finish date, and uses processFrontMatter only after the action. Preserve other properties. Do not automatically update status, estimates, or actual_* fields; reports already provide actuals. Advanced scheduling is deferred.

## 9. Tasks, dependencies, and acceptance checkpoints

Every task begins unchecked. In IMPLEMENTATION_STATUS.md record: status, changed paths, commands/results, manual observations, pinned dependency/environment versions, and known limitations. "Blocked" must name the concrete blocker; never substitute simulated evidence for an Obsidian acceptance run.

- [x] **T00 — Bootstrap and lock the environment** (no dependencies; R1/R2/R8).
  Create the sibling project from the pinned sample if empty; read its copied AGENTS.md. Record Node/npm/Obsidian versions; pin dependencies and lockfile. Set ID/name/version/desktop scope, add strict types and test scripts. Read available methods from installed types.
  **Checkpoint C0:** npm ci, npm run lint, npm run build, npm test pass; artifacts exist; build script changes no git index; fixture tests do not import the runtime obsidian module.

- [x] **T01 — Prove the Obsidian integration surface** (T00; R1/R2/R5/R6).
  Use a disposable vault to inspect main-window binding, sidebar focus, split panes, Markdown modes, and actual Reading-view scrolling. Document accepted adapters/selectors in ADAPTER_NOTES.md with app version. Measure sleep/focus transitions. Remove diagnostic listeners afterward.
  **Checkpoint C1:** observable file binding and scroll geometry work on long/short/SVG-heavy notes; source mode reports unavailable coverage; popout handling is explicit. If a capability is unavailable, keep it recorded and preserve supported behavior—do not invent a private API.

- [x] **T02 — Metadata, stable identity, and budget resolver** (T00; R2/R9/R10).
  Implement section 4 and registry validators. Add copied pilot notes/metadata only in fixtures; preserve actual solutions/notes in this repo.
  **Checkpoint C2:** full-path parent links resolve; duplicate basenames/IDs cannot misattribute; missing/invalid budgets stay unavailable; guide learning and reading budgets are selected independently; aliases and rename mappings are covered.

- [x] **T03 — Pure session engine** (T00/T02; R4/R5/R8).
  Implement section 5 with injected clocks/events. Include measured/self-timed sources, fixed activity, pauses, and note switch rules.
  **Checkpoint C3:** timing matrix in section 10 passes; no interval duplication, retroactive idle credit, or time-budget-derived completion.

- [x] **T04 — Persistence and recovery** (T02/T03; R2/R3).
  Implement section 6 validators, serialized writes, alternating recovery snapshots, finalization/deduplication, errors, amendments, and manual entries.
  **Checkpoint C4:** corrupted newest recovery uses the older valid generation; finalized/recovery duplicates count once; write failure pauses; records survive reload; corrupt/newer-schema records remain intact.

- [x] **T05 — Tracker controls and activity adapter** (T01/T03/T04; R1/R2/R5).
  Add Start/Pause/Resume/Finish, mode/source selection, "Still studying", sidebar budgets, manual entry/exclusion controls, and status indicator. Attach bounded listeners; no capture of typed contents.
  **Checkpoint C5:** a real short session matches eligible time; blur/idle/user pause differ correctly; sidebar focus keeps the bound note; Start is required; unload leaves no timers/listeners.

- [x] **T06 — Explicit checkpoints and coverage** (T01/T04/T05; R2/R6/R10).
  Implement section 7, checkpoint history, content-version coverage, graceful unavailable state, and dwell lifecycle.
  **Checkpoint C6:** jump-to-bottom only changes depth; sections require dwell; user checks remain separate; edits reset current coverage; re-render/resize never duplicate observations.

- [x] **T07 — Calendar splitting and aggregation core** (T03/T04; R7/R8).
  Implement section 8.1 and full test dataset. Include amendments, null metadata, source filters, and historical budget comparisons.
  **Checkpoint C7:** raw total = sum(day activity totals) = sum(primary-topic activity totals), under identical filters; timezone/DST/leap-year tests pass; comparisons do not conflate full attempts with clipped activity.

- [x] **T08 — Dashboard heatmap and reports** (T05/T07; R2).
  Build the shared renderer and Calendar/Problems/Topics views with date/activity/source filters and budget-aware drilldown.
  **Checkpoint C8:** exact intensity boundaries pass; day details match cells; topic/problem drilldowns match shared queries; keyboard/table alternative works; no external network is required.

- [x] **T09 — Embedded heatmap** (T08; R2/R9).
  Register revision-heatmap processor, validate grammar, and reuse renderer. Document Reading-view support.
  **Checkpoint C9:** two embeds with different filters remain independent; invalid configs show errors; rerender/unload releases subscriptions; dashboard and embed agree for the same query.

- [x] **T10 — Markdown export and explicit review action** (T02/T04/T07/T08; R2/R3/R9).
  Export daily/problem/topic reports and review dates per section 8.3.
  **Checkpoint C10:** generated links resolve at actual directory depths; unknown files are not overwritten; source problem is modified only after the explicit review action; unrelated frontmatter remains intact.

- [x] **T11 — Integrated pilot and performance** (T05–T10; all relevant references).
  Run the section 10 matrix against the disposable vault. Seed 10,000 validated intervals across a year; make calendar/filter interactions responsive and avoid rescanning all source notes on every heartbeat. Record measured timings and listener counts.
  **Checkpoint C11:** build/lint/test pass; documented end-to-end evidence covers timer, save/reload, heatmap, drilldown, and embed. Any untested desktop behavior is labeled instead of called supported.

- [x] **T12 — Handoff artifacts** (T11; R1).
  Prepare main.js, manifest.json, styles.css, README, schema docs, ADAPTER_NOTES.md, IMPLEMENTATION_STATUS.md, and CHANGELOG. Keep build artifacts out of source commits when sample instructions require it; package them as release-ready files.
  **Checkpoint C12:** clean npm ci/build reproduces artifacts; README gives exact vault installation/removal steps and preserves Revision data on removal; no real-vault install or publishing has been assumed.

Milestones: **M1 = C0–C5** (reliable budget-aware tracking); **M2 = C7–C9 plus M1** (heatmap/reports and embeds); **M3 = C6/C10–C12 plus M2** (full pilot). Some core tasks can be implemented independently, but milestone evidence is integrated.

## 10. Deterministic test matrix

For measured-time tests, generate 1-second heartbeats unless a case explicitly specifies a stall. Qualifying input is an event with no key contents. The clock/adapter harness controls visibility, focus, file, and metadata.

| ID | Input | Required result |
| --- | --- | --- |
| A01 | Start; 480 seconds; qualifying input every 60 seconds | 480,000 ms measured |
| A02 | Start; no more input; 180 seconds of normal heartbeats | Exactly 90,000 ms; idle paused |
| A03 | Start; blur at 20 seconds; input on return at 80; finish at 100 | 40,000 ms; blurred gap excluded |
| A04 | User Pause at 20; incidental inputs; explicit Resume at 80; finish at 100 | 40,000 ms; input did not override Pause |
| A05 | Count 10 seconds; next callback arrives 600 seconds later | Still 10,000 ms, long_gap paused, explicit Resume required |
| A06 | Monotonic delta 1 second but wall clock jumps 1 hour | Current sample credited zero; clock_jump paused |
| A07 | Same-problem guides: 120 seconds in A then 180 in B, Learn | One attempt, 300,000 ms; per-note totals 120,000 + 180,000 |
| A08 | Same switch in Read | A pauses at 120,000 ms; no B time until explicit new Read start |
| A09 | Note read=15, parent learn=75, recall=12, solve=35 | Each mode snapshots its own correct field; guide allocation never added twice |
| A10 | Recall budget 12 at Start, changed to 20 during attempt | Current snapshot stays 12; next attempt uses 20 |
| A11 | Budget missing/string/zero/NaN | Trackable with unavailable budget, no ratio/divide-by-zero |
| A12 | Reported manual interval overlaps an included measured interval | Entry rejected with conflict details; no increased total |
| A13 | Jump to bottom; 0 dwell/checks | Depth may reach 100%; no automatic completion/checkpoints |
| A14 | Section visible 4 seconds then leaves; later 5 continuous eligible seconds | First exposure unvisited; second visited |
| A15 | Short note fits on screen | "Fits on screen"; no depth-derived completion |
| A16 | Content hash changes after edit | Old coverage retained; current version resets |
| A17 | Recovery revision 8 malformed, revision 7 valid | Recover 7 paused; no app-closed duration |
| A18 | Final record and recovery share an attempt ID | One included attempt |
| A19 | Two identical IDs contain different finalized content | Conflict surfaced; not silently double-counted |
| A20 | One attempt excluded, later reincluded by amendment | Reports follow latest action, history preserved |
| A21 | Interval 2026-10-05 23:58 to 2026-10-06 00:03 UTC | 120,000 ms on Oct 5; 180,000 on Oct 6 |
| A22 | Full local day 2026-03-08 America/New_York | 23 hours; midnight splitting uses calendar dates |
| A23 | Full local day 2026-11-01 America/New_York | 25 hours; total duration preserved |
| A24 | Year 2028 heatmap | 366 real date cells; other-year pads disabled |
| A25 | Day totals 0, 1, 899999, 900000, 1800000, 3600000 ms | Intensity levels 0, 1, 1, 2, 3, 4 |
| A26 | Duplicate problem.md paths in two topic folders | Distinct full-path identities and correct parent mappings |
| A27 | Main-window source view; later Reading view | Timing available throughout; coverage unavailable then rebinds |
| A28 | Plugin disable/re-enable; embed rerender 10 times | Listener/timer count returns to baseline; no duplicate increments |
| A29 | Read-only/storage failure | Tracking pauses; unsaved data labeled; retry/export available |
| A30 | A completed attempt spans outside date filter | Activity uses clipped intervals; ratio uses full attempt if finish qualifies, labeled separately |

Add adapter tests for splits/sidebar binding, external self-timer, missing/deleted/renamed notes, ID duplication, and user-authored export collisions. Use the actual copied interweaving and iterative/recursive guide shapes as fixtures, but never run their code or change their algorithms.

Commands required for each milestone: npm run lint, npm run build, npm test. Browser DOM simulations validate components; they do not establish Obsidian integration or real sleep behavior. Record the actual app version and observations for C1/C5/C11.

## 11. Effort and final definition of done

Retain the product plan's **34–56 focused-hour** allowance as a rough initial desktop-pilot estimate. This handoff exposes additional robustness work; update the estimate after T01 rather than treating that range as a promise. Ship M1/M2 earlier if useful, but do not mark M3 done with missing C6/C10–C12.

Done means all T00–T12 have evidence, exact dependency/environment versions are recorded, interval/budget accounting passes the matrix, heatmap and reports reconcile, local records survive tested recovery, required links and exports resolve, and unsupported behavior is disclosed. Provide an artifact package and a concise installation guide for the user or next agent.

Do not edit existing skills just to start implementation. After the pilot proves the schema, a separate skill-maintenance task can add optional checkpoint/identity fields without changing the established note budget fields or user code.
