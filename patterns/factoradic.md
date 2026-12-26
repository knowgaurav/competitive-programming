---
title: "Factoradic — factorial number system and permutation ranking"
aliases:
  - "Factoradic pattern"
  - "Factorial number system"
  - "Permutation ranking and unranking"
type: pattern
topic: recursion
patterns:
  - factoradic
tags:
  - dsa/type/pattern
  - dsa/topic/recursion
  - dsa/pattern/factoradic
note_read_min: 5
estimate_basis: "Bijective mapping between integers and permutations, block size division, prefix freeze for bounded rank, and Lehmer code conversion"
---

# Factoradic — factorial number system and permutation ranking

[Study home](../Study_Home.md) · [Recursion roadmap](../topics/recursion/README.md)

**Read:** about 5 minutes. Use the factoradic pattern when you need a direct, bijective mapping between an integer rank $K$ and its lexicographically ordered permutation (or vice versa), without generating intermediate permutations.

### The Core Invariant: Radix by Factorial Block Division

In a mixed-radix factorial base, any non-negative integer $R < N!$ has a unique representation:
$$R = d_{N-1}(N-1)! + d_{N-2}(N-2)! + \dots + d_1(1)! + d_0(0)!$$
where each coefficient $d_i$ satisfies $0 \le d_i \le i$.

Each digit $d_i$ directly identifies the index of the element to select from the currently available sorted pool of numbers:
1. Divide 0-based rank $R$ by $(M - 1)!$ where $M$ is the count of remaining elements:
   $$\text{index} = \lfloor R / (M - 1)! \rfloor$$
2. Append `available[index]` to the result and remove it from the candidate pool.
3. Update the rank with the remainder:
   $$R \leftarrow R \pmod{(M - 1)!}$$
4. Repeat for the remaining $M - 1$ elements.

### The Prefix Invariance Optimization for Large $N$

When $N$ is huge (e.g., $N = 10^5$) but $K$ is bounded (e.g., $K \le 10^9$):
- Since $13! = 6,227,020,800 > 10^9 \ge K$, only the last $S \le 13$ elements ever change order.
- The leading $N - S$ elements remain strictly in sorted natural order $1, 2, \dots, N - S$.
- Freezing the prefix allows solving the problem in $\mathcal{O}(N)$ linear time instead of $\mathcal{O}(N!)$ or $\mathcal{O}(N^2)$.

| Actual example | What to revisit |
| :--- | :--- |
| [K-th Permutation Sequence (Hard / Large N)](../topics/recursion/kth-permutation-hard/problem.md) | Isolating the $13$-element active suffix when $K \le 10^9$, freezing the static prefix $1 \dots N-S$, and decoding via recursive block division. |
