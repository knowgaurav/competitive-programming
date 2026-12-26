---
title: "Sorting-Based DP & State Space Reduction"
aliases:
  - "Sorting-Based DP"
  - "Greedy Ordering in DP"
  - "Order-Imposed State Reduction"
type: pattern
topic: dynamic_programming
patterns:
  - sorting_based_dp
tags:
  - dsa/type/pattern
  - dsa/topic/dynamic_programming
  - dsa/pattern/sorting_based_dp
note_read_min: 2
estimate_basis: "Recognize dual-quota competing objectives, impose a sorted order on one dimension to make its allocation greedy in prefix order"
---

# Sorting-Based DP & State Space Reduction

[Home](../Study_Home.md) · [Dynamic Programming](../topics/dynamic-programming/README.md)

**Read:** 2 minutes. When a multi-quota allocation problem requires a high-dimensional state space ($O(N \cdot A \cdot B)$), check if sorting items by one metric makes that metric's choices greedy.

Instead of tracking every quota explicitly in the DP state:
1. Sort items descending by primary value $a_i$ ($a_0 \ge a_1 \ge \dots \ge a_{N-1}$).
2. For any fixed choice of items assigned to quota $B$, the remaining non-$B$ items are evaluated in descending order of $a_i$.
3. By greedy exchange, the first $count_a$ non-$B$ items must be assigned to quota $A$.
4. This makes $num_a = \min(count_a, lvl - num_b)$ completely deterministic in $O(1)$, dropping $num_a$ from the DP table.
5. The state collapses from $(lvl, num_a, num_b)$ to $(lvl, num_b)$, reducing memory and time by $99\%$.

| Problem | Decision to remember |
| --- | --- |
| [Max Values (Quota DP with Sorting-Based State Reduction)](../topics/dynamic-programming/sorting-based/max-values/problem.md) | Pre-sort by $a_i$ descending to derive $num_a = \min(count_a, lvl - num_b)$ dynamically, dropping 3D DP to 2D. |

Cost: $O(N \log N + N \cdot count_b)$ time and $O(N \cdot count_b)$ auxiliary space.
