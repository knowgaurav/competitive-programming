---
title: "Graphs — DSA roadmap"
aliases:
  - "Graphs study roadmap"
type: topic
topic: graphs
patterns:
  - strongly_connected_components
  - topological_sort
  - graph_transposition
  - articulation_points
  - bfs_cycle_detection
  - connected_components
  - dijkstra
  - shortest_path_dag
  - zero_one_bfs
  - multi_source_bfs
  - state_reduction
tags:
  - dsa/type/topic
  - dsa/topic/graphs
note_read_min: 4
intro_min: 5
estimate_basis: "Refresh directed graph representations, reachability asymmetry, DFS finish ordering, condensation DAGs, undirected DFS tree low-link invariants, BFS tree cross-edge cycle detection, connected components, Dijkstra shortest path DAG DP, and 0-1 BFS deque monotonicity before the indexed problems"
---

# Graphs — directed decompositions and connectivity

[Study home](../Study_Home.md) · [Strongly connected components](../Patterns/strongly_connected_components.md) · [Graph transposition](../Patterns/graph_transposition.md) · [Topological sort](../Patterns/topological_sort.md) · [Articulation points](../Patterns/articulation_points.md) · [BFS cycle detection](../Patterns/bfs_cycle_detection.md) · [Connected components](../Patterns/connected_components.md) · [Shortest path DAG](../Patterns/shortest_path_dag.md) · [0-1 BFS](../Patterns/zero_one_bfs.md) · [Multi-source BFS](../Patterns/multi_source_bfs.md) · [Dijkstra](../Patterns/dijkstra.md) · [Group hub reduction](../Patterns/state_reduction.md)

**Prerequisites:** directed vs undirected graphs, adjacency lists, depth-first search traversal trees, call stack unwinding, DAG topological sorting, tree edges vs back edges, breadth-first search concentric level expansion, connected component partitions, Dijkstra min-heap shortest path relaxations, and 0-1 BFS deque monotonicity. Allow about 5 minutes for this refresher.

In directed graphs, reachability is asymmetric: node $u$ reaching node $v$ does not imply node $v$ reaches node $u$. Decomposing a directed graph into its maximal mutually reachable subgraphs partitions the graph into **Strongly Connected Components (SCCs)**. In undirected graphs, DFS spanning trees classify edges into tree edges and back edges, enabling linear-time detection of critical **Articulation Points** (cut vertices), while BFS tree cross-edge collisions detect the minimum **Shortest Cycle (Girth)**. Component-level DFS/BFS traversals partition disjoint subgraphs to optimize global infrastructure via **Connected Components** and spanning forests. In weighted networks, Dijkstra relaxation coupled with dynamic programming evaluates multi-attribute metrics across the **Shortest Path DAG**, while **0-1 BFS** exploits deque push-front/push-back mechanics to achieve linear time on binary-weight graphs and grids. In DAGs, linear orderings resolve dependencies, and graph transposition paired with max-heaps determines lexicographically optimal **Topological Labelling**.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | [Kosaraju's Algorithm](../Graphs/Basics/strongly_connected_components/problem.md) | Condensation DAG, finish stack, and graph transposition | 60 min | 12 min | 25 min |
| 2 | [Number of SCCs with In-degree Zero](../Graphs/no_of_sccs_with_indegree_zero_in_condensed_graph/problem.md) | Condensation DAG, inter-SCC in-degree tracking | 50 min | 10 min | 25 min |
| 3 | [Articulation Points & Cut Vertices](../Graphs/articulation_points/problem.md) | Undirected DFS tree, `tin`/`low` discovery tracking, and cut vertex conditions | 60 min | 15 min | 30 min |
| 4 | [Shortest Cycle in a Graph (Girth)](../Graphs/shortest_cycle_in_a_graph/problem.md) | All-pairs BFS, tree level collision, and parent guard | 50 min | 12 min | 25 min |
| 5 | [Topological Labelling in a DAG](../Graphs/topological_labelling/problem.md) | Graph transpose, sink max-heap Kahn, backward label assignment | 55 min | 12 min | 25 min |
| 6 | [Gotham Rises (Roads and Libraries)](../Graphs/gotham_rises/problem.md) | Connected components, spanning forest, and greedy threshold | 40 min | 10 min | 20 min |
| 7 | [Flight Details (CSES Investigation)](../Graphs/flight_details/problem.md) | Dijkstra multi-state DP on shortest path DAG (cost, ways, min/max hops) | 45 min | 12 min | 25 min |
| 8 | [One Punch Man (Stronger Takahashi)](../Graphs/one_punch_man/problem.md) | 0-1 BFS, deque monotonicity, and 2x2 grid punch geometry | 40 min | 10 min | 20 min |
| 9 | [Farthest Zero from Any 1 (Multi-Source Wavefront)](../Graphs/farthest_zero_from_any_one/problem.md) | Multi-source BFS, concentric wavefront expansion, max-min isolation | 35 min | 6 min | 20 min |
| 10 | [Three-Tier Transit](../Graphs/three_tier_transit/problem.md) | Split arrival/departure hubs, multi-source Dijkstra | 35 min | 6 min | 20 min |
| 11 | [Distance to a Cycle in Undirected Graph](../Graphs/Topological_Sort/dist_to_cycle_in_a_undirected_graph/problem.md) | Undirected Kahn leaf peeling, 2-core cycle isolation, multi-source BFS | 35 min | 6 min | 20 min |

**Partial roadmap totals:** first pass 510 min = 5 min topic introduction + 505 min for 11 canonical problems. Review-only recall totals 111 min; timed re-solving totals 255 min.

Start with [Kosaraju's two-pass algorithm](../Graphs/Basics/strongly_connected_components/kosaraju_algorithm.md) to build intuition around the condensation DAG and sink isolation. Then apply condensation properties to count root source components in [Number of SCCs with In-degree Zero](../Graphs/no_of_sccs_with_indegree_zero_in_condensed_graph/problem.md). Transition to undirected connectivity with [Articulation Points & Cut Vertices](../Graphs/articulation_points/problem.md) to master DFS tree classifications and low-link invariants, conquer unweighted loop minimization with [Shortest Cycle in a Graph (Girth)](../Graphs/shortest_cycle_in_a_graph/problem.md), master greedy priority inversions on DAG transposes with [Topological Labelling in a DAG](../Graphs/topological_labelling/problem.md), optimize component-level infrastructure budgets with [Gotham Rises (Roads and Libraries)](../Graphs/gotham_rises/problem.md), conquer multi-attribute optimal route tracking with [Flight Details (CSES Investigation)](../Graphs/flight_details/problem.md), and master binary-cost grid pathfinding with [One Punch Man (Stronger Takahashi)](../Graphs/one_punch_man/problem.md).
