---
title: Dynamic Programming — DSA roadmap
aliases:
- DP study roadmap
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
estimate_basis: Master optimal substructure, overlapping subproblems, memoization vs tabulation, state reduction, monotonic tails arrays, subsequence prevention state machines, state
  inversion dual knapsack, and sorting-based state reduction
---

# Dynamic Programming — Optimal Substructure & State Transitions

[Study home](../../Study_Home.md) · [Patience sorting](../../patterns/patience-sorting.md) · [State machine DP](../../patterns/state-machine-dp.md) · [Knapsack by Value](../../patterns/knapsack-value-dp.md) · [Sorting-Based DP](../../patterns/sorting-based-dp.md)

**Prerequisites:** Recursion trees, overlapping subproblems, state transitions, memoization arrays, prefix monotonic invariants, and finite state automaton matching. Allow about 5 minutes for this refresher.

Dynamic Programming solves complex optimization problems by breaking them into overlapping subproblems with optimal substructure. In subsequence problems such as Longest Increasing Subsequence (LIS), standard $O(N^2)$ transitions accelerate to $O(N \log N)$ by tracking the smallest possible tail of each length via `lower_bound`. In string constraint problems, tracking the progress of an incoming stream against a forbidden target collapses exponential deletion combinations into a linear **State Machine DP** across bounded match indices. When constraint capacities are astronomically large but the value domain is small, **State Inversion** flips the DP table to compute minimal weight required per unit profit. When competing multi-resource quotas threaten a 3D state explosion, **Sorting-Based State Reduction** orders items by one metric to make its allocation greedy, collapsing an entire dimension.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | [Longest Increasing Subsequence in O(N log N)](lis/lis-in-n-log-n/problem.md) | Patience sorting, monotonic tails, predecessor backtracking | 35 min | 6 min | 20 min |
| 2 | [Hard Problem (Subsequence Prevention DP)](string-dp/hard-problem/problem.md) | State machine DP, prefix matching DFA, minimum deletion cost | 30 min | 6 min | 20 min |
| 3 | [Count binary strings avoiding 0100](string-dp/subsequence-and-substring/problem.md) | State machine counting, subsequence progress vs substring fallback | 55 min | 8 min | 35 min |
| 4 | [Count binary strings: three-bit history](string-dp/count-of-binary-strings/problem.md) | Last-bits counting DP, safe sentinel, shared memoization | 40 min | 7 min | 25 min |
| 5 | [Knapsack 2 (Large Capacity / Value-State DP)](knapsack/knapsack-2/problem.md) | Dual knapsack DP, state inversion by value, 64-bit sentinel | 40 min | 6 min | 25 min |
| 6 | [Max Values (Quota DP with Sorting-Based State Reduction)](sorting-based/max-values/problem.md) | Sorting-based DP, greedy prefix invariant, state space reduction | 40 min | 6 min | 25 min |

**Roadmap totals (indexed problems only):** first pass 245 min = 5 min topic introduction + 240 min canonical problems. Review-only recall totals 39 min; timed re-solving totals 150 min.

## Problem directory

Define the state and base cases before the recurrence. Compare with brute force on a tiny input, then identify which earlier states must remain in memory.

[Study plan](../../docs/study-plan.md) · [All topics](../../Study_Home.md#topics)

| Order | Exercise | Group |
| ---: | --- | --- |
| 1 | [Recursive to Iterative DP](techniques/recursive-to-iterative-dp/problem.md) | Techniques |
| 2 | [Buy and Sell Stocks 1](../../practice-sets/minimal/set-03/buy-and-sell-stocks-1/problem.md) | Minimal · Set 03 |
| 3 | [Buy and Sell Stocks 2](../../practice-sets/minimal/set-03/buy-and-sell-stocks-2/problem.md) | Minimal · Set 03 |
| 4 | [Bricks Coloring](bricks-coloring/problem.md) | Dynamic Programming |
| 5 | [Grid Profit with Window Maxima](iterative-dp/grid-profit-with-window-maxima/problem.md) | Iterative DP |
| 6 | [Number of Paths in Grid 3](optimizations/number-of-paths-in-grid-3/problem.md) | Optimizations |
| 7 | [Max Sum in Grid](../../practice-sets/standard/set-03/max-sum-in-grid/problem.md) | Standard · Set 03 |
| 8 | [Kadane Twist](optimizations/kadane-twist/problem.md) | Optimizations |
| 9 | [Prime Subsequence](optimizations/prime-subsequence/problem.md) | Optimizations |
| 10 | [Mountain Array 2](../../practice-sets/achiever/set-03/mountain-array-2/problem.md) | Achiever · Set 03 |
| 11 | [Weighted Job Scheduling](../../practice-sets/achiever/set-03/weighted-job-scheduling/problem.md) | Achiever · Set 03 |
| 12 | [Bugs in Code](optimizations/bugs-in-code/problem.md) | Optimizations |
| 13 | [Candies](iterative-dp/candies/problem.md) | Iterative DP |
| 14 | [Word Break](../../practice-sets/standard/set-04/word-break/problem.md) | Standard · Set 04 |
| 15 | [Make Palindrome](../../practice-sets/standard/set-05/make-palindrome/problem.md) | Standard · Set 05 |
| 16 | [LCS of Three Strings](../../practice-sets/standard/set-05/lcs-of-3-strings/problem.md) | Standard · Set 05 |
| 17 | [Distinct Subsequences 2](string-dp/distinct-subsequences-2/problem.md) | String DP |
| 18 | [Uncommon Subsequences](../../practice-sets/achiever/set-05/uncommon-subsequences/problem.md) | Achiever · Set 05 |
| 19 | [the Larger String](digit-dp/the-larger-string/problem.md) | Digit DP |
| 20 | [Stone Game](iterative-dp/stone-game/problem.md) | Iterative DP |
| 21 | [Deque](interval-dp/deque/problem.md) | Interval DP |
| 22 | [Merge Elements](interval-dp/merge-elements/problem.md) | Interval DP |
| 23 | [Merge Elements 2](interval-dp/merge-elements-2/problem.md) | Interval DP |
| 24 | [Remove Marbles](interval-dp/remove-marbles/problem.md) | Interval DP |
| 25 | [Destroy Colored Gemstones](interval-dp/destroy-colored-gemstones/problem.md) | Interval DP |
| 26 | [Max Sum Path](tree-dp/max-sum-path/problem.md) | Tree DP |
| 27 | [Subset Nodes](tree-dp/subset-nodes/problem.md) | Tree DP |
| 28 | [Maximum Cost Tree](tree-dp/maximum-cost-tree/problem.md) | Tree DP |
| 29 | [K-Coloring a Tree](tree-dp/k-coloring-tree/problem.md) | Tree DP |
| 30 | [Student Happiness](bitmask-dp/student-happiness/problem.md) | Bitmask DP |
| 31 | [Chess and GCD](bitmask-dp/chess-and-gcd/problem.md) | Bitmask DP |
| 32 | [Minimum Edge Deletion to DAG](bitmask-dp/minimum-edge-deletion-to-dag/problem.md) | Bitmask DP |
| 33 | [Simple Cycles in a Graph](bitmask-dp/simple-cycles-in-a-graph/problem.md) | Bitmask DP |
| 34 | [Tiling](bitmask-dp/tiling/problem.md) | Bitmask DP |
| 35 | [D Magic Number](digit-dp/d-magic-number/problem.md) | Digit DP |
| 36 | [Max Area Rectangle](grid-dp/max-area-rectangle/problem.md) | Grid DP |
| 37 | [Sort the Strings](string-dp/sort-the-strings/problem.md) | String DP |
| 38 | [Cleaning Window](grid-dp/cleaning-window/problem.md) | Grid DP |
| 39 | [Maximizing the Cost](maximizing-the-cost/problem.md) | Dynamic Programming |
| 40 | [State Rotation](techniques/state-rotation/problem.md) | Techniques |
| 41 | [Cherry Pickup](state-space-reduction/cherry-pickup/problem.md) | State Space Reduction |
| 42 | [Travel Optimisation](optimizations/travel-optimisation/problem.md) | Optimizations |
| 43 | [Zenga Tower](optimizations/zenga-tower/problem.md) | Optimizations |
| 44 | [Palindromic Paths](optimizations/palindromic-paths/problem.md) | Optimizations |
| 45 | [Stone Jumps](../../practice-sets/standard/set-01/stone-jumps/problem.md) | Standard · Set 01 |
| 46 | [Non Consecutive Sum](../../practice-sets/standard/set-01/non-consecutive-sum/problem.md) | Standard · Set 01 |
| 47 | [Message Decoding](../../practice-sets/standard/set-01/message-decoding/problem.md) | Standard · Set 01 |
| 48 | [Count of Binary Strings](string-dp/count-of-binary-strings/problem.md) | String DP |
| 49 | [Buy and Sell Stocks 3](../../practice-sets/standard/set-01/buy-and-sell-stocks-3/problem.md) | Standard · Set 01 |
| 50 | [Buy and Sell Stocks 4](../../practice-sets/standard/set-01/buy-and-sell-stocks-4/problem.md) | Standard · Set 01 |
| 51 | [No of Paths in Grid 2](grid-dp/no-of-paths-in-grid-2/problem.md) | Grid DP |
| 52 | [Max Sum Square](grid-dp/max-sum-square/problem.md) | Grid DP |
| 53 | [Max Product Subarray](../../practice-sets/standard/set-04/max-product-subarray/problem.md) | Standard · Set 04 |
| 54 | [Longest Increasing Subsequence in O(n log n)](lis/lis-in-n-log-n/problem.md) | LIS |
| 55 | [Knapsack 2](knapsack/knapsack-2/problem.md) | Knapsack |
| 56 | [Edit Distance](string-dp/edit-distance/problem.md) | String DP |
| 57 | [Longest Common Substring](../../practice-sets/standard/set-05/longest-common-substring/problem.md) | Standard · Set 05 |
| 58 | [Interleaved Strings](../../practice-sets/achiever/set-01/interleaved-strings/problem.md) | Achiever · Set 01 |
| 59 | [Subsequence and Substring](string-dp/subsequence-and-substring/problem.md) | String DP |
| 60 | [Hard Problem](string-dp/hard-problem/problem.md) | String DP |
| 61 | [Max Values](sorting-based/max-values/problem.md) | Sorting Based |
| 62 | [Tallest Stack](../../practice-sets/standard/set-01/tallest-stack/problem.md) | Standard · Set 01 |
| 63 | [The Witcher II](../../practice-sets/achiever/set-03/the-witcher-2/problem.md) | Achiever · Set 03 |
| 64 | [Vacation](vacation/problem.md) | Dynamic programming |
| 65 | [Subset Sum Queries](subset-sum-queries/problem.md) | Dynamic programming |
| 66 | [Minimum Sum of Partition Minima](minimum-sum-of-partition-minima/problem.md) | Draft |
| 67 | [Number of Longest Increasing Subsequences](count-lis/problem.md) | Dynamic programming |
| 68 | [Take 1, 2 or 3 Stones](take-1-2-or-3-stones/problem.md) | Dynamic programming |
| 69 | [String Diff](string-diff/problem.md) | Dynamic programming |
| 70 | [Print a Longest Common Subsequence](print-lcs/problem.md) | Dynamic programming |
| 71 | [Rod Cutting Problem](rod-cutting-problem/problem.md) | Draft |
| 72 | [AtCoder K — Stones](atcoder-k-stones/problem.md) | Dynamic programming |
| 73 | [Subtraction Game](subtraction-game/problem.md) | Dynamic programming |
| 74 | [Binary Strings Without Subsequence 010](binary-strings-without-subsequence-010/problem.md) | Dynamic programming |
| 75 | [Distinct Subsequences of S](distinct-subsequences-of-s/problem.md) | Dynamic programming |
| 76 | [Maximum Score on a Grid](maximum-score-on-a-grid/problem.md) | Dynamic programming |
| 77 | [Convex Polygon Triangulation](convex-polygon-triangulation/problem.md) | Dynamic programming |
| 78 | [Balanced Brackets Sequence](balanced-brackets-sequence/problem.md) | Dynamic programming |
| 79 | [Maximum Sum of K Subarrays](maximum-sum-of-k-subarrays/problem.md) | Dynamic programming |
| 80 | [Frog 2](frog-2/problem.md) | Dynamic programming |
| 81 | [ACODE](acode/problem.md) | Dynamic programming |
