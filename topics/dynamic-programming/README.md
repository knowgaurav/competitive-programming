---
title: "Dynamic Programming — DSA roadmap"
aliases:
  - "DP study roadmap"
type: topic
topic: dynamic_programming
patterns:
  - patience_sorting
  - binary_search
  - state_machine_dp
  - string_dp
  - knapsack_value_dp
  - sorting_based_dp
tags:
  - dsa/type/topic
  - dsa/topic/dynamic_programming
note_read_min: 4
intro_min: 5
estimate_basis: "Master optimal substructure, overlapping subproblems, memoization vs tabulation, state reduction, monotonic tails arrays, subsequence prevention state machines, state inversion dual knapsack, and sorting-based state reduction"
---

# Dynamic Programming — Optimal Substructure & State Transitions

[Study home](../Study_Home.md) · [Patience sorting](../Patterns/patience_sorting.md) · [State machine DP](../Patterns/state_machine_dp.md) · [Knapsack by Value](../Patterns/knapsack_value_dp.md) · [Sorting-Based DP](../Patterns/sorting_based_dp.md)

**Prerequisites:** Recursion trees, overlapping subproblems, state transitions, memoization arrays, prefix monotonic invariants, and finite state automaton matching. Allow about 5 minutes for this refresher.

Dynamic Programming solves complex optimization problems by breaking them into overlapping subproblems with optimal substructure. In subsequence problems such as Longest Increasing Subsequence (LIS), standard $O(N^2)$ transitions accelerate to $O(N \log N)$ by tracking the smallest possible tail of each length via `lower_bound`. In string constraint problems, tracking the progress of an incoming stream against a forbidden target collapses exponential deletion combinations into a linear **State Machine DP** across bounded match indices. When constraint capacities are astronomically large but the value domain is small, **State Inversion** flips the DP table to compute minimal weight required per unit profit. When competing multi-resource quotas threaten a 3D state explosion, **Sorting-Based State Reduction** orders items by one metric to make its allocation greedy, collapsing an entire dimension.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | [Longest Increasing Subsequence in O(N log N)](../Dynamic_Programming/LIS_Based/lis_in_nlogn/problem.md) | Patience sorting, monotonic tails, predecessor backtracking | 35 min | 6 min | 20 min |
| 2 | [Hard Problem (Subsequence Prevention DP)](../Dynamic_Programming/String_Based/hard_problem/problem.md) | State machine DP, prefix matching DFA, minimum deletion cost | 30 min | 6 min | 20 min |
| 3 | [Count binary strings avoiding 0100](../Dynamic_Programming/String_Based/subsequence_and_substring/problem.md) | State machine counting, subsequence progress vs substring fallback | 55 min | 8 min | 35 min |
| 4 | [Count binary strings: three-bit history](../Dynamic_Programming/String_Based/count_of_binary_strings/problem.md) | Last-bits counting DP, safe sentinel, shared memoization | 40 min | 7 min | 25 min |
| 5 | [Knapsack 2 (Large Capacity / Value-State DP)](../Dynamic_Programming/Knapsack_Based/knapsack_2/problem.md) | Dual knapsack DP, state inversion by value, 64-bit sentinel | 40 min | 6 min | 25 min |
| 6 | [Max Values (Quota DP with Sorting-Based State Reduction)](../Dynamic_Programming/Sorting_Based/max_vals/problem.md) | Sorting-based DP, greedy prefix invariant, state space reduction | 40 min | 6 min | 25 min |

**Roadmap totals (indexed problems only):** first pass 245 min = 5 min topic introduction + 240 min canonical problems. Review-only recall totals 39 min; timed re-solving totals 150 min.
