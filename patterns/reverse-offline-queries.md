---
title: "Reverse Offline Queries"
aliases:
  - "Offline Query Reversal"
  - "Time-Reversed Processing"
  - "Overwrite Elimination"
type: pattern
topic: prefix_sum
patterns:
  - reverse_offline_queries
tags:
  - dsa/type/pattern
  - dsa/topic/prefix_sum
  - dsa/pattern/reverse_offline_queries
note_read_min: 2
estimate_basis: "Process destructive overwrites in reverse order so latest states lock in permanently"
---

# Reverse Offline Queries

[Home](../Study_Home.md) · [Prefix Sum](../topics/prefix-sum/README.md)

**Read:** 2 minutes. When batch or offline operations destructively overwrite prior state:
1. **Latest State Invariant:** The final state of any element or dimension is determined strictly by the chronologically last query that modifies it.
2. **Reverse Timeline Scan:** Process queries backwards from $q - 1$ down to $0$. The first time a dimension or element is touched, its value is finalized and locked into the result.
3. **Dead Write Skipping:** Subsequent (earlier) queries targeting already-finalized components have zero effect on the final outcome and are skipped in $\mathcal{O}(1)$ time.

| Problem | Decision to remember |
| --- | --- |
| [Sum of Matrix After Queries](../topics/prefix-sum/sum-of-matrix-after-queries/problem.md) | Scan backwards; a new row contributes $(n - \text{seen\_cols}) \times val$ and skips subsequent earlier queries on that row. |

Cost: $\mathcal{O}(q)$ time, $\mathcal{O}(n)$ auxiliary space.
