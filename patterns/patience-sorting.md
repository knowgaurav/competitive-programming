---
title: "Patience sorting & monotonic tails"
aliases:
  - "LIS O(N log N) Pattern"
  - "Monotonic Tails Vector"
type: pattern
topic: dynamic_programming
patterns:
  - patience_sorting
tags:
  - dsa/type/pattern
  - dsa/topic/dynamic_programming
  - dsa/pattern/patience_sorting
note_read_min: 2
estimate_basis: "Recognize monotonic tail arrays, greedy replacement via lower_bound, and predecessor backtracking"
---

# Patience sorting & monotonic tails

[Home](../Study_Home.md) · [Dynamic Programming](../topics/dynamic-programming/README.md)

**Read:** 2 minutes. Use patience sorting when finding the Longest Increasing Subsequence or decomposing sequences into minimum monotonic chains in $O(N \log N)$ time.

Maintain an auxiliary array `lis[]` where `lis[k]` holds the minimal ending element of all valid increasing subsequences of length `k + 1`. Because a smaller tail can always be extended by any element that can extend a larger tail, `lis[]` is strictly monotonically increasing. For each element $x$:
1. If $x > \text{all tails}$, append it to extend the maximum LIS length found so far (`lis.push_back(x)`).
2. Otherwise, locate the first tail $\ge x$ using binary search (`lower_bound`) and greedily replace it with $x$.

To reconstruct the actual subsequence rather than just its length, maintain index-based predecessor pointers (`parent[i]`) linking each element to the tail index of length `pos` at the exact moment of its insertion.

| Problem | Decision to remember |
| --- | --- |
| [Longest Increasing Subsequence in O(N log N)](../topics/dynamic-programming/lis/lis-in-n-log-n/problem.md) | Replace tail via `lower_bound`, track `parent[i] = back[pos]`, backtrack from `back[L]`. |

Cost: $O(N \log N)$ time and $O(N)$ auxiliary space.
