---
title: "Put Marbles in Bags — Partition Cut Greedy"
aliases:
  - "Put Marbles in Bags visual guide"
  - "Boundary cuts visual trace"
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
estimate_basis: "3 diagrams tracing boundary expansion, greedy extreme selection, and endpoint cancellation on weights=[1,3,5,2,4]"
---

# Put Marbles in Bags — Partition Cut Greedy

[Home](../../Study_Home.md) · [Greedy](../../Topics/Greedy.md) · [Problem and interview Q&A](./problem.md)

[Source implementation](./solution.cpp) — entry: `Solution::putMarbles`

**Read and trace:** about 4 minutes. This is the main revision path.

### Recognition

- **Concept:** Boundary transformation — internal subarray elements cancel out.
- **Framework:** $k$ contiguous bags $\to$ $k-1$ cuts. Cut $(i, i+1)$ adds $w[i] + w[i+1]$.
- **Form:** Sort adjacent pair sums; take difference of top and bottom $k-1$ cuts.

### Visual trace

**Worked example:** $weights = [1, 3, 5, 2, 4]$, $k = 3$ bags ($k-1 = 2$ cuts). Watch contiguous partitioning decouple into independent pair sums.

#### 1. Boundary cuts and endpoint expansion

![Boundary cuts and pair-sum expansion](./assets/partition_cuts_boundary_expansion.svg)

1. $w[0]=1$ and $w[4]=4$ are fixed endpoints across all partitions.
2. Cut $(i, i+1)$ ends one bag and starts the next, adding $w[i] + w[i+1]$.
3. Candidate cut costs: $4, 8, 7, 6$.

**Invariant:** Partitioning into $k$ bags reduces to choosing $k-1$ adjacent pair sums.

#### 2. Min vs Max greedy cut selection

![Greedy extreme cut selection](./assets/partition_min_max_selection.svg)

1. Sorted cuts: $[4, 6, 7, 8]$ ($k-1 = 2$ cuts needed).
2. **Min score:** Pick 2 smallest ($4, 6$) $\to$ bags $[1], [3,5,2], [4]$, cost 15.
3. **Max score:** Pick 2 largest ($7, 8$) $\to$ bags $[1,3], [5], [2,4]$, cost 20.

**Invariant:** Independent cut choices make greedy extreme selection optimal.

#### 3. Invariant cancellation and net difference

![Endpoint cancellation and net difference](./assets/partition_differential_cancellation.svg)

1. Base endpoints $w[0] + w[4] = 5$ appear in both sums.
2. In $\max - \min$, base endpoints cancel: $5 - 5 = 0$.
3. Net difference: $(7 + 8) - (4 + 6) = 15 - 10 = 5$.

### Tactics & mistakes

- **Cancel Baseline Terms:** Fixed endpoints appear in all configurations and drop out in differences.
- **64-Bit Sums:** Boundary sums exceed 32-bit limits; accumulate in `long long`.
- **Linear Scaling:** Use `nth_element` to select extreme cuts in $\mathcal{O}(N)$ time.

**Cost:** $\mathcal{O}(N \log N)$ time, $\mathcal{O}(N)$ auxiliary space.

### 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why adjacent pairs? | Cut $(i, i+1)$ terminates bag $i$ and starts bag $i+1$. |
| Why do endpoints vanish? | $w[0] + w[N-1]$ is identical in all partitions and cancels. |
| Why is greedy valid? | Cuts are independent; adjacent cuts form valid size-1 bags. |
