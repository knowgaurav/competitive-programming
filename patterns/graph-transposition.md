---
title: "Graph Transposition — reversing reachability to isolate components"
aliases:
  - "Graph Transposition pattern"
  - "Edge Reversal pattern"
type: pattern
topic: graphs
patterns:
  - graph_transposition
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/graph_transposition
note_read_min: 5
estimate_basis: "Explain edge reversal u->v into v->u, reversing reachability paths, converting source DAG components into sinks, and dual-direction BFS/DFS"
---

# Graph Transposition — reversing reachability to isolate components

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md) · [Strongly connected components](strongly-connected-components.md)

**Read:** about 5 minutes. Graph transposition builds the reverse graph $G^T = (V, E^T)$ where every directed edge $(u, v) \in E$ is replaced by the reverse edge $(v, u) \in E^T$.

### When to Apply Graph Transposition
1. **Reversing Macro Reachability**:
   In a Directed Acyclic Graph (DAG) or Condensation DAG, reversing all edges inverts the topological flow:
   - Source components (in-degree 0 in $G$) become **sink components** (out-degree 0 in $G^T$).
   - Sink components become source components.
2. **Preventing Cross-Component Leakage**:
   If $C_1 \to C_2$ in $G$, then in $G^T$, $C_1 \leftarrow C_2$.
   Starting a traversal at a vertex in $C_1$ on $G^T$ cannot cross over into $C_2$ because the edge points inward towards $C_1$. This is the mathematical cornerstone of Kosaraju's algorithm.
3. **Multi-Source to Target Reachability**:
   When answering "which nodes can reach target $T$?", instead of running $V$ separate BFS searches from every node to $T$, transpose the graph and run a single BFS outward from $T$ in $\mathcal{O}(V + E)$ time!

| Actual example | What to revisit |
| :--- | :--- |
| [Kosaraju's Algorithm](../topics/graphs/basics/strongly-connected-components/problem.md) | Reversing all edges into `adjT` to convert source components into dead-end sinks during Phase 3. |
| [Topological Labelling in a DAG](../topics/graphs/topological-labelling/problem.md) | Transposing directed edges to turn sinks into in-degree 0 sources for backward max-heap label assignment. |
