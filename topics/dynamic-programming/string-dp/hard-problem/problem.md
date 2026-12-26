---
title: Hard Problem (Subsequence Prevention DP)
aliases:
- CF 1096D Hard Problem
- Subsequence Avoidance DP
- Remove Characters to Avoid Subsequence
type: problem
topic: dynamic_programming
patterns:
- state_machine_dp
- string_dp
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/state_machine_dp
- dsa/pattern/string_dp
note_read_min: 3
first_learn_min: 30
recall_min: 6
solve_min: 20
estimate_basis: Four prefix-match states; complete review includes selected problem sections, three visual traces, and active recall
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 88a6d7b3-3e71-515b-b122-a9af18207c0f
---

# Hard Problem — Revision Sheet

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [State machine DP](../../../../patterns/state-machine-dp.md) · [Source](solution.cpp)

**Budgets:** read 3 min · complete review 6 min · first learning 30 min · timed re-solve 20 min.

| Approach | Time | Auxiliary space | Read + trace |
| --- | --- | --- | --- |
| [Memoized subsequence avoidance — main guide](memoized-subsequence.md) | O(4N) | O(N) | 3 min |

**Core review:** pitch, Concept, Form, and Mistakes (1 min), main guide including diagrams (3 min), recall (2 min). Total 6 minutes; reading and tracing are included, not added again.

**Problem in plain English:** Delete characters from `s` at nonnegative `cost[i]` so the remaining string has no `hard` subsequence. Minimize the total deletion cost.

**Quick pitch:** “Track how much of `hard` the kept characters match; delete the next matching character or advance, rejecting state 4.”

### 1. Concept — what knowledge applies?

**State machine DP:** Replace exponential deletion subsets with four valid prefix-match lengths. `matchIdx == 4` means the forbidden subsequence formed; return `INF`.

### 2. Framework — how do I recognize it?

- Fixed four-letter target → only four valid history states → O(4N) DP.
- Subsequence → gaps preserve progress → mismatches never reset `matchIdx`.
- Nonnegative deletion costs → deleting a nonmatch cannot improve the state → keep it free.

**Company analogies, not interview claims:** Uber fraud-event suppression, Meta obfuscated-content filtering, Google query-token sanitization, Amazon bot-review sequence prevention.

### 3. Form — which reusable solution shape?

**Invariant:** `helper(lvl, matchIdx)` returns minimum remaining cost for `s[lvl..N-1]`; `matchIdx` is the longest prefix of `hard` matched by the kept prefix.

1. Reset the actual `dp[100100][4]` to `-1` per test case.
2. Reject `matchIdx >= 4` **before** returning 0 for `lvl == N`.
3. Reuse a cached pair when available.
4. Match: minimize `cost[lvl] + helper(lvl+1, matchIdx)` versus `helper(lvl+1, matchIdx+1)`; otherwise use `helper(lvl+1, matchIdx)`.
5. Cache and return.

`haaxrd`, costs `[9,2,3,8,7,6]`: deleting both `a`s costs 5. Deleting only the cheapest `a` leaves another `hard` completion.

### 4. Tactics — what should I reuse elsewhere?

- Matching token → pay to hold progress or keep to advance.
- Same `(lvl, matchIdx)` → reuse suffix cost regardless of earlier payments.
- Only the next position is needed → optional bottom-up rolling DP removes recursion and uses O(1) space.

### 5. Mistakes & distinctions — what could go wrong?

- No `hard` subsequence → answer 0; deleting one repeated letter may leave another completion.
- Last character completes `hard` → reject even at `lvl==N`; never index cache column 4.
- Costs can total $10^{14}$ → use 64-bit values, already provided by this file’s macro. `minCost=1e9` is harmless here: both branches overwrite it.
- Actual implementation limits: O(N) recursion depth can overflow the stack; `main` expects a leading test count. The cache has 100100 rows.

**Complexity:** O(4N) reachable-state work and O(N) stack space. The fixed table occupies 400400 integer slots and is fully reset each case; generalized memo storage is O(4N).

**Round 2 / alternative trade-offs (optional):** Initialize `h,a,r,d` to 0: costs to prevent `h`, `ha`, `har`, `hard`. On the corresponding letter update `h += c`, `a=min(a+c,h)`, `r=min(r+c,a)`, or `d=min(d+c,r)`; answer `d`. This is an unimplemented comparison. Multiple forbidden subsequences need combined progress states; Aho–Corasick instead handles forbidden substrings.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — recognition, invariant, and biggest trap?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why four states?** Only the longest matched prefix matters; gaps cannot erase it.
2. **What is cached?** Remaining deletion cost, excluding earlier payments.
3. **Why reject first?** `helper(N,4)` already formed `hard` and must return `INF`.
</details>

## Earlier attempts

- [Recursive deletions](approaches/recursive-deletions.cpp) · 2024-06-25
