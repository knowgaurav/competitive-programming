---
title: "Put Marbles in Bags — Partition Cut Greedy"
aliases:
  - "Put Marbles in Bags visual guide"
  - "Store shelf and wall prices visual trace"
type: approach
topic: greedy
patterns:
  - partition_cut_greedy
tags:
  - dsa/type/approach
  - dsa/topic/greedy
  - dsa/pattern/partition_cut_greedy
parent_problem: "[[Greedy/put_marbels_in_the_bag/problem]]"
approach: partition_cut_greedy
note_read_min: 4
estimate_basis: "3 diagrams tracing parentheses regrouping, store shelf wall prices, and base bill cancellation on weights=[2,4,1,6,3,5]"
---

# Put Marbles in Bags — Partition Cut Greedy

[Home](../../Study_Home.md) · [Greedy](../../Topics/Greedy.md) · [Problem and interview Q&A](./problem.md)

[Source implementation](./solution.cpp) — entry: `Solution::putMarbles`

**Read and trace:** about 4 minutes. This is the main revision path.

### Recognition

- **Concept:** Boundary transformation — internal elements cancel; score reduces to fixed base bill plus chosen wall prices.
- **Framework:** $k$ contiguous bags $\to$ buy $k-1$ walls. Each wall between $i$ and $i+1$ costs $w[i] + w[i+1]$.
- **Form:** Form shelf of $N-1$ wall prices, sort, and subtract $k-1$ cheapest from $k-1$ dearest.

### Visual trace

**Worked example:** $weights = [2, 4, 1, 6, 3, 5]$, $k = 3$ bags ($k-1 = 2$ walls).

#### 1. Every split has the exact same structure

![Every split has the exact same structure](./assets/partition_cuts_boundary_expansion.svg)

1. For bags $[2, 4], [1, 6], [3, 5]$, add each bag's start and end:
   $$\text{Total Score} = (2 + 4) + (1 + 6) + (3 + 5)$$
2. Move parentheses without changing number order:
   $$\text{Total Score} = 2 + (4 + 1) + (6 + 3) + 5 = (2 + 5) + \text{Wall}_1 + \text{Wall}_2$$
3. $w[0]=2$ and $w[5]=5$ are fixed outer marbles. Each wall costs the sum of its two touching marbles: $(4 + 1 = 5)$ and $(6 + 3 = 9)$.

**Invariant:** $\text{Total Bill} = \text{base bill } (w[0] + w[N-1]) + \sum \text{chosen wall prices}$.

#### 2. The store shelf: picking 2 largest and 2 smallest

![The store shelf: buying k-1 walls](./assets/partition_min_max_selection.svg)

1. The 5 slots form a store shelf with sorted price tags: $[5, 6, 7, 8, 9]$. Base bill is $2 + 5 = 7$.
2. To make $k = 3$ bags, buy $k - 1 = 2$ walls from the shelf ($k = 4$ requires 3 walls).
3. **Goal A (Max):** Buy 2 dearest tags ($8, 9$) $\to \text{bill} = 7 + 8 + 9 = 24$.
4. **Goal B (Min):** Buy 2 cheapest tags ($5, 6$) $\to \text{bill} = 7 + 5 + 6 = 18$.

**Invariant:** Independent wall prices make greedy extreme selection optimal.

#### 3. Goal C: base bill cancels out

![Goal C: base bill cancels out](./assets/partition_differential_cancellation.svg)

1. $\text{Goal A} - \text{Goal B} = (7 + 8 + 9) - (7 + 5 + 6) = (8 + 9) - (5 + 6) = 6$.
2. The base bill of 7 cancels out identically; the difference depends strictly on the chosen wall prices.

### Tactics & mistakes

- **The Regrouping Trick:** $(a+b)+(c+d) \to a+(b+c)+d$ isolates boundary wall costs.
- **64-Bit Sums:** Wall prices reach $2 \cdot 10^9$; accumulate in `long long`.
- **Linear Scaling:** Use `nth_element` to select extreme tags in $\mathcal{O}(N)$ time.

**Cost:** $\mathcal{O}(N \log N)$ time, $\mathcal{O}(N)$ auxiliary space.

### 30-second recall

| Prompt | Short answer |
| --- | --- |
| What is a "wall price"? | Sum $w[i] + w[i+1]$ of the two marbles touching the cut. |
| Why does base bill cancel? | $w[0] + w[N-1]$ is identical in all splits and drops out in subtraction. |
| How many walls for $k$ bags? | Exactly $k - 1$ walls from the shelf of $N - 1$ tags. |
