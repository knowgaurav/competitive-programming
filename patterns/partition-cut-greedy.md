---
title: "Partition Cut Greedy"
aliases:
  - "Partition Boundary Reduction"
  - "Contiguous Segment Cut Greedy"
type: pattern
topic: greedy
patterns:
  - partition_cut_greedy
tags:
  - dsa/type/pattern
  - dsa/topic/greedy
  - dsa/pattern/partition_cut_greedy
note_read_min: 2
estimate_basis: "Reduce contiguous subarray partition costs to independent adjacent boundary pair selections"
---

# Partition Cut Greedy

[Home](../Study_Home.md) · [Greedy](../topics/greedy/README.md)

**Read:** 2 minutes. When contiguous array partitions have costs defined purely by subarray endpoints:
1. **Endpoint Invariant:** Outer endpoints ($A[0]$ and $A[N-1]$) appear in every valid partition configuration and cancel out when computing score differences.
2. **Boundary Decoupling:** Every partition of $N$ elements into $k$ contiguous bags requires making $k-1$ cuts between index $i$ and $i+1$, each contributing exactly $A[i] + A[i+1]$.
3. **Independent Extremes:** Sort or quickselect the $N-1$ adjacent boundary sums to greedily extract the $k-1$ largest and $k-1$ smallest split points.

| Problem | Decision to remember |
| --- | --- |
| [Put Marbles in Bags](../topics/greedy/put-marbels-in-the-bag/problem.md) | Form $N-1$ adjacent pair sums, sort them, and take the difference of the $k-1$ largest and smallest. |

Cost: $\mathcal{O}(N \log N)$ sorting (or $\mathcal{O}(N)$ with `nth_element`), $\mathcal{O}(N)$ auxiliary space.
