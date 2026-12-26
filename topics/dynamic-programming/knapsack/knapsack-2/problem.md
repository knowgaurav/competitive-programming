---
title: Knapsack 2 (Large Capacity / Value-State DP)
aliases:
- Knapsack 2
- 0/1 Knapsack with large capacity
- Value-state knapsack
type: problem
topic: dynamic_programming
patterns:
- knapsack_value_dp
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/knapsack_value_dp
note_read_min: 3
first_learn_min: 40
recall_min: 6
solve_min: 25
estimate_basis: 'State inversion: swapping huge weight capacity with small value domain to beat O(N*W) limits'
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 4f2ee5a3-45b2-55b6-aac5-16ad49c127b9
---

# Knapsack 2 (Large Capacity / Value-State DP)

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [Knapsack by Value](../../../../patterns/knapsack-value-dp.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 40 min · timed re-solve 25 min.

| Visual guide | DP time / auxiliary space | Read + trace |
| --- | --- | --- |
| [Value-state DP: state inversion & feasibility scan — main](value-state-dp.md) | $\mathcal{O}(N \cdot \sum V)$ / $\mathcal{O}(N \cdot \sum V)$ | 4 min |

**Problem in plain English:** Given $N$ items with weight $w_i$ and value $v_i$, find the maximum total value with total weight at most $W$. Here $W \le 10^9$, while $N \le 100$ and $v_i \le 1000$ (total value $\le 10^5$).

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “When capacity $W$ is up to $10^9$, standard $O(N \cdot W)$ DP crashes. Because total value is bounded by $10^5$, invert the state: compute the minimum weight needed for each exact value, then pick the largest value requiring weight $\le W$.”

### 1. Concept — what knowledge applies?

**State Inversion (Dual Knapsack DP):** When a constraint dimension is astronomically large ($W \le 10^9$) but the target objective space is small ($\sum v_i \le 10^5$), swap the role of state and value: minimize weight as a function of value.

### 2. Framework — how do I recognize it?

- $0/1$ choice per item with weight and profit $\to$ classic 0/1 Knapsack structure.
- $W \le 10^9 \to O(N \cdot W)$ triggers immediate memory limit (MLE) and time limit (TLE).
- $N \le 100, v_i \le 1000 \to V_{\max} = 10^5$ is small $\to$ invert state to $O(N \cdot V_{\max}) \approx 10^7$ ops.

**Company-story analogies:**
- 🚗 **Uber:** Route dispatch maximizing incentive bonuses within massive fuel/time caps.
- 🏢 **Meta:** Telemetry pipeline maximizing analytics metrics under multi-gigabyte upload quotas.
- 🔍 **Google:** Cloud container packing maximizing QoS priority scores within massive RAM allocations.
- 📦 **Amazon:** Air freight container loading maximizing manifest package value under cargo tonnage limits.

### 3. Form — which reusable solution shape?

**State Invariant:** Let $dp[i][v]$ be the minimum weight required to achieve exactly value $v$ using items $i \dots N-1$.
- **Base cases:** $dp[N][0] = 0$; for all $v > 0$, $dp[N][v] = \infty$.
- **Transitions:**
  $$\text{take} = (v_i \le v) \;?\; dp[i+1][v - v_i] + w_i : \infty$$
  $$dp[i][v] = \min(dp[i+1][v],\; \text{take})$$
- **Result:** $\max \{ v \in [0, V_{\max}] \mid dp[0][v] \le W \}$.

Tiny trace: Item $(w=6, v=30)$, budget $W=10$. To achieve $v=30$, weight is $6 \le 10 \implies$ valid!

### 4. Tactics — what should I reuse elsewhere?

- **Infinity Sentinel:** Use $10^{18}$ (`INF`) with 64-bit integers (`int64_t`), never `INT_MAX`, preventing overflow when adding $w_i \le 10^9$.
- **Objective-Constraint Swap:** Whenever constraints are huge but values or counts are tiny, check if swapping them produces a feasible DP dimension.
- **Space Optimization:** Bottom-up 1D tabulation runs backwards from $V_{\max}$ down to $v_i$, reducing auxiliary space from $O(N \cdot V_{\max})$ to $O(V_{\max})$.

### 5. Mistakes & distinctions — what could go wrong?

- **Standard DP reflex:** Writing $dp[w]$ storing max value $\to$ allocates $10^9$ ints $\to$ crashes before running.
- **32-bit integer overflow:** Adding $w_i \approx 10^9$ to an unreachable state ($\approx 2 \cdot 10^9$) wraps into negative numbers if using 32-bit ints.
- **Base case bug:** Setting $dp[N][v] = 0$ for $v > 0$ claims positive profit is achievable with zero items $\to$ invalid free profit.

**Complexity:** $\mathcal{O}(N \cdot V_{\max})$ time ($100 \times 10^5 = 10^7$ operations, $\approx 0.04$s in C++). $\mathcal{O}(N \cdot V_{\max})$ auxiliary space for top-down memoization, or $\mathcal{O}(V_{\max})$ for 1D bottom-up.

**Round 2 / alternative trade-offs:**
- If both $W \le 10^9$ and $\sum v_i \le 10^9$, but $N \le 40 \to$ DP fails entirely; use **Meet-in-the-Middle** ($O(2^{N/2} \log 2^{N/2})$).
- If items can be subdivided $\to$ Fractional Knapsack solved greedily by $v_i / w_i$ in $O(N \log N)$.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — state inversion trigger, infinity overflow, and 1D direction</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why invert the DP state?** $W=10^9$ makes capacity-based DP impossible, but maximum total profit $\sum v_i \le 10^5$ is small enough to serve as the table dimension.
2. **Why use `1e18` instead of `INT_MAX`?** Adding $w_i \le 10^9$ to `INT_MAX` overflows a 32-bit signed integer. 64-bit `INF = 1e18` avoids overflow.
3. **If tabulating in 1D, which direction must the inner loop run?** From $V_{\max}$ down to $v_i$. Iterating forward would reuse the same item multiple times, solving unbounded knapsack instead.
</details>
