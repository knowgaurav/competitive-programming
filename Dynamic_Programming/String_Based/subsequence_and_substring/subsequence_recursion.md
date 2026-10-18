---
title: "Avoid 0100 — subsequence recursion"
aliases:
  - "Subsequence and substring — memoized prefix matching"
type: approach
topic: dynamic_programming
patterns:
  - state_machine_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
parent_problem: "[[Dynamic_Programming/String_Based/subsequence_and_substring/problem]]"
approach: subsequence_recursion
note_read_min: 3
estimate_basis: "Trace one skipped bit and a two-level completion tree"
---

# Subsequence recursion

[Home](../../../Study_Home.md) · [DP](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Main guide](./substring_fallback.md) · [Rolling counts](./rolling_subsequence.md) · [Source: rec1](./solution.cpp)

**Optional comparison · read and trace: 3 minutes.**

## Recognition

- **Concept:** A subsequence can skip characters without losing earlier matches.
- **Framework:** Fixed target `0100` → only matched-prefix length matters → merge equivalent histories.
- **Form:** Top-down counting DP on `(level,match)`.

## Visual trace

Follow `01100` across the gap.

![Input 01100 matches target 0100 across a skipped 1, progressing through matches 1, 2, 2, 3, 4](./assets/subsequence_progress.svg)

1. The first two bits advance `match` to 2; the next `1` leaves it at 2.
2. The last two zeros advance to 4, so this string contributes zero.

The lower arrows connect selected input bits to the target, showing the gap explicitly. `match` is the longest target prefix already present as a subsequence.

Now count completions below the actual prefix `011`, with `n=5`.

![Recursion tree below 011 with three accepted length-five leaves and rejected 01100](./assets/subsequence_completions.svg)

1. `(3,2)` branches to `(4,3)` after `0` and `(4,2)` after `1`.
2. The left child has one valid completion; the right has two. The root caches 3.

Node labels give `(level,match): returned count`. Earlier bits disappear from the cache key because only progress affects future choices.

## Tactics & mistakes

- Binary alphabet → one bit advances, the other stays; do not double either branch.
- Last bit completes the target → reject `match==4` before accepting `level==n`, as the code does.
- Counting arbitrary target patterns → map bits explicitly; this compact stay/advance recurrence relies on a binary target alphabet.

**Cost:** At most four live states per level: O(n) state work and O(n) recursion stack; the fixed memo table and its full reset add O(N) storage and work. Counts can overflow `int`.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| What does a gap do? | Keeps existing subsequence progress. |
| What does `(3,2)` return here? | Three valid completions. |
| Why reject before the length base case? | A completed forbidden target is already invalid. |
