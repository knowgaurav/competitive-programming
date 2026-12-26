---
title: Sum of Matrix After Queries
aliases:
- Sum of Matrix After Queries
- LeetCode 2718
- Matrix Sum After Queries
- Reverse Query Simulation
type: problem
topic: prefix_sum
patterns:
- reverse_offline_queries
tags:
- dsa/type/problem
- dsa/topic/prefix_sum
- dsa/pattern/reverse_offline_queries
note_read_min: 3
first_learn_min: 20
recall_min: 6
solve_min: 15
estimate_basis: Reverse offline processing with seen dimension tracking
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 36684ce4-f4b1-5738-a29a-e11232b33417
---

# Sum of Matrix After Queries

[Home](../../../Study_Home.md) · [Prefix Sum](../README.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 20 min · timed re-solve 15 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Reverse Offline Processing — main](reverse-offline-queries.md) | $\mathcal{O}(q)$ / $\mathcal{O}(n)$ | 4 min |

**Problem in plain English:** Given an $n \times n$ zero matrix and $q$ queries $[type, index, val]$ where $type = 0$ sets row $index$ to $val$ and $type = 1$ sets column $index$ to $val$, return the final sum of all elements.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Forward simulation takes $\mathcal{O}(q \cdot n)$ time and TLEs from overwrite churn. Reversing the query sequence reveals each line's final state on first encounter: an unseen row contributes $val$ to $n - \text{seen\_cols}$ cells, while earlier writes to it are dead writes skipped in $\mathcal{O}(1)$. This yields an optimal $\mathcal{O}(q)$ time and $\mathcal{O}(n)$ space solution.”

### 1. Concept — what knowledge applies?

**Time-Reversed Processing & Dead-Write Elimination:** In overwrite problems, the chronological tail dictates final state. Processing backwards from $q - 1$ down to $0$ resolves values on first visit.

### 2. Framework — how do I recognize it?

- Full-line overwrites $\to$ subsequent queries destroy earlier values.
- Offline query stream $\to$ reverse scan locks first-seen states permanently.
- Orthogonal cuts $\to$ an active row claims $n - \text{seen\_cols}$ cells.

**Analogies:** 🚗 **Uber / Amazon:** Repainting a warehouse aisle erases older coats; only later perpendicular cross-corridors slice through it.

### 3. Form — which reusable solution shape?

Reverse query sweep with dual boolean trackers.

**Key Invariant:** A query affects the answer iff its line is unseen in reverse. An unseen row claims $n - \text{seen\_cols}$ cells; an unseen column claims $n - \text{seen\_rows}$ cells.

**Steps:**
1. Maintain `seen_rows`, `seen_cols`, and counts `prev_rows_count`, `prev_cols_count`.
2. Loop $i$ from $q - 1$ down to $0$:
   - If row ($t = 0$) and `!seen_rows[idx]`: add $(n - \text{prev\_cols\_count}) \times val$, set `seen_rows[idx] = true`, increment `prev_rows_count`.
   - If col ($t = 1$) and `!seen_cols[idx]`: add $(n - \text{prev\_rows\_count}) \times val$, set `seen_cols[idx] = true`, increment `prev_cols_count`.
3. Return `res`.

### 4. Tactics — what should I reuse elsewhere?

- **Reverse Timeline:** Traverse backwards to turn destructive overwrites into permanent first-visit locks.
- **Perpendicular Subtraction:** Multiply by $(n - \text{seen}_\perp)$ to handle intersections without allocating a 2D matrix.
- **64-bit Accumulation:** Accumulate into `long long` to prevent overflow up to $10^{13}$.

### 5. Mistakes & distinctions — what could go wrong?

- **32-Bit Overflow:** Total sum reaches $10^{13}$; accumulate into `long long`.
- **Forward Simulation:** $\mathcal{O}(q \cdot n) \approx 5 \cdot 10^8$ operations causes TLE.
- **Missing `continue`:** Failing to skip seen lines re-adds overwritten dead values.
- **Double Counting:** Adding $n \times val$ directly ignores perpendicular line overwrites.

**Complexity:** $\mathcal{O}(q)$ time (each query in $\mathcal{O}(1)$), $\mathcal{O}(n)$ auxiliary space for boolean tracking vectors.

**Round 2 / curveballs:**
- **Early Exit:** Break when `prev_rows_count == n` and `prev_cols_count == n`.
- **Subsegment Updates:** Range updates $[L, R]$ require 2D Segment Trees ($\mathcal{O}(q \log^2 n)$).

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — reversal intuition, intersection math, and limits</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why reverse traversal?**
   Forward simulation wastes $\mathcal{O}(n)$ per query on overwrites. In reverse, a line's first appearance is final; earlier writes are skipped in $\mathcal{O}(1)$.

2. **How are orthogonal intersections resolved?**
   Perpendicular lines seen earlier in reverse occurred later in real time. Exactly $n - \text{seen}_\perp$ cells survive with the line's value.

3. **Where can overflow occur?**
   A single query adds up to $10^9$, but cumulative sum can reach $10^{13}$, requiring `long long`.
</details>
