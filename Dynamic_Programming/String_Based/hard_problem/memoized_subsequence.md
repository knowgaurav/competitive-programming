---
title: "Hard Problem — Memoized subsequence avoidance"
aliases:
  - "Hard Problem — Keep or delete visual trace"
type: approach
topic: dynamic_programming
patterns:
  - state_machine_dp
  - string_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
  - dsa/pattern/string_dp
parent_problem: "[[Dynamic_Programming/String_Based/hard_problem/problem]]"
approach: memoized_subsequence
note_read_min: 3
estimate_basis: "Read a six-character trace, compare two deletion branches, and check the terminal guard"
---

# Hard Problem — Memoized subsequence avoidance

[Home](../../../Study_Home.md) · [Dynamic Programming](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md)

[Source implementation](./solution.cpp): `helper(lvl, matchIdx)`. **Main revision guide · read and trace: 3 minutes**, included in the problem’s complete 6-minute review.

## Recognition

**Concept:** Track a forbidden subsequence.

**Framework:** Weighted deletions + four-letter target → reuse suffix answers for four match lengths.

**Form:** Memoization on `(lvl, matchIdx)`; each answer is the minimum **remaining** deletion cost.

## Visual trace

### 1. Gaps preserve progress

Watch `matchIdx` for `haaxrd`, costs `[9,2,3,8,7,6]`.

![Keeping haaxrd advances matchIdx through 0,1,2,2,2,3,4](./assets/memoized_progress.svg)

1. `h` then the first `a` reach state 2; another `a` and `x` leave it there.
2. `r`, then `d`, reach forbidden state 4.

The state is the longest prefix of `hard` already matched in the kept characters.

### 2. Pay now or advance

At `helper(1,1)`, compare deleting or keeping the first `a`.

![Deleting both a characters costs 5 while keeping the first a requires at least 6 more](./assets/memoized_choices.svg)

1. Delete it for 2: `helper(2,1)=3`, deleting the second `a`; total 5.
2. Keep it: `helper(2,2)=6`, deleting `d`; total 6.

Cached answers exclude earlier payments; deleting one `a` leaves another available.

### 3. End safely

Watch the final `d` after a kept `har`.

![Deleting the last d reaches helper(6,3) returning zero; keeping it reaches helper(6,4) returning INF](./assets/memoized_terminal_guard.svg)

1. Delete: pay 6, then `helper(6,3)=0`.
2. Keep: `helper(6,4)=INF`, although `lvl==N`.

Check the forbidden state before the end-of-string base case.

## Tactics & mistakes

- Nonmatch → keep for free; nonnegative deletion costs cannot improve that state.
- Same pair → reuse its answer; recursion still needs up to `N` stack frames.
- No `hard` subsequence → answer 0. This file reads a test count before `N`.

**Cost:** `O(4N)` time, `O(N)` auxiliary space: four states per position, plus the recursion stack.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why remember only progress? | Earlier positions matter only through the matched prefix. |
| Delete versus keep? | Pay and hold `matchIdx`, or advance for free. |
| Biggest base-case trap? | State 4 is invalid even at `lvl==N`. |
