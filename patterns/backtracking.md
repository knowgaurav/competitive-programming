---
title: "Backtracking — systematic state-space search with pruning"
aliases:
  - "Backtracking pattern"
  - "State space search and pruning"
type: pattern
topic: recursion
patterns:
  - backtracking
tags:
  - dsa/type/pattern
  - dsa/topic/recursion
  - dsa/pattern/backtracking
note_read_min: 5
estimate_basis: "Explain state exploration, decision tree branches, invariant restoration on return, and proactive branch-and-bound pruning"
---

# Backtracking — systematic state-space search with pruning

[Study home](../Study_Home.md) · [Recursion roadmap](../topics/recursion/README.md)

**Read:** about 5 minutes. Use backtracking when you must explore a combinatorial space of decisions (permutations, subsets, or paths) where decisions are made step-by-step and invalid partial states can be abandoned early.

The core invariant of backtracking is **exact state restoration**:
1. Validate whether the current partial state satisfies constraints.
2. If a base goal is reached, record or count the valid configuration.
3. If the partial state is provably doomed, prune immediately (**branch-and-bound**).
4. Apply the prospective choice to the shared state.
5. Recurse down the search tree.
6. **Undo the choice** (unmark visited, pop candidate, or revert character) before backtracking to the parent frame.

### Why aggressive pruning is mandatory

In problems like Hamiltonian grid path counting on an $N \times N$ board, the naive branching factor is $4^{N^2-1}$ (for a $7 \times 7$ board, $4^{48} \approx 8.8 \times 10^{28}$ configurations). Pruning turns an intractable search into milliseconds by detecting topological bottlenecks early:

| Actual example | What to revisit |
| :--- | :--- |
| [Count Valid Grid Paths](../topics/recursion/count-valid-grid-paths/problem.md) | Wall-collision T-splits partitioning the unvisited board into two unreachable components, plus early terminal-cell arrival. |
