---
title: "Shortest Path DAG and Dijkstra Multi-State DP"
aliases:
  - "Shortest path DAG"
  - "Dijkstra DP"
  - "Multi-criteria shortest path"
  - "Counting shortest paths"
type: pattern
topic: graphs
patterns:
  - dijkstra
  - shortest_path_dag
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
  - dsa/pattern/shortest_path_dag
note_read_min: 6
estimate_basis: "Dijkstra priority queue relaxation, Shortest Path DAG DAG-invariant under strictly positive weights, and multi-state dynamic programming transitions (path counting, min/max hop tracking)"
---

# Shortest Path DAG and Dijkstra Multi-State DP

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 6 minutes. Use this pattern whenever a problem requires not just the single shortest distance between vertices in a weighted graph, but also secondary properties of all shortest paths—such as the number of distinct optimal paths, minimum/maximum edge hops, edge frequencies, or bottlenecks.

### Why the Shortest Path Subgraph is a DAG
1. **Strict Monotonicity Invariant**:
   In any graph where all edge weights are strictly positive ($w(u, v) > 0$), any valid edge $(u, v)$ on a shortest path from source $s$ satisfies:
   $$\text{dist}[v] = \text{dist}[u] + w(u, v) \implies \text{dist}[v] > \text{dist}[u]$$
2. **Cycle Impossibility**:
   Because every edge on this subgraph strictly increases the distance from source $s$, a directed cycle would require a sequence of strictly increasing values to loop back to itself ($\text{dist}[u] < \dots < \text{dist}[u]$), which is a mathematical impossibility.
3. **Dynamic Programming on the Fly**:
   Because the shortest path subgraph is a DAG, and Dijkstra extracts vertices in non-decreasing order of $\text{dist}[u]$, Dijkstra’s priority queue naturally visits vertices in **topological order** of the Shortest Path DAG!
   This allows us to interleave Dynamic Programming state transitions directly within Dijkstra's edge relaxations.

### The Multi-State Transition Framework
When examining edge $u \to v$ with weight $w$:
- **Case 1: Strictly Shorter Path Discovered ($\text{dist}[v] > \text{dist}[u] + w$)**:
  - $\text{dist}[v] = \text{dist}[u] + w$
  - $\text{ways}[v] = \text{ways}[u]$ *(All prior paths into $v$ are obsolete; overwrite with $u$'s paths)*
  - $\text{min\_hops}[v] = \text{min\_hops}[u] + 1$
  - $\text{max\_hops}[v] = \text{max\_hops}[u] + 1$
  - Push $\{\text{dist}[v], v\}$ into the min-priority queue.

- **Case 2: Alternate Equal-Length Path Discovered ($\text{dist}[v] == \text{dist}[u] + w$)**:
  - $\text{ways}[v] = (\text{ways}[v] + \text{ways}[u]) \pmod{\text{MOD}}$ *(Branch merge: add disjoint path counts)*
  - $\text{min\_hops}[v] = \min(\text{min\_hops}[v], \text{min\_hops}[u] + 1)$
  - $\text{max\_hops}[v] = \max(\text{max\_hops}[v], \text{max\_hops}[u] + 1)$
  - *(Do NOT push into priority queue again; distance did not decrease)*

| Canonical problem | Pattern insight |
| :--- | :--- |
| [Flight Details (CSES Investigation)](../topics/graphs/flight-details/problem.md) | Single-pass Dijkstra maintaining distance, modulo path count, min hops, and max hops simultaneously on positive-weight directed edges. |
