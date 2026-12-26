---
title: "Avoid 0100 — bitmask pitfalls"
aliases:
  - "Subsequence and substring — bitmask defect trace"
type: approach
topic: dynamic_programming
patterns:
  - state_machine_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
parent_problem: "[[Dynamic_Programming/String_Based/subsequence_and_substring/problem]]"
approach: bitmask_pitfalls
note_read_min: 3
estimate_basis: "Two concrete defect traces: Boolean collapse and invalid memo indexing"
---

# Bitmask pitfalls

[Home](../../../Study_Home.md) · [DP](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Main guide](./substring_fallback.md) · [Source: rec3](./solution.cpp)

**Optional defect comparison · read and trace: 3 minutes.** Trace the saved implementation's defects.

## Recognition

- **Concept:** Only the last three bits can complete `0100` on the next bit.
- **Framework:** Fixed four-bit forbidden block → keep a three-bit suffix → eight possible masks.
- **Form:** Intended memoized DP on `(level,lastThree)`, with a length guard against leading padding.

## Visual trace

Watch two actual `1` bits collapse to mask 1.

![Boolean collapse from 11 to mask 001, causing wrong rejection of 1100](./assets/bitmask_boolean.svg)

1. After the first `1`, `lastThree=1`. The submitted `&& 7` converts the next nonzero result to Boolean 1, rather than retaining mask 3.
2. For `1100`, actual masks become `1,1,2`; the last `0` is wrongly forbidden. The corrected bitwise result is shown only for comparison.

The intended invariant is “mask equals the last up-to-three real bits”; the logical operator breaks it. At `n=4`, the implementation counts 14 instead of 15.

Now follow the actual allowed branch after prefix `010`.

![Call 3,2 to 4,5 reaches column 5 beyond dp row 4](./assets/bitmask_bounds.svg)

1. With `n=5`, `(3,2)` appends `1` through the special branch and calls `(4,5)`.
2. The row contains columns 0–4; column 5 lies beyond its boundary. Since `level<n`, the base case does not protect this access.

Correct mask transitions still need eight memo columns; matching logic and memory bounds require separate checks.

## Tactics & mistakes

- Short prefix → require `level>=3` before treating padded mask `010` as three real bits.
- Boolean collapse and table width → both are actual defects; fixing only one does not establish correctness.
- At `n>=5` → undefined behavior prevents a reliable output claim.

**Cost:** The intended eight-mask DP needs O(n) states and stack. The saved implementation has no reliable correctness or complexity guarantee after invalid indexing; its wrapper clears `5N` cells.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| Three bits need how many states? | Eight, numbered 0–7. |
| What does logical AND return? | A Boolean, zero or one. |
| Why does `(4,5)` access the memo here? | `n=5`, so the length base case has not fired. |
