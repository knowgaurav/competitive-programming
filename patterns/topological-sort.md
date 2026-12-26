---
title: "Topological Sort — Kahn's algorithm, DAG ordering, and priority labelling"
aliases:
  - "Topological sort pattern"
  - "Kahn's algorithm pattern"
  - "DAG linear ordering"
type: pattern
topic: graphs
patterns:
  - topological_sort
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/topological_sort
note_read_min: 5
estimate_basis: "In-degree tracking, Kahn's BFS queue peeling, cycle detection in directed graphs, and lexicographical priority variants"
---

# Topological Sort — Kahn's algorithm, DAG ordering, and priority labelling

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 5 minutes. Use the Topological Sort pattern whenever tasks, nodes, or build targets have directed dependencies ($u \to v$) and must be arranged linearly such that every dependency appears before its dependent.

### The Core Invariants of Kahn's Algorithm
1. **In-Degree as a Dependency Counter**: A vertex with $\text{in-degree} = 0$ has all prerequisites satisfied and is ready to be processed.
2. **Peeling Sources**: When node $u$ is processed, decrement $\text{in-degree}[v]$ for all outgoing neighbors $v$. If $\text{in-degree}[v]$ reaches 0, $v$ becomes an available candidate.
3. **Cycle Detection Guarantee**: If the total count of processed vertices is strictly less than $V$, the graph contains at least one directed cycle (deadlock).

### Critical Distinction: Topological Ordering vs. Topological Labelling
* **Lexicographical Topological Order**: Find an order of vertices $P = [p_1, p_2, \dots, p_N]$ that is lexicographically smallest.
  * *Method*: Forward Kahn's algorithm using a **min-heap** to greedily pick the smallest available vertex ID.
* **Lexicographical Topological Labelling**: Assign labels $\{1 \dots N\}$ to vertices such that the label array $[\text{label}[1], \dots, \text{label}[N]]$ is lexicographically smallest.
  * *Method*: Reverse all edges ($u \to v \to v \to u$), use a **max-heap** on sinks, and assign labels backwards from $N$ down to 1. This prevents early greedy moves from stranding low-indexed vertices with large labels.

| Actual example | What to revisit |
| :--- | :--- |
| [Topological Labelling in a DAG (Minimal Labels)](../topics/graphs/topological-labelling/problem.md) | Graph transpose, max-heap on sinks, backward label assignment from $N$ down to 1, and the forward min-heap trap. |
| [Distance to a Cycle in Undirected Graph](../topics/graphs/topological-sort/distance-to-cycle-in-an-undirected-graph/problem.md) | Undirected Kahn leaf peeling on degree-1 nodes to isolate 2-core cycle, followed by multi-source BFS. |
