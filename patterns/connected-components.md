---
title: "Connected Components and Spanning Forest Optimization"
aliases:
  - "Connected components"
  - "Spanning forest optimization"
  - "Component counting"
type: pattern
topic: graphs
patterns:
  - connected_components
  - spanning_tree
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/connected_components
  - dsa/pattern/spanning_tree
note_read_min: 5
estimate_basis: "Undirected graph component partition, DFS/BFS traversal, Disjoint Set Union (DSU), spanning tree edge reduction (S - 1 edges), and threshold-based greedy decisions"
---

# Connected Components and Spanning Forest Optimization

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 5 minutes. Use this pattern to decompose an undirected graph into maximal connected subgraphs, compute per-component metrics (size, cycle presence, boundary edges), and optimize global infrastructure costs by combining local spanning trees with component-level facility placement.

### When to Apply
- An undirected graph has multiple disconnected clusters where vertices within a cluster can share resources, but vertices across distinct clusters cannot communicate without external infrastructure.
- Problems involving network construction trade-offs: building local hubs/facilities versus building/repairing edges to share existing hubs.
- Verifying whether a graph can be made fully connected or partitioned with minimal modifications.

### The Core Invariants
1. **Partition Invariant**:
   Any undirected graph $G = (V, E)$ can be uniquely partitioned into $K \ge 1$ disjoint connected components $C_1, C_2, \dots, C_K$ such that $\sum_{i=1}^K |C_i| = |V|$ and there are zero edges between distinct components $C_i$ and $C_j$ ($i \ne j$).
2. **Spanning Tree Edge Minimization**:
   To make all vertices in a connected component of size $S = |C_i|$ mutually reachable, exactly $S - 1$ edges are necessary and sufficient (forming a spanning tree). Any additional edges in the component create redundant cycles.
3. **Threshold-Based Greedy Optimization**:
   When comparing edge cost $r$ versus facility cost $c$:
   - If $r > c$: Repairing/building edges is strictly more expensive than building facilities. The optimal decision is 0 edges and $S$ facilities per component (total cost $= S \cdot c$).
   - If $r \le c$: Edges are cheaper than facilities. The optimal decision is to build exactly 1 facility per component and $S - 1$ edges to connect the entire component (total cost $= c + (S - 1) \cdot r$).

### Algorithmic Approaches
- **DFS / BFS Traversal ($\mathcal{O}(V + E)$)**: Iterate $i \in [1 \dots V]$. If $i$ is unvisited, launch a traversal that marks all reachable vertices and returns the component size $S$.
- **Disjoint Set Union / DSU ($\mathcal{O}(V + E \cdot \alpha(V))$)**: Initialize $V$ disjoint sets. For each edge $(u, v)$, `union(u, v)`. Count components and component sizes via root leader sizes.

| Canonical problem | Pattern insight |
| :--- | :--- |
| [Gotham Rises (Roads and Libraries)](../topics/graphs/gotham-rises/problem.md) | Undirected DFS component decomposition, spanning tree cost reduction ($S - 1$ edges), and greedy threshold optimization ($r > c$ vs $r \le c$). |
