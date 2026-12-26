---
title: "Max Values — Sorting-Based State Reduction"
aliases:
  - "Max values 2D DP visual guide"
  - "Sorting state reduction DP"
type: approach
topic: dynamic_programming
patterns:
  - sorting_based_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/sorting_based_dp
parent_problem: "[[Dynamic_Programming/Sorting_Based/max_vals/problem]]"
approach: sorting_state_reduction
note_read_min: 4
estimate_basis: "Three focused diagrams tracing 3D to 2D state reduction, greedy ordering invariant on sorted items, and dynamic transition trace"
---

# Max Values — Sorting-Based State Reduction

[Home](../../../Study_Home.md) · [Dynamic Programming](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Source: helper / solve](./solution.cpp)

**Main guide · read and trace: 4 minutes**, included in the 6-minute problem review.

## Recognition

- **Concept:** Sorting items by one value collapses multi-choice resource allocation into a lower-dimensional state space.
- **Framework:** Choosing subsets for two independent quotas $A$ and $B \to$ naive state $(lvl, num_a, num_b)$ requires $O(N \cdot A \cdot B) = 10^7$ operations $\to$ sorting by $a_i$ descending fixes optimal non-$B$ selections.
- **Form:** 2D DP $dp[lvl][num_b]$ where $num_a = \min(count_a, lvl - num_b)$ is computed in $O(1)$.

## Visual trace

Watch the state space shrink from a 10-million-cell 3D cube down to a 100,000-cell 2D grid.

![State Space Reduction: 3D Cube vs 2D Plane](./assets/diagram1_state_space_reduction.svg)

1. Naive 3D state tracks $(lvl, num_a, num_b)$, consuming 80 MB and risking cache misses.
2. Sorting items descending by $a_i$ makes $num_a$ completely deterministic from $lvl$ and $num_b$.
3. Dropping $num_a$ eliminates 99% of the state space, reducing memory to 0.8 MB.

Next, trace why sorting guarantees greedy correctness for Group A.

![Greedy Ordering Invariant on Sorted Items](./assets/diagram2_greedy_sorting_invariant.svg)

1. For any fixed subset assigned to Group B, the remaining items are scanned in descending order of $a_i$.
2. To maximize profit, the first $count_a$ non-$B$ elements encountered must be assigned to Group A.
3. Once Group A reaches capacity ($num_a = count_a$), all subsequent non-$B$ elements are discarded.

Finally, follow the decision tree at state $(lvl, num_b)$.

![DP State Transitions Trace](./assets/diagram3_dp_transition_trace.svg)

1. Branch 1: If $num_b < count_b$, take $b_{lvl}$ and transition to $(lvl+1, num_b+1)$.
2. Branch 2: If item is not taken into B, check $num_a = \min(count_a, lvl - num_b)$. Take $a_{lvl}$ if $num_a < count_a$; otherwise discard with 0 gain. Both lead to $(lvl+1, num_b)$.
3. Base case: At $lvl = N$, return $0$ if both quotas are satisfied; otherwise return $-\infty$.

## Tactics & mistakes

- **Greedy Invariant via Sorting:** Sorting by $a_i$ ensures non-$B$ items are considered in strictly decreasing order of contribution, eliminating an entire search branch.
- **Negative Infinity Sentinel:** Return $-10^{18}$ (`-INF`) for invalid quota states so that dead ends never beat valid zero-profit solutions.
- **Quota Overcounting Trap:** Never check $num_a < count_a$ without updating it dynamically via $\min(count_a, lvl - num_b)$.

**Cost:** $\mathcal{O}(N \log N + N \cdot count_b)$ time ($\approx 0.02$s) and $\mathcal{O}(N \cdot count_b)$ auxiliary space for memoization table `dp[1001][101]`.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why can we eliminate $num_a$ from the DP state? | Sorting descending by $a_i$ guarantees non-$B$ elements greedily fill Group A in prefix order: $num_a = \min(count_a, lvl - num_b)$. |
| What happens when an item is not assigned to B and A is full? | It contributes 0 value and the search advances to $(lvl+1, num_b)$. |
| What is the space reduction factor? | From $O(N \cdot A \cdot B)$ (80 MB) to $O(N \cdot B)$ (0.8 MB), saving 99% of memory. |
