---
title: "Articulation Points — cut vertices and DFS spanning tree invariants"
aliases:
  - "Articulation Points pattern"
  - "Cut vertices pattern"
type: pattern
topic: graphs
patterns:
  - articulation_points
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/articulation_points
note_read_min: 5
estimate_basis: "Explain DFS spanning trees, tree edges vs back edges, tin entry timestamps, low-link ancestor reachability, and root vs non-root split conditions"
---

# Articulation Points — cut vertices and DFS spanning tree invariants

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 5 minutes. Use the Articulation Points (Cut Vertices) pattern when you need to detect single points of failure in an undirected network—vertices whose deletion increases the number of connected components.

### The Core Invariant: The DFS Spanning Tree & Low-Link Values
In an undirected graph, running DFS produces a spanning forest where every edge is either:
1. A **Tree Edge**: Leading to an unvisited vertex in the DFS tree.
2. A **Back Edge**: Connecting a descendant to an already visited ancestor in the same DFS branch. **There are no cross edges** between independent branches.

By maintaining two integer timestamps per vertex:
* `tin[u]`: Entry/discovery time of vertex $u$.
* `low[u]`: Lowest discovery time reachable from $u$'s subtree via at most one back-edge.

### The Cut-Vertex Conditions
1. **Non-Root Vertex $u$**: If $u$ has any DFS child $v$ such that `low[v] >= tin[u]`, then subtree $v$ cannot bypass $u$ to reach any ancestor earlier than $u$. Removing $u$ isolates subtree $v$.
2. **Root Vertex**: The condition `low[v] >= tin[root]` is trivially true for all children. Therefore, the root of the DFS tree is an articulation point if and only if it has **$\ge 2$ independent children** in the DFS tree.

| Actual example | What to revisit |
| :--- | :--- |
| [Articulation Points & Cut Vertices](../topics/graphs/articulation-points/problem.md) | Single-pass Tarjan DFS, `tin` & `low` tracking, root vs non-root conditions, and component split counts (`extras`). |
