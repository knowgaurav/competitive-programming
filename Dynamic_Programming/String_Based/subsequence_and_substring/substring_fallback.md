---
title: "Avoid 0100 — substring suffix fallback"
aliases:
  - "Subsequence and substring — suffix fallback"
type: approach
topic: dynamic_programming
patterns:
  - state_machine_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
parent_problem: "[[Dynamic_Programming/String_Based/subsequence_and_substring/problem]]"
approach: substring_fallback
note_read_min: 4
estimate_basis: "Two short prefix traces covering reset, overlap, and rejection"
---

# Substring suffix fallback

[Home](../../../Study_Home.md) · [DP](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Subsequence comparison](./subsequence_recursion.md) · [Source: rec4](./solution.cpp)

**Main guide · read and trace: 4 minutes**, included in the eight-minute review.

## Recognition

- **Concept:** Remember only the suffix that could grow into `0100`.
- **Framework:** Consecutive bits required → a gap breaks the match → preserve useful suffix overlap.
- **Form:** Memoized state machine counting; states 0–3 mean `""`, `0`, `01`, `010`.

## Visual trace

Watch the green suffix disappear when `01` becomes `011`.

![Actual prefixes 01, 011, 0110, 01100 with suffix states 2, 0, 1, 1](./assets/substring_prefix_trace.svg)

1. At `level=2`, prefix `01` gives `state=2`; appending `1` moves to state 0.
2. Both `0110` and `01100` end in `0`, so both have state 1.

Green cells show the longest useful suffix; blue cells no longer affect the next decision. Unlike [subsequence progress](./subsequence_recursion.md), no forbidden match has formed in `01100`.

Now watch a mismatch retain two useful bits.

![Prefix 010 branches to rejected 0100 or 0101 retaining suffix 01, then 01010 retaining 010](./assets/substring_overlap.svg)

1. From `010`, append `0`: the crossed-out `0100` branch contributes nothing.
2. Append `1`: `0101` ends in `01`, so state 3 falls back to 2; another `0` returns to 3.

`rec4(level,state)` counts legal remaining completions, rather than occurrences already found. Every allowed next bit contributes one recursive branch.

## Tactics & mistakes

- Mismatch → keep the longest useful suffix; always resetting to zero would miss overlapping matches.
- `n=0` → one empty string; for `n=5`, substring avoidance counts 28, versus 26 for subsequence avoidance.
- Large counts / input → the submitted code lacks modular reduction and can overflow or exhaust the recursion stack.

**Cost:** O(n) state work and O(n) recursion stack. The executable additionally owns `5N` memo cells; its wrapper clears all of them, giving O(N+n) total work.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| What survives `0101`? | Suffix `01`, state 2. |
| Why reject `0100`? | The forbidden contiguous block just completed. |
| What does the cache store? | Valid suffix completions for `(level,state)`. |
