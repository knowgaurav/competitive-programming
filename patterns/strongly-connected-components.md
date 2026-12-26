---
title: "Strongly Connected Components — condensation DAG and component isolation"
aliases:
  - "Strongly Connected Components pattern"
  - "SCC pattern"
type: pattern
topic: graphs
patterns:
  - strongly_connected_components
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/strongly_connected_components
note_read_min: 5
estimate_basis: "Explain maximal mutually reachable subgraphs, cycle condensation into DAGs, topological ordering of components, and 2-SAT / cycle reduction"
---

# Strongly Connected Components — condensation DAG and component isolation

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md) · [Graph transposition](graph-transposition.md)

**Read:** about 5 minutes. Use Strongly Connected Components when you need to partition a directed graph into maximal subgraphs where every vertex in a component can reach every other vertex in that same component.

### The Core Invariant: The Condensation DAG
If you collapse every SCC into a single macro-vertex, the resulting component graph contains **zero directed cycles**:
1. All cycles exist **strictly inside** individual SCCs.
2. The macro-graph is strictly a **Directed Acyclic Graph (DAG)**.
3. Because the condensation graph is a DAG, it has a well-defined topological order, with identifiable source components (in-degree 0) and sink components (out-degree 0).

### Key Algorithms & Trade-offs
* **Kosaraju's Algorithm (2-Pass DFS)**:
  - Pass 1 on $G$ records vertices in decreasing finish order (topological sort of the condensation DAG).
  - Pass 2 reverses edges ($G^T$) and runs DFS in stack order. Reversal converts sources into sinks, isolating each SCC without cross-leakage.
  - $\mathcal{O}(V + E)$ time, $\mathcal{O}(V + E)$ space. Mentally trivial to implement.
* **Tarjan's Algorithm (1-Pass DFS)**:
  - Computes discovery times (`tin`) and low-link values (`low`) along with an explicit component recursion stack.
  - $\mathcal{O}(V + E)$ time, $\mathcal{O}(V)$ auxiliary space (avoids storing $G^T$).

| Actual example | What to revisit |
| :--- | :--- |
| [Kosaraju's Algorithm](../topics/graphs/basics/strongly-connected-components/problem.md) | Two-pass DFS on original graph $G$ and transposed graph $G^T$, topological finish stack, and sink isolation. |
| [Number of SCCs with In-degree Zero](../topics/graphs/source-sccs-in-condensation-graph/problem.md) | Condensation DAG source identification, boundary edge filtering, and minimum seed broadcast sets. |
