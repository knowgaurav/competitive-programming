---
title: "Knapsack by Value & State Inversion"
aliases:
  - "Dual Knapsack DP"
  - "Knapsack State Inversion"
  - "Value-State DP"
type: pattern
topic: dynamic_programming
patterns:
  - knapsack_value_dp
tags:
  - dsa/type/pattern
  - dsa/topic/dynamic_programming
  - dsa/pattern/knapsack_value_dp
note_read_min: 2
estimate_basis: "Recognize astronomically large capacity with small value bounds, swap objective and constraint to minimize weight by value"
---

# Knapsack by Value & State Inversion

[Home](../Study_Home.md) · [Dynamic Programming](../topics/dynamic-programming/README.md)

**Read:** 2 minutes. Use State Inversion when standard knapsack capacity $W$ is prohibitively large ($W \le 10^9$) but the target value domain $\sum v_i$ is small ($\le 10^5$).

Instead of finding the maximum value for each weight limit ($O(N \cdot W)$), invert the DP state: compute the **minimum weight** required to achieve each exact total value $v$:
1. Define $dp[i][v]$ as the minimum weight needed to achieve profit $v$ using items $i \dots N-1$.
2. Base cases: $dp[N][0] = 0$, and $dp[N][v] = \infty$ for all $v > 0$.
3. Transitions: for each item $(w_i, v_i)$, take or skip:
   $$dp[i][v] = \min(dp[i+1][v],\; dp[i+1][v - v_i] + w_i)$$
4. Scan the final layer and return the largest profit $v$ such that $dp[0][v] \le W$.

Use 64-bit integer arithmetic with an infinity sentinel of $10^{18}$ to prevent signed integer overflow when adding large item weights.

| Problem | Decision to remember |
| --- | --- |
| [Knapsack 2 (Large Capacity / Value-State DP)](../topics/dynamic-programming/knapsack/knapsack-2/problem.md) | Invert state from weight to value when $W \le 10^9$ and $\sum v_i \le 10^5$; use 64-bit `1e18` sentinel. |

Cost: $O(N \cdot \sum v_i)$ time and $O(\sum v_i)$ auxiliary space.
