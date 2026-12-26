---
title: Put Marbles in Bags
aliases:
- Put Marbles in Bags
- LeetCode 2551
- Marble Bag Partition
- Partition Cut Greedy
type: problem
topic: greedy
patterns:
- partition_cut_greedy
tags:
- dsa/type/problem
- dsa/topic/greedy
- dsa/pattern/partition_cut_greedy
note_read_min: 3
first_learn_min: 25
recall_min: 6
solve_min: 15
estimate_basis: Greedy partition boundary selection via sorted adjacent pair sums
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: b9636920-7dc8-5e2c-9c1b-8bea0e58e5ce
---

# Put Marbles in Bags

[Home](../../../Study_Home.md) · [Greedy](../README.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 25 min · timed re-solve 15 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Partition Cut Greedy — main](partition-cut-greedy.md) | $\mathcal{O}(N \log N)$ / $\mathcal{O}(N)$ | 4 min |

**Problem in plain English:** Partition $N$ marbles into $k$ contiguous non-empty bags. Bag $[i, j]$ costs $weights[i] + weights[j]$. Score is the sum of all bag costs. Return $\max(\text{score}) - \min(\text{score})$.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Partitioning into $k$ bags requires choosing $k-1$ cuts. Endpoints `weights[0]` and `weights[N-1]` appear in every valid partition. A cut between $i$ and $i+1$ adds $weights[i] + weights[i+1]$ to the total cost because $i$ ends one bag and $i+1$ starts the next. Because cut choices are mutually independent, baseline endpoints cancel out, and the score difference is simply the sum of the $k-1$ largest adjacent pair sums minus the $k-1$ smallest adjacent pair sums, running in $\mathcal{O}(N \log N)$ time.”

### 1. Concept — what knowledge applies?

**Parentheses Regrouping & Boundary Decoupling:** For any split, summing bag endpoints $(w[0] + w[c_1]) + (w[c_1+1] + w[c_2]) + \dots$ regroups into $w[0] + (w[c_1] + w[c_1+1]) + \dots + w[N-1]$. The base bill $(w[0] + w[N-1])$ is fixed; each wall simply adds the price tag of its two touching marbles.

### 2. Framework — how do I recognize it?

- Contiguous $k$-partition $\to$ choose exactly $k-1$ split points between adjacent items.
- Segment cost depends only on endpoints $\to$ cut $(i, i+1)$ contributes $weights[i] + weights[i+1]$.
- Difference between extremes $\to$ base endpoints cancel; select top-$(k-1)$ vs bottom-$(k-1)$ pair sums.

**Analogies:** 🏷️ **Store Shelf:** The $N-1$ split slots are a shelf of price tags. Making $k$ bags means buying $k-1$ walls. 🚗 **Uber / Amazon:** Route split across $k$ drivers; transfer fees occur strictly at handover points $(i, i+1)$.

### 3. Form — which reusable solution shape?

Greedy pair-sum sorting over boundary transitions.

**Key Invariant:** Every valid $k$-partition maps 1-to-1 to picking any $k-1$ distinct cut indices from $\{0 \dots N-2\}$.

**Steps:**
1. Compute $N-1$ adjacent sums: `sums[i] = weights[i] + weights[i+1]`.
2. Sort `sums` ascending.
3. Sum $(k-1)$ largest pairs minus $(k-1)$ smallest pairs.

### 4. Tactics — what should I reuse elsewhere?

- **Sum Expansion Cancellation:** Expand cost expressions before writing DP; invariant baseline terms cancel in differential objectives.
- **Adjacent Pair Decoupling:** When partition transitions depend only on boundaries $(i, i+1)$, treat cuts as independent items.
- **$\mathcal{O}(N)$ Quickselect:** Use C++ `nth_element` to select the $k-1$ extreme elements in linear time when $N \gg k$.

### 5. Mistakes & distinctions — what could go wrong?

- **Integer Overflow:** $weights[i] \le 10^9$; sum of $k-1$ pairs can reach $2 \cdot 10^{14}$. Must accumulate in `long long`.
- **Defaulting to Partition DP:** DP costs $\mathcal{O}(k \cdot N^2)$ and TLEs; cut independence makes greedy optimal.
- **$k = 1$ Edge Case:** 0 cuts needed; running $k-1$ loops cleanly returns 0.
- **Single-Element Bags:** Consecutive cuts at $(i-1, i)$ and $(i, i+1)$ form a valid bag $[i, i]$ costing $2 \cdot weights[i]$. Cuts have no mutual exclusion.

**Complexity:** $\mathcal{O}(N \log N)$ time (or $\mathcal{O}(N)$ with quickselect), $\mathcal{O}(N)$ auxiliary space.

**Round 2 / curveballs:**
- **Min/Max Heaps:** If $k \ll N$, two size-$(k-1)$ heaps achieve $\mathcal{O}(N \log k)$ time and $\mathcal{O}(k)$ space.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — independence of cuts, endpoint cancellation, and linear time</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why are cuts independent?**
   Consecutive cuts at $(i-1, i)$ and $(i, i+1)$ create a valid size-1 bag costing $2 \cdot weights[i]$, matching cut sums. Cuts never conflict.

2. **Why do outer endpoints cancel?**
   Bag 1 starts at 0 and bag $k$ ends at $N-1$ in every partition. $weights[0] + weights[N-1]$ is identical in all configurations, canceling in subtraction.

3. **How do you achieve $\mathcal{O}(N)$ time?**
   Use `nth_element` twice on pair sums to isolate the $k-1$ extreme elements without full sorting.
</details>
