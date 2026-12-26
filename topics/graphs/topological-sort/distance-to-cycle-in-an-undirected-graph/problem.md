---
title: Distance to a Cycle in Undirected Graph
aliases:
- Distance to Cycle
- LeetCode 2204
- Peel Cycle Kahn Multi-Source BFS
type: problem
topic: graphs
patterns:
- topological_sort
- multi_source_bfs
tags:
- dsa/type/problem
- dsa/topic/graphs
- dsa/pattern/topological_sort
- dsa/pattern/multi_source_bfs
note_read_min: 3
first_learn_min: 35
recall_min: 6
solve_min: 20
estimate_basis: Kahn leaf-peeling degree pruning combined with multi-source BFS wavefront
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 2ab1a6a4-99e2-5c8a-94bd-f42073a61fda
---

# Distance to a Cycle in Undirected Graph

[Home](../../../../Study_Home.md) · [Graphs](../../README.md) · [Topological sort](../../../../patterns/topological-sort.md) · [Multi-source BFS](../../../../patterns/multi-source-bfs.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 35 min · timed re-solve 20 min.

| Implemented approach | Visual guide / reading budget | Code reference | Time / auxiliary space | Mental complexity |
| :--- | :--- | :--- | :--- | :--- |
| `Undirected Kahn Peeling + Multi-Source BFS` | [Kahn & Multi-Source BFS guide](kahn-multisource-bfs.md) · 5 min | [solution.cpp](solution.cpp) | $\mathcal{O}(n)$ / $\mathcal{O}(n)$ | Moderate — Two-phase topological pruning and wavefront expansion |

**Problem in plain English:** Given a connected undirected graph of $n$ nodes and $n$ edges with exactly one cycle, return the shortest distance from each node to any node on the cycle.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “A connected graph with $n$ nodes and $n$ edges is a pseudotree (one cycle with attached trees). Leaves have degree 1, while cycle nodes have degree $\ge 2$. Peeling degree-1 nodes via Kahn's algorithm isolates the cycle. Seeding all cycle nodes at distance 0 in a multi-source BFS queue propagates distances outward in $\mathcal{O}(n)$ time.”

### 1. Concept — what knowledge applies?

- **Undirected Kahn Peeling:** Pruning degree-1 leaves iteratively peels branches down to the cycle core.
- **Multi-Source BFS Wavefront:** Enqueueing all cycle nodes at distance 0 computes nearest-cycle distances in a single traversal pass.

### 2. Framework — how do I recognize it?

- Connected graph with $V = E = n \to$ single cycle plus trees (pseudotree).
- Distance from all nodes to a shared target set $\to$ multi-source BFS outward from the set.
- **Analogies:** 🚗 **Uber:** Feeder streets to an orbital ring road. 🌐 **Google:** Edge routers feeding a core fiber loop.

### 3. Form — which reusable solution shape?

Two-phase pipeline: Undirected Kahn Peeling $\to$ Multi-Source BFS.

**Key Invariant:** Cycle nodes never reach degree 1; every tree node reaches degree 1 and is pruned.

**Steps:**
1. Push nodes with $\text{degree} = 1$ to queue $Q$; mark `in_cycle = false`.
2. Pop $u$, decrement neighbor degrees. If a neighbor reaches degree 1, mark `in_cycle = false` and enqueue it.
3. Enqueue all cycle nodes (`in_cycle == true`) with $\text{dist} = 0$; all others get $\infty$.
4. Standard BFS: relax $\text{dist}[v] = \text{dist}[curr] + 1$ for unvisited neighbors.

### 4. Tactics — what should I reuse elsewhere?

- **Undirected Kahn's for 2-Cores:** Queue $\text{degree} \le 1$ to strip trees and isolate cycles.
- **Target Inversion:** Run one BFS outward *from* target set $S$ rather than $n$ separate searches *to* $S$.

### 5. Mistakes & distinctions — what could go wrong?

- **Per-Node BFS:** Running separate BFS per node takes $\mathcal{O}(n^2)$; multi-source BFS takes $\mathcal{O}(n)$.
- **DFS Recursion & Parent Guards:** DFS cycle finding needs parent guards against $u \to v \to u$ false cycles and risks stack overflow; Kahn's is iterative and stack-safe.
- **Pure Cycle Edge Case:** If the graph is an unbranched cycle, zero leaves peel; all distances correctly return 0.

**Complexity:** $\mathcal{O}(n)$ time and $\mathcal{O}(n)$ auxiliary space.

**Round 2 / curveballs:** With positive edge weights, keep Phase 1 (Kahn's) and replace Phase 2 with multi-source Dijkstra in $\mathcal{O}(n \log n)$.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — peeling guarantee, BFS optimality, and DFS contrast</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why does degree-1 peeling isolate the cycle?**
   Cycle nodes have $\ge 2$ cycle edges, so external leaf pruning never drops their degree below 2. Tree nodes cascade to degree 1 and get pruned.

2. **Why multi-source BFS instead of separate searches?**
   Separate searches take $\mathcal{O}(n^2)$. Seeding cycle nodes at distance 0 visits each edge once in $\mathcal{O}(n)$ time.

3. **Why choose Kahn's over DFS?**
   DFS risks $\mathcal{O}(n)$ recursion depth and requires parent guards. Kahn's is iterative, stack-safe, and cleanly isolates cycle nodes.
</details>
