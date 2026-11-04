---
title: "Distance to a Cycle in Undirected Graph — Kahn Peeling & Multi-Source BFS"
aliases:
  - "Distance to Cycle Walkthrough"
  - "Kahn Peeling Multi-Source BFS Guide"
type: approach
topic: graphs
patterns:
  - topological_sort
  - multi_source_bfs
parent_problem: "[[Graphs/Topological_Sort/dist_to_cycle_in_a_undirected_graph/problem]]"
approach: kahn_multisource_bfs
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/topological_sort
  - dsa/pattern/multi_source_bfs
note_read_min: 5
estimate_basis: "Trace 3 Excalidraw diagrams for Kahn leaf-peeling, multi-source BFS wavefront, and 2-core invariant"
---

# Distance to a Cycle in Undirected Graph — Kahn Peeling & Multi-Source BFS

[Home](../../../Study_Home.md) · [Graphs](../../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Source implementation](./solution.cpp)

**Read and trace:** 5 minutes. Main revision path.

### Recognition

- **Concept:** Undirected Kahn leaf-peeling and multi-source BFS.
- **Framework:** $V = E = n$ connected $\to$ cycle plus trees; all-nodes-to-cycle $\to$ multi-source BFS from cycle.
- **Form:** Prune degree-1 leaves to isolate cycle; seed cycle nodes at distance 0 to expand BFS.

### Visual trace

#### 1. Phase 1: Kahn's Leaf-Peeling

![Phase 1: Kahn's Leaf-Peeling](./assets/kahn_diagram1_leaf_peeling.svg)

*External tree branches collapse while the cycle remains intact.*

1. **Leaves:** Leaves $\{0, 5, 6\}$ with $\text{degree} = 1$ enter queue $Q$; `in_cycle = false`.
2. **Cascading:** Pruning 0 decrements node 1 ($\text{deg}: 3 \to 2$); pruning 5 and 6 decrements node 4 ($\text{deg}: 3 \to 1$), enqueuing 4.
3. **Stop:** Pruning 4 decrements node 3 ($\text{deg}: 3 \to 2$). Queue empties.

*Invariant:* Surviving nodes with $\text{degree} \ge 2$ form the cycle ($\{1, 2, 3\}$).

#### 2. Phase 2: Multi-Source Concentric BFS

![Phase 2: Multi-Source Concentric BFS](./assets/kahn_diagram2_multisource_bfs.svg)

*Distance expands layer-by-layer outward along tree branches from all cycle nodes.*

1. **Layer 0:** Push cycle nodes $\{1, 2, 3\}$ into $Q$ with `dist = 0`.
2. **Layer 1:** Node 1 relaxes 0 (`dist = 1`); node 3 relaxes 4 (`dist = 1`).
3. **Layer 2:** Node 4 relaxes 5 and 6 (`dist = 2`).

*Invariant:* First arrival in concentric BFS guarantees the shortest distance.

#### 3. The 2-Core Invariant: Tree Collapse vs. Cycle Resilience

![The 2-Core Invariant](./assets/kahn_diagram3_undirected_cycle_invariant.svg)

*Why Kahn's leaf-peeling never enters the cycle.*

1. **Tree Collapse:** Finite branches terminate at leaves ($\text{deg} = 1$), cascading inward.
2. **Cycle Shield:** Cycle vertices have $\ge 2$ cycle edges; external pruning cannot drop degree below 2.

*Invariant:* Kahn's degree-peeling partitions tree nodes from cycle nodes with zero recursion.

### Tactics & mistakes

- **Target Inversion:** Run one BFS outward *from* cycle ($\mathcal{O}(n)$) instead of $n$ separate searches *to* cycle ($\mathcal{O}(n^2)$).
- **Undirected Kahn's:** Queue $\text{degree} \le 1$ to strip trees without edge-reversals or DFS parent guards.
- **Pure Cycle:** Without branches, zero leaves peel; all distances return 0.

**Cost:** $\mathcal{O}(n)$ time and $\mathcal{O}(n)$ space.

### 30-second recall

| Prompt | Short answer |
| :--- | :--- |
| **How does Kahn's isolate the cycle?** | Prune degree-1 leaves; branches collapse while cycle nodes retain degree $\ge 2$. |
| **Why multi-source BFS in $\mathcal{O}(n)$?** | Seeding all cycle nodes at distance 0 visits each edge once. |
| **Why prefer Kahn's over DFS?** | Iterative and stack-safe; avoids recursion overflow and parent guards. |

