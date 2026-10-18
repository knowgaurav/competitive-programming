---
title: "Avoid 0100 — rolling subsequence counts"
aliases:
  - "Subsequence and substring — rolling automaton"
type: approach
topic: dynamic_programming
patterns:
  - state_machine_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
parent_problem: "[[Dynamic_Programming/String_Based/subsequence_and_substring/problem]]"
approach: rolling_subsequence
note_read_min: 3
estimate_basis: "Trace one complete four-state update and the final count"
---

# Rolling subsequence counts

[Home](../../../Study_Home.md) · [DP](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Main guide](./substring_fallback.md) · [Recursive comparison](./subsequence_recursion.md) · [Source: rec2](./solution.cpp)

**Optional comparison · read and trace: 3 minutes.** Each cell groups prefixes with the same matched length.

## Recognition

- **Concept:** Equivalent prefix histories can share a count.
- **Framework:** Every transition advances one position → only the previous layer matters → roll four counts.
- **Form:** Forward state machine DP; `a,b,c,d` count prefixes with matches 0, 1, 2, 3.

## Visual trace

Watch the eight length-three prefixes flow into fifteen legal length-four prefixes.

![Four count buckets flow from 1,3,3,1 to 1,4,6,4; forbidden completion is crossed out; next layer totals 26](./assets/rolling_counts.svg)

1. At `i=3`, counts are `[1,3,3,1]`. The sole prefix in `d` is `010`; appending `0` is crossed out.
2. New `b` receives old `a` on `0` and old `b` on `0`, totaling 4. New `c` receives old `b` on `1` and old `c` on `1`, totaling 6.
3. One more iteration gives `[1,5,10,10]`, totaling 26 for `n=5`.

The arrows label appended bits; the cells hold counts, not bit values. Each row covers all valid prefixes of one fixed length. `a` stays on `1`, and `d` stays on `1` while also receiving old `c` on `0`.

## Tactics & mistakes

- Simultaneous update → compute `newa..newd` from old values before assigning; otherwise one iteration could consume its own new counts.
- Initial layer → `[1,0,0,0]` represents the single empty prefix; summing all four buckets handles `n=0` correctly.
- Numeric growth → `ll` postpones overflow, but the submitted function returns `int`, narrowing the sum; `mod` is never applied.

**Cost:** `rec2` itself takes O(n) time and O(1) auxiliary space. Its wrapper still clears the global `5N` memo cells, making this executable's wrapper O(N+n) time with O(N) global storage.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| What is stored in `d`? | Count of prefixes matching exactly three target positions. |
| Which transition is discarded? | `d` followed by `0`. |
| Why temporary variables? | Every transition must use the previous layer. |
