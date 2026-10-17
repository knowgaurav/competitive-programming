---
title: "Hard Problem (Subsequence Prevention DP)"
aliases:
  - "CF 1096D Hard Problem"
  - "Subsequence Avoidance DP"
  - "Remove Characters to Avoid Subsequence"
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
estimate_basis: "Prefix match state machine (DFA) tracking indices 0..3 of forbidden subsequence 'hard' with 2-way keep/delete choice in O(N) time"
status: unassessed
last_reviewed:
next_review:
---

# Hard Problem — Revision Sheet

[Home](../../../Study_Home.md) · [Dynamic Programming](../../../Topics/Dynamic_Programming.md) · [State machine DP](../../../Patterns/state_machine_dp.md) · [Source](./solution.cpp)

**Budgets:** read 3 min · complete review 6 min · first learning 30 min · timed re-solve 20 min.

**Core review:** pitch, Concept, Form, and Mistakes (3 min), recall check (3 min). Total 6 minutes.

**Problem in plain English:** Given a string $s$ of length $N$ and an array $cost$ where removing $s[i]$ costs $cost[i]$, find the minimum total cost to delete characters so that `"hard"` does NOT appear as a subsequence in the remaining string.

**Quick pitch:** “Model the 4 progress stages of `'h','a','r','d'` as a DFA; at each matching character, either pay its cost to delete it or advance the match state, pruning state 4 as invalid.”

### 1. Concept — what knowledge applies?

- **State Machine DP (DFA):** Collapsing exponential deletion combinations ($2^N$) into a bounded 4-state prefix matching variable `matchIdx` $\in \{0, 1, 2, 3\}$.
- **Forbidden Terminal Pruning:** Any execution path that reaches `matchIdx == 4` completed `"hard"`; prune it by returning `INF`.

### 2. Framework — how do I recognize it?

- Minimize cost to avoid a fixed target subsequence $\to$ Subsequence prevention DP.
- Forbidden sequence has small fixed length ($M = 4$) $\to$ $O(N \cdot M)$ states instead of subset search.
- Subsequence matching $\to$ Non-matching characters are harmless and never reset the match pointer (unlike substring KMP).

**Hypothetical company stories:** Uber fraud sequence suppression, Meta content moderation filtering obfuscated profanity, Google query token sanitization in packet filters, Amazon bot review astroturfing prevention.

### 3. Form — which reusable solution shape?

**Invariant:** `dp[lvl][matchIdx]` stores the minimum deletion cost for suffix $s[lvl..N-1]$ given that prefix `"hard"[0..matchIdx-1]` has already been retained.

1. Allocate `dp[N + 1][4]` initialized to `-1`.
2. Base cases: If `matchIdx >= 4`, return `INF` (forbidden state formed). If `lvl == N`, return `0` (string safely processed).
3. Check cache: If `dp[lvl][matchIdx] != -1`, return cached result.
4. If $s[lvl] == t[matchIdx]$: evaluate two choices:
   - **Delete:** `helper(lvl + 1, matchIdx) + cost[lvl]` (pay cost, hold state).
   - **Keep:** `helper(lvl + 1, matchIdx + 1)` (pay 0, advance state).
   - Set `minCost = min(Delete, Keep)`.
5. Else ($s[lvl] \ne t[matchIdx]$): character cannot advance the current match stage; keep it for free: `minCost = helper(lvl + 1, matchIdx)`.
6. Return `dp[lvl][matchIdx] = minCost`.

### 4. Tactics — what should I reuse elsewhere?

- **Dual-action branch on matching tokens:** Pay cost to freeze progress, or accept token to advance state.
- **Selective subsequence pass-through:** Irrelevant letters (or letters from earlier/later stages) bypass state changes without resetting history.
- **Rolling state space reduction:** Since $dp[lvl]$ only depends on $lvl + 1$, tabulation can run in $O(1)$ auxiliary space using 4 scalars tracking min costs to avoid `"h"`, `"ha"`, `"har"`, and `"hard"`.

### 5. Mistakes & distinctions — what could go wrong?

- **64-bit integer overflow:** Total deletion cost can reach $N \times \max(cost) = 10^5 \times 10^9 = 10^{14}$. Always use `long long` and `INF = 1e18`. Initializing `minCost = 1e9` without 64-bit precision causes truncation bugs.
- **Substring vs Subsequence:** Substrings require failure links on mismatch. Subsequences preserve progress across arbitrary intervening characters.
- **Greedy deletion fallacy:** Greedily removing the cheapest matching letter can fail; a slightly costlier deletion earlier can simultaneously disconnect multiple future completions.

**Complexity:** $O(N \cdot |t|) = O(N)$ time for $N \times 4$ states with $O(1)$ transitions. $O(N \cdot |t|) = O(N)$ auxiliary space for memoization table (reducible to $O(1)$ iterative space).

**Round 2 / alternative trade-offs:** Iterative rolling DP: Maintain 4 accumulator variables `h, a, r, d`. On `'h'`, $h += cost[i]$; on `'a'`, $a = \min(a + cost[i], h)$; on `'r'`, $r = \min(r + cost[i], a)$; on `'d'`, $d = \min(d + cost[i], r)$. Final answer is $d$. Multiple forbidden patterns generalize to Aho-Corasick DFA DP.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — why non-matching characters don't reset state, and how to reach O(1) space?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. In subsequence matching, characters do not need to be contiguous. Intervening letters cannot destroy an already preserved prefix, so non-matching characters are safely ignored without resetting `matchIdx`.
2. When $s[lvl] == t[matchIdx]$, we branch: either pay $cost[lvl]$ to eliminate this character and maintain our current match distance, or take it for free and advance one step closer to danger.
3. Tabulate iteratively: maintaining 4 scalar variables tracking the minimum cost to prevent prefixes `"h"`, `"ha"`, `"har"`, `"hard"` yields $O(1)$ auxiliary memory.
</details>
