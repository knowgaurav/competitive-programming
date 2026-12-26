---
title: "Knapsack 2 — Value-State DP & Inversion"
aliases:
  - "Knapsack 2 — state inversion visual guide"
type: approach
topic: dynamic_programming
patterns:
  - knapsack_value_dp
tags:
  - dsa/type/approach
  - dsa/topic/dynamic_programming
  - dsa/pattern/knapsack_value_dp
parent_problem: "[[Dynamic_Programming/Knapsack_Based/knapsack_2/problem]]"
approach: value_state_dp
note_read_min: 4
estimate_basis: "Three focused diagrams tracing state inversion, recurrence transition on concrete items, and feasibility answer scan"
---

# Knapsack 2 — Value-State DP & Inversion

[Home](../../../Study_Home.md) · [Dynamic Programming](../../../Topics/Dynamic_Programming.md) · [Problem](./problem.md) · [Source: helper / solve](./solution.cpp)

**Main guide · read and trace: 4 minutes**, included in the 6-minute problem review.

## Recognition

- **Concept:** Minimize required weight per exact profit target.
- **Framework:** $W \le 10^9$ causes immediate OOM $\to \sum v_i \le 10^5$ is small $\to$ invert state.
- **Form:** Memoized dual knapsack $dp[lvl][profit]$; answer is $\max \{v \mid dp[0][v] \le W\}$.

## Visual trace

Watch the state space shrink from an impossible $10^{11}$ cells down to $10^7$ cells.

![State Inversion: Capacity vs Profit Domain](./assets/knapsack_diagram1_state_inversion.svg)

1. Standard DP attempts to allocate $100 \times 10^9$ cells (~800 GB RAM) and crashes immediately.
2. Inverting the DP axis to profit yields $100 \times 100,000$ cells, consuming only 80 MB.

When capacity is astronomical but profit is small, compute minimum weight needed per exact profit.

Now watch cell $v=\$50$ update from $\infty$ to $7\text{kg}$ when Item 2 arrives.

![DP Transition: Min Weight per Exact Profit](./assets/knapsack_diagram2_transition_trace.svg)

1. Base case: profit $\$0$ requires $0\text{kg}$; all positive profits start at $\infty$.
2. Processing Item 2 $(4\text{kg}, \$30)$: combines with profit $\$20$ ($3\text{kg}$) to unlock profit $\$50$ at $3 + 4 = 7\text{kg}$.
3. Processing Item 3 $(5\text{kg}, \$40)$: combines with profit $\$20$ ($3\text{kg}$) to unlock profit $\$60$ at $3 + 5 = 8\text{kg} \le 8\text{kg}$.

Every step evaluates $dp[v] = \min(dp[v],\; dp[v - v_i] + w_i)$.

Finally, scan the profit array to extract the maximum feasible profit for budget $W = 8\text{kg}$.

![Result Extraction: Feasibility Scan](./assets/knapsack_diagram3_answer_scan.svg)

1. Profits $\$90$ ($12\text{kg}$) and $\$70$ ($9\text{kg}$) exceed budget $W=8\text{kg}$ and are rejected.
2. Profit $\$60$ requires exactly $8\text{kg} \le 8\text{kg}$, returning $\$60$ as the global optimum.

The optimal answer is the largest profit whose minimal required weight does not exceed capacity $W$.

## Tactics & mistakes

- **64-bit Infinity:** Use $10^{18}$ (`INF`), never 32-bit `INT_MAX`, to prevent overflow on `+ weight[lvl]`.
- **Iteration Direction:** If tabulating in 1D, loop from $V_{\max}$ down to $v_i$ so each item is used at most once.
- **Base Case:** $dp[N][0] = 0$, but $dp[N][v > 0] = \infty$. Returning 0 for positive profit would grant free value.

**Cost:** $\mathcal{O}(N \cdot \sum v_i)$ time ($10^7$ operations $\approx 0.04$s) and $\mathcal{O}(N \cdot \sum v_i)$ auxiliary space for memoization table (or $\mathcal{O}(\sum v_i)$ for 1D tabulation).

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| When do you invert Knapsack state? | When capacity $W \ge 10^9$ is huge but total profit $\sum v_i \le 10^5$ is small. |
| What does $dp[lvl][profit]$ store? | Minimum total weight needed from items $lvl \dots N-1$ to achieve exact profit. |
| Why does base case $dp[N][v > 0]$ return $\infty$? | Positive profit is impossible when zero items remain. |
