---
title: Graphs — DSA roadmap
aliases:
- Graphs study roadmap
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
estimate_basis: Refresh directed graph representations, reachability asymmetry, DFS finish ordering, condensation DAGs, undirected DFS tree low-link invariants, BFS tree cross-edge cycle
  detection, connected components, Dijkstra shortest path DAG DP, and 0-1 BFS deque monotonicity before the indexed problems
---

# Graphs — directed decompositions and connectivity

[Study home](../../Study_Home.md) · [Strongly connected components](../../patterns/strongly-connected-components.md) · [Graph transposition](../../patterns/graph-transposition.md) · [Topological sort](../../patterns/topological-sort.md) · [Articulation points](../../patterns/articulation-points.md) · [BFS cycle detection](../../patterns/bfs-cycle-detection.md) · [Connected components](../../patterns/connected-components.md) · [Shortest path DAG](../../patterns/shortest-path-dag.md) · [0-1 BFS](../../patterns/zero-one-bfs.md) · [Multi-source BFS](../../patterns/multi-source-bfs.md) · [Dijkstra](../../patterns/dijkstra.md) · [Group hub reduction](../../patterns/state-reduction.md)

**Prerequisites:** directed vs undirected graphs, adjacency lists, depth-first search traversal trees, call stack unwinding, DAG topological sorting, tree edges vs back edges, breadth-first search concentric level expansion, connected component partitions, Dijkstra min-heap shortest path relaxations, and 0-1 BFS deque monotonicity. Allow about 5 minutes for this refresher.

In directed graphs, reachability is asymmetric: node $u$ reaching node $v$ does not imply node $v$ reaches node $u$. Decomposing a directed graph into its maximal mutually reachable subgraphs partitions the graph into **Strongly Connected Components (SCCs)**. In undirected graphs, DFS spanning trees classify edges into tree edges and back edges, enabling linear-time detection of critical **Articulation Points** (cut vertices), while BFS tree cross-edge collisions detect the minimum **Shortest Cycle (Girth)**. Component-level DFS/BFS traversals partition disjoint subgraphs to optimize global infrastructure via **Connected Components** and spanning forests. In weighted networks, Dijkstra relaxation coupled with dynamic programming evaluates multi-attribute metrics across the **Shortest Path DAG**, while **0-1 BFS** exploits deque push-front/push-back mechanics to achieve linear time on binary-weight graphs and grids. In DAGs, linear orderings resolve dependencies, and graph transposition paired with max-heaps determines lexicographically optimal **Topological Labelling**.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | [Kosaraju's Algorithm](basics/strongly-connected-components/problem.md) | Condensation DAG, finish stack, and graph transposition | 60 min | 12 min | 25 min |
| 2 | [Number of SCCs with In-degree Zero](source-sccs-in-condensation-graph/problem.md) | Condensation DAG, inter-SCC in-degree tracking | 50 min | 10 min | 25 min |
| 3 | [Articulation Points & Cut Vertices](articulation-points/problem.md) | Undirected DFS tree, `tin`/`low` discovery tracking, and cut vertex conditions | 60 min | 15 min | 30 min |
| 4 | [Shortest Cycle in a Graph (Girth)](shortest-cycle-in-a-graph/problem.md) | All-pairs BFS, tree level collision, and parent guard | 50 min | 12 min | 25 min |
| 5 | [Topological Labelling in a DAG](topological-labelling/problem.md) | Graph transpose, sink max-heap Kahn, backward label assignment | 55 min | 12 min | 25 min |
| 6 | [Gotham Rises (Roads and Libraries)](gotham-rises/problem.md) | Connected components, spanning forest, and greedy threshold | 40 min | 10 min | 20 min |
| 7 | [Flight Details (CSES Investigation)](flight-details/problem.md) | Dijkstra multi-state DP on shortest path DAG (cost, ways, min/max hops) | 45 min | 12 min | 25 min |
| 8 | [One Punch Man (Stronger Takahashi)](one-punch-man/problem.md) | 0-1 BFS, deque monotonicity, and 2x2 grid punch geometry | 40 min | 10 min | 20 min |
| 9 | [Farthest Zero from Any 1 (Multi-Source Wavefront)](farthest-zero-from-any-one/problem.md) | Multi-source BFS, concentric wavefront expansion, max-min isolation | 35 min | 6 min | 20 min |
| 10 | [Three-Tier Transit](three-tier-transit/problem.md) | Split arrival/departure hubs, multi-source Dijkstra | 35 min | 6 min | 20 min |
| 11 | [Distance to a Cycle in Undirected Graph](topological-sort/distance-to-cycle-in-an-undirected-graph/problem.md) | Undirected Kahn leaf peeling, 2-core cycle isolation, multi-source BFS | 35 min | 6 min | 20 min |

**Partial roadmap totals:** first pass 510 min = 5 min topic introduction + 505 min for 11 canonical problems. Review-only recall totals 111 min; timed re-solving totals 255 min.

Start with [Kosaraju's two-pass algorithm](basics/strongly-connected-components/kosaraju-algorithm.md) to build intuition around the condensation DAG and sink isolation. Then apply condensation properties to count root source components in [Number of SCCs with In-degree Zero](source-sccs-in-condensation-graph/problem.md). Transition to undirected connectivity with [Articulation Points & Cut Vertices](articulation-points/problem.md) to master DFS tree classifications and low-link invariants, conquer unweighted loop minimization with [Shortest Cycle in a Graph (Girth)](shortest-cycle-in-a-graph/problem.md), master greedy priority inversions on DAG transposes with [Topological Labelling in a DAG](topological-labelling/problem.md), optimize component-level infrastructure budgets with [Gotham Rises (Roads and Libraries)](gotham-rises/problem.md), conquer multi-attribute optimal route tracking with [Flight Details (CSES Investigation)](flight-details/problem.md), and master binary-cost grid pathfinding with [One Punch Man (Stronger Takahashi)](one-punch-man/problem.md).

## Problem directory

Separate reachability, distance and component questions. Test a disconnected graph, then add an edge that creates a cycle.

[Study plan](../../docs/study-plan.md) · [All topics](../../Study_Home.md#topics)

| Order | Exercise | Group |
| ---: | --- | --- |
| 1 | [Snakes Ladders](../../practice-sets/standard/set-04/snakes-ladders/problem.md) | Standard · Set 04 |
| 2 | [Farthest Zero From Any One](farthest-zero-from-any-one/problem.md) | Graphs |
| 3 | [Infected People](../../practice-sets/achiever/set-01/infected-people/problem.md) | Achiever · Set 01 |
| 4 | [Shortest Cycle in a Graph](shortest-cycle-in-a-graph/problem.md) | Graphs |
| 5 | [Topological Labelling](topological-labelling/problem.md) | Graphs |
| 6 | [Distance to a Cycle in an Undirected Graph](topological-sort/distance-to-cycle-in-an-undirected-graph/problem.md) | Topological Sort |
| 7 | [Strongly Connected Components](basics/strongly-connected-components/problem.md) | Basics |
| 8 | [Source SCCs in Condensation Graph](source-sccs-in-condensation-graph/problem.md) | Graphs |
| 9 | [Articulation Points](articulation-points/problem.md) | Graphs |
| 10 | [Flight Details](flight-details/problem.md) | Graphs |
| 11 | [Gotham Rises](gotham-rises/problem.md) | Graphs |
| 12 | [One Punch Man](one-punch-man/problem.md) | Graphs |
| 13 | [Three Tier Transit](three-tier-transit/problem.md) | Graphs |
| 14 | [Easy Graph Queries](easy-graph-queries/problem.md) | Graphs |
| 15 | [One Edge](one-edge/problem.md) | Graphs |
| 16 | [Round Trip I](round-trip-i/problem.md) | Graphs |
| 17 | [Creating Teams](creating-teams/problem.md) | Graphs |
| 18 | [Round Trip II](round-trip-ii/problem.md) | Graphs |
| 19 | [Color Tree](color-tree/problem.md) | Graphs |
| 20 | [Counting Rooms](counting-rooms/problem.md) | Graphs |
| 21 | [Save Yourself](save-yourself/problem.md) | Graphs |
| 22 | [Smallest Topological Order](smallest-topological-order/problem.md) | Graphs |
| 23 | [Complete the Game](complete-the-game/problem.md) | Graphs |
| 24 | [Single-Source Shortest Paths](single-source-shortest-paths/problem.md) | Graphs |
| 25 | [Maximum Score with Bellman–Ford](maximum-score-bellman-ford/problem.md) | Graphs |
| 26 | [All-Pairs Shortest Paths](all-pairs-shortest-paths/problem.md) | Graphs |
| 27 | [Budget Travelling](budget-travelling/problem.md) | Graphs |
| 28 | [Count Shortest Paths in a Grid](count-shortest-paths-in-a-grid/problem.md) | Graphs |
| 29 | [Jump Game](jump-game/problem.md) | Graphs |
| 30 | [Building Roads](building-roads/problem.md) | Graphs |
