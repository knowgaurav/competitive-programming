---
title: "Multi-source BFS"
aliases:
  - "BFS from several sources"
type: pattern
topic: graphs
patterns:
  - multi_source_bfs
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/multi_source_bfs
note_read_min: 2
estimate_basis: "Recognize equal-cost nearest-source paths and shared BFS initialization"
---

# Multi-source BFS

[Study home](../Study_Home.md) · [Graphs roadmap](../Topics/Graphs.md)

**Read:** 2 minutes. Use this when many starting vertices share equal-cost edges and each target needs its distance to the nearest start.

Queue all sources at distance zero before traversal. Mark each newly discovered vertex before enqueueing. FIFO order processes distances in increasing layers, so first arrival gives the shortest distance from any source. Sources share work: each vertex is discovered once rather than once per source.

On a four-neighbor grid without obstacles, shortest-path distance equals Manhattan distance. Keep original source identity separately if it is needed after mutating visited cells. Arbitrary weighted edges need relaxation rather than first-arrival marking.

| Canonical problem | Reusable decision |
| --- | --- |
| [Farthest Zero from Any 1](../Graphs/farthest_zero_from_any_one/problem.md) | Seed all ones; the last discovered zero maximizes nearest-source distance. |
| [Distance to a Cycle in Undirected Graph](../Graphs/Topological_Sort/dist_to_cycle_in_a_undirected_graph/problem.md) | Seed all cycle nodes at distance 0 to expand distances outward along tree branches. |

General cost: O(V + E) time and O(V) auxiliary space. Four-neighbor grids reduce this to O(NM).
