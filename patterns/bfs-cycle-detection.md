---
title: "BFS Cycle Detection and Graph Girth"
aliases:
  - "BFS cycle detection"
  - "Graph girth pattern"
  - "Shortest cycle pattern"
type: pattern
topic: graphs
patterns:
  - bfs_cycle_detection
  - shortest_cycle
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/bfs_cycle_detection
  - dsa/pattern/shortest_cycle
note_read_min: 5
estimate_basis: "BFS tree level expansion, cross-edge collision, parent edge guard, and girth minimization"
---

# BFS Cycle Detection and Graph Girth

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 5 minutes. Use this pattern to find the **shortest** cycle (the **girth**) in an unweighted, undirected graph. The saved candidate formula is a global girth method after minimizing across all roots; a single run is not necessarily the shortest simple cycle through its root.

### Why BFS Instead of DFS?
* **DFS** traverses deeply before backtracking. A DFS back-edge proves that a cycle exists, but the detected cycle can be arbitrarily long (e.g., length $V$) even if a short 3-cycle exists right next to the starting vertex.
* **BFS** expands by shortest edge-count distance. A visited non-parent edge gives a candidate, but its two root paths may share a stem. For the triangle 3—4—5—3 reached through 1—2—3, root 1 gives candidate 7 while root 3 gives 3. The minimum over every root is the exact girth.

### The Core Invariant: BFS Cross-Edge Collisions
In an undirected graph, when expanding vertex $u$ at distance $\text{dist}[u]$ from root $s$:
1. If neighbor $v$ is unvisited: set $\text{dist}[v] = \text{dist}[u] + 1$ and $\text{parent}[v] = u$.
2. If neighbor $v$ is already visited AND $v \neq \text{parent}[u]$:
   - A non-tree edge closes a real cycle with the tree path between its endpoints.
   - The source's candidate is `dist[u] + dist[v] + 1`; subtract twice the shared-prefix length to obtain that fundamental cycle's actual length. Candidate and simple-cycle length need not be equal.

To find the global girth across the entire graph, iterate $s \in [1 \dots V]$ as the root of an independent BFS. The global minimum cycle length over all roots gives the graph girth in $\mathcal{O}(V(V + E))$ time.

| Actual example | What to revisit |
| :--- | :--- |
| [Shortest Cycle in an Undirected Graph (Graph Girth)](../topics/graphs/shortest-cycle-in-a-graph/problem.md) | [Visual BFS walkthrough](../topics/graphs/shortest-cycle-in-a-graph/all-roots-bfs.md): shared stems, queue discovery, parent guard, and why all roots give the exact minimum. |
