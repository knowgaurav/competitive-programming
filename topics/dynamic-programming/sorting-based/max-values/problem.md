---
title: Max Values (Quota DP with Sorting-Based State Reduction)
aliases:
- Max values dual quota DP
- Sorting-based DP state reduction
type: problem
topic: dynamic_programming
patterns:
- sorting_based_dp
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/sorting_based_dp
note_read_min: 3
first_learn_min: 40
recall_min: 6
solve_min: 25
estimate_basis: 'State reduction via greedy sorting: eliminating an entire DP dimension by pre-sorting by a_i descending'
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: fe8c8511-64a2-5662-ab65-99041918c8e7
---

# Max Values (Quota DP with Sorting-Based State Reduction)

[Study home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [C++ solution](solution.cpp) · [Sorting State Reduction](sorting-state-reduction.md) · [Three Dimensional DP](approaches/three-dimensional-dp.cpp)

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [Sorting-Based DP](../../../../patterns/sorting-based-dp.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 40 min · timed re-solve 25 min.

| Visual guide | DP time / auxiliary space | Read + trace |
| --- | --- | --- |
| [Sorting-Based State Reduction: 3D to 2D DP — main](sorting-state-reduction.md) | $\mathcal{O}(N \log N + N \cdot count_b)$ / $\mathcal{O}(N \cdot count_b)$ | 4 min |

**Problem in plain English:** Given $N$ items with pairs $(a_i, b_i)$, select exactly $count_a$ items into Group A (earning $a_i$) and exactly $count_b$ items into Group B (earning $b_i$). Each item is used at most once. Maximize total profit. ($N \le 1000$, $count_a, count_b \le 100$).

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Naive DP tracks $(lvl, num_a, num_b)$ in $O(N \cdot count_a \cdot count_b)$ time. If we sort items descending by $a_i$, any item not picked for B greedily fills A until full. This makes $num_a = \min(count_a, lvl - num_b)$ deterministic, collapsing 3D DP to 2D $O(N \cdot count_b)$ and saving 99% memory.”

### 1. Concept — what knowledge applies?

**Order-Imposed State Reduction:** Imposing a sorted order on items turns an exponential choice between two resource pools into a single-dimension DP by making one pool's decisions greedy.

### 2. Framework — how do I recognize it?

- Dual resource quotas with independent payouts $\to$ 3-way branch per item (pick A, pick B, skip).
- $N=1000, A=100, B=100 \to 1000 \times 100 \times 100 = 10^7$ states $\to$ high memory and slow runtime.
- Fixing $B$ reveals greedy substructure: remaining items should maximize $a_i \to$ sort by $a_i$ descending.

**Company-story analogies:**
- 🚗 **Uber:** Assigning drivers to airport runs vs surge trips; sorting by airport payout makes surge-assignment DP 2D.
- 🏢 **Meta:** Allocating ad inventory across brand vs direct-response campaigns under delivery guarantees.
- 🔍 **Google:** Co-scheduling compute jobs across high-priority SLA vs spot batch queues.
- 📦 **Amazon:** Slotting fulfillment items between Prime Same-Day air cargo and standard ground vans.

### 3. Form — which reusable solution shape?

Sort items so $a_0 \ge a_1 \ge \dots \ge a_{N-1}$.

**State Invariant:** Let $dp[lvl][num_b]$ be max total value from items $lvl \dots N-1$ having chosen $num_b$ items for B.
- Evaluated quota: $num_a = \min(count_a, lvl - num_b)$.
- Transitions:
  - Option 1 (Take B): if $num_b < count_b \implies b_{lvl} + dp[lvl+1][num_b+1]$.
  - Option 2 (Not B): if $num_a < count_a \implies a_{lvl} + dp[lvl+1][num_b]$; else $0 + dp[lvl+1][num_b]$.
- Base case: At $lvl = N$, return $0$ if $num_a == count_a \land num_b == count_b$; else $-\infty$.

### 4. Tactics — what should I reuse elsewhere?

- **Pre-Sorting for State Elimination:** When two objectives compete, sort by one to make its allocation greedy in prefix order.
- **Dynamic Variable Inlining:** Derive dependent state counters ($num_a = \min(count_a, lvl - num_b)$) in $O(1)$ instead of indexing them.
- **Negative Infinity Guard:** Initialize memo with `-1`, return `-1e18` on failed base cases.

### 5. Mistakes & distinctions — what could go wrong?

- **Ascending sort trap:** Sorting ascending by $a_i$ breaks the greedy invariant $\to$ sub-optimal choices.
- **Greedy for both:** Greedily picking top $A$ and top $B$ fails when high-$a$ items also have massive $b$.
- **Overflowing sentinel:** Using `INT_MIN` causes signed overflow on `+ vals[lvl].F`; use 64-bit `-1e18`.

**Complexity:** $\mathcal{O}(N \log N + N \cdot count_b)$ time ($10^5$ operations, $\approx 0.02$s) and $\mathcal{O}(N \cdot count_b)$ auxiliary space ($1000 \times 100$ ints $\approx 0.8$ MB).

**Round 2 / alternative trade-offs:**
- If $count_a + count_b = N \to$ exactly partitioned into A and B; solve by sorting by difference $(a_i - b_i)$ in $O(N \log N)$ purely greedy.
- If $N, count_a, count_b \le 10^5 \to$ Min-Cost Max-Flow or primal-dual convex slope trick.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — state reduction proof, tie-breakers, and 1D space</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why does sorting by $a_i$ allow dropping $num_a$?** Once the subset for B is chosen, maximizing A requires picking the highest available $a_i$. Sorted descending order ensures the prefix non-$B$ items are always the largest available.
2. **Does tie-breaking order in sorting matter?** No. Elements with identical $a_i$ are interchangeable for quota A, and the DP transition explores all combinations for B.
3. **Can we optimize space to 1D?** Yes. Since $lvl$ only transitions to $lvl+1$, space can be reduced to $O(count_b)$ by tabulating backwards from $count_b$ down to 0.
</details>
