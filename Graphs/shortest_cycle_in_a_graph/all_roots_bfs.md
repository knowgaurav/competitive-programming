---
title: "Shortest Cycle in a Graph — BFS from every root"
aliases:
  - "Graph Girth — queue and shared-stem walkthrough"
  - "Shortest Cycle — all-roots BFS visual guide"
type: approach
topic: graphs
patterns:
  - bfs_cycle_detection
  - shortest_cycle
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/bfs_cycle_detection
  - dsa/pattern/shortest_cycle
approach: all_roots_bfs
parent_problem: "[[Graphs/shortest_cycle_in_a_graph/problem]]"
note_read_min: 20
estimate_basis: "Trace shared stems, FIFO discovery, the parent guard, first-collision ordering, and the global minimum proof"
---

# Shortest Cycle in a Graph — BFS from every root

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [BFS cycle pattern](../../Patterns/bfs_cycle_detection.md)

**Read and trace:** about 20 minutes, included in the problem's learning budget. Pattern: shortest distances in an unweighted, undirected graph. Difficulty focus: understanding why a per-root candidate can overcount while the final answer is exact. Hypothetical Big Tech practice: Uber street loops, Meta mutual connections, Google bidirectional mesh links, and Amazon bidirectional transfer routes.

**Saved approach:** `get_min_cycle(start_node)` inside [solution.cpp](./solution.cpp), called for every vertex by `solve()`. There are no implemented sibling approaches. It takes O(V(V + E)) time and O(V) auxiliary space, excluding the adjacency list. Edge-removal BFS is an unimplemented alternative: O(E(V + E)) time, O(V) auxiliary space, with simpler cycle reconstruction but more edge searches when E is large.

## 1. The mental leap: move your starting point

Let's break this down together. Imagine two friends leave the same junction, walk along shortest routes, and find a road joining their endpoints. That extra road closes a loop. But if they shared the first few roads, adding both journey lengths counts those shared roads twice.

![The same triangle has candidate 7 from root 1 and candidate 3 from root 3 because the shared stem disappears](./assets/all_roots_bfs_diagram1_shared_stem.svg)

Use this input throughout diagrams 1, 2, and 5. The edge order matters for the queue trace:

```text
5 5
1 2
2 3
3 4
4 5
5 3
```

The triangle is `3—4—5—3`; vertices `1` and `2` form a stem leading into it. `d` in the pictures means the source's `dist` value.

1. Start at `1`. BFS reaches `3` after two edges, then reaches both `4` and `5` after three. Edge `4—5` gives candidate `3 + 3 + 1 = 7`.
2. That number includes the shared route `1—2—3` twice. The actual triangle still has just three edges. In fact, **no simple cycle passes through vertex 1**.
3. Start again at `3`. Now both endpoints of `4—5` are one edge away. The candidate becomes `1 + 1 + 1 = 3`.

The function name `get_min_cycle` is best read as “minimum candidate from this BFS.” Its source comment says “shortest cycle passing through” the root, but the left-hand picture shows why that description is too strong. The implementation becomes an exact girth algorithm through the **outer minimum across every root**.

BFS supplies shortest edge-count distances in an unweighted graph and runs in O(V + E). [CP-Algorithms' BFS reference](https://cp-algorithms.com/graph/breadth-first-search.html) explains those properties. The shared-stem argument and the all-root proof below apply them to this particular code.

## 2. Watch discovery happen before processing

Think of the queue as a line of people waiting to have their roads checked. “Visited” means **already admitted to the line**, not “already finished.” This distinction keeps a vertex from joining the queue more than once.

![BFS rooted at 3 with four FIFO snapshots, then vertex-indexed dist and parent arrays](./assets/all_roots_bfs_diagram2_queue_and_parents.svg)

Start at `3`. The picture's queue front is the **leftmost** cell. Black edges show discovery parents; green `4—5` joins already discovered branches.

| Step | Popped vertex | What changes | Queue after the step |
| --- | --- | --- | --- |
| 1 | None | Mark 3 visited and push it | `[3]` |
| 2 | 3 | Discover 2, then 4, then 5; each gets distance 1 and parent 3 | `[2,4,5]` |
| 3 | 2 | Discover 1 at distance 2, parent 2; skip parent 3 | `[4,5,1]` |
| 4 | 4 | Skip parent 3; neighbor 5 is visited and is not the parent, so candidate 3 appears | `[5,1]` |
| 5 | 5 | Edge back to 4 offers the same candidate; parent 3 is skipped | `[1]` |
| 6 | 1 | Its only neighbor is parent 2 | `[]` |

Vertex `5` is still waiting in the queue when `4` sees it. That is sufficient for the collision check because its shortest distance and parent were fixed when it was pushed.

The bottom arrays use **vertex IDs 1 through 5** as indices:

- `dist = [2,1,0,1,1]`.
- `parent = [2,3,-1,3,3]`.
- All five `visited` entries are 1 at the end.

At function entry, every `dist` is zero, every `visited` is zero, and every `parent` is `-1`. Only the root's zero distance initially means “zero edges away.” An unreached vertex also has distance zero in this code, so always use `visited` to distinguish it. The root's parent stays `-1`.

The graph itself is not changed. The `int &neighbour` loop variable refers to an adjacency entry but never assigns to it. Each call creates fresh search arrays and a fresh queue.

## 3. A return along the same road is not another road

![Without the parent guard a single edge gives a false candidate 2; the saved guard rejects the reverse traversal and returns -1](./assets/all_roots_bfs_diagram3_parent_edge_guard.svg)

Use just vertices `1` and `2` with one physical edge. The adjacency lists contain both `1 → 2` and `2 → 1` because the graph is undirected. They represent two directions along **the same edge**.

On the left, the intentionally incorrect version accepts the reverse traversal and computes `1 + 0 + 1 = 2`. The red cross rejects that supposed cycle. On the right, the saved condition sees that neighbor `1` equals `parent[2]` and skips it. No candidate improves the initial value `2510`; after all roots, the driver prints `-1`.

For a simple graph, genuine cycles have at least three distinct vertices. If input allows self-loops or distinct parallel edges, clarify whether they count as lengths 1 and 2. This source does detect those global lengths under the multigraph convention: a loop is seen at its own root, and a duplicate edge is seen again while its other endpoint is already visited. That differs from mistakenly counting two directions of a **single** edge.

The fixed sentinel is a real input assumption. The source comment assumes `N <= 2500`, so every finite simple-cycle length is below `2510`. No input guard enforces this. A graph that is one 2510-vertex cycle would leave `res == 2510` and incorrectly print `-1`. Extra isolated vertices alone do not create false cycles.

## 4. The first collision is not necessarily the best one

![During one adjacency scan, neighbor 5 offers candidate 4 and the next neighbor 4 offers candidate 3](./assets/all_roots_bfs_diagram4_first_collision_trap.svg)

For this separate example, use the edges in this order:

```text
5 6
1 2
1 3
1 4
2 5
3 5
3 4
```

Root `1` first discovers `2`, `3`, and `4`, all at distance 1. When `2` is popped, it discovers `5` at distance 2. Then `3` is popped; its adjacency order is `[1,5,4]`.

1. Skip `1`, which is `parent[3]`.
2. Neighbor `5` is already visited. Candidate `1 + 2 + 1 = 4` represents `1—2—5—3—1`.
3. The **next neighbor in the same loop**, `4`, is also visited. Candidate `1 + 1 + 1 = 3` represents `1—3—4—1`.

Returning at the first collision would give 4 here. The saved implementation takes `min`, completes each adjacency scan, and exhausts the queue. It also completes all V root searches even after finding a triangle. An early global stop at 3 would require a confirmed simple-graph assumption; it is not implemented.

Same-level endpoint distances produce an odd candidate; adjacent levels produce an even candidate. This describes candidate parity, not a promise that every candidate is already the simple-cycle length. A shared stem subtracts twice its length, so parity is preserved.

## 5. Why all roots make the answer exact

![Five temporal snapshots of fresh dist buffers and the running minimum 7, 5, 3, 3, 3](./assets/all_roots_bfs_diagram5_fresh_root_snapshots.svg)

Read downward as **five separate calls over time**. The source does not allocate this as a two-dimensional distance table. The snapshots are stacked so you can compare how moving the root changes the same kind of buffer.

For the stem-and-triangle graph, calls from vertices `1,2,3,4,5` return `7,5,3,3,3`. `res` starts at `2510` and becomes `7 → 5 → 3 → 3 → 3`. Each orange zero marks that call's root.

Here is the correctness argument, with both directions spelled out:

1. **No accepted candidate can be smaller than the true girth.** For a non-tree edge `u—v`, the tree path from u to v plus that edge is a real simple cycle. If both root paths share a prefix ending at vertex a, the cycle length is `dist[u] + dist[v] + 1 - 2*dist[a]`. The source's candidate is at least that real length, which is at least the graph's girth.
2. **Some call produces a candidate no larger than the girth.** Pick a root on a shortest cycle of length g. BFS distances to its cycle vertices are no longer than their shorter arcs around that cycle. For every edge of this cycle, the two shorter-arc distances sum to at most g − 1. At least one cycle edge is not in the BFS tree, so its accepted candidate is at most g.
3. The lower and upper bounds meet: the global minimum is exactly g. If the graph is a forest, every edge is a discovery edge or its reverse; no candidate appears, and the source prints `-1`.

This proof does not require every candidate, or every root run, to equal a cycle passing through the root. That is the useful distinction to keep when explaining the algorithm aloud.

## What the repeated work costs

Each call initializes three vectors of length V + 1, visits its reachable vertices once, and inspects both adjacency entries of each reachable undirected edge. A call is O(V + E), including the full-array initialization. There are exactly V calls, giving **O(V(V + E)) time**.

On the five-vertex running example, every root visits 5 vertices and scans 10 adjacency entries: 25 pops and 50 edge-entry checks across the five runs, plus the array initialization work. The downward snapshots make the repetition visible. Even an edgeless input still has O(V²) initialization work in this source; searches reaching tiny components do not avoid allocating full-length vectors.

`dist`, `parent`, `visited`, and the queue consume **O(V) auxiliary space**. They are released at the end of a call and rebuilt for the next root, so sequential searches do not multiply peak memory by V. The graph adds O(V + E) storage. The integer macro makes the three vectors' elements 64-bit; this does not change their asymptotic bound. There is no recursion or graph copy.

For large sparse graphs, peeling degree-0/1 vertices can remove vertices that are in no cycle; stopping at a proven depth bound can avoid work too. Neither optimization is present, neither implies a universal linear-time girth algorithm, and their benefit depends on the input.

## 30-second rapid revision

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | The same triangle scores 7, then 3 | Shared stems inflate a root's candidate | “I run BFS from every vertex so a root on a shortest cycle removes that overcount.” |
| 2 | Queue `[4,5,1]` and fixed parent pointers | Discovery is recorded at enqueue time | “Each vertex enters the queue once, with its shortest distance already fixed.” |
| 3 | The red cross on a one-road bounce | Reverse adjacency is the same physical edge | “I skip the current vertex's parent before accepting a visited-neighbor collision.” |
| 4 | One neighbor gives 4; the next gives 3 | First collision and minimum are different | “I keep taking the minimum; this implementation completes every BFS.” |
| 5 | Fresh distance rows, result settling at 3 | Repeated time, reused peak storage | “V searches cost O(V(V + E)); their buffers use O(V) extra memory.” |

**Recall exercise:** Explain why `get_min_cycle(1)` returns 7 even though no simple cycle contains vertex 1. Then explain why the final result is 3 without claiming that every root run is exact.

## Preserved implementation

[Read the complete saved C++ implementation](./solution.cpp). The source functions are `get_min_cycle(int start_node)` for one candidate search and `solve()` for input construction, all-root minimization, and the sentinel-to-`-1` conversion. The guide documents those functions as they are; it adds no second solution and makes no code changes.

This is the exact decision fragment used by the saved search:

```cpp
using namespace std;

if(!visited[neighbour]){
    visited[neighbour] = true;
    dist[neighbour] = 1 + dist[curr_node];
    parent[neighbour] = curr_node;
    q.push(neighbour);
}else if(neighbour != parent[curr_node]){
    cycle_length = min(cycle_length, dist[curr_node] + dist[neighbour] + 1);
}
```

For a related revision contrast, [articulation points](../articulation_points/tarjan_dfs.md) asks whether removing a vertex splits connectivity and uses one DFS forest. This problem asks for a minimum cycle length and repeats BFS from every root; the parent guard alone does not make their remaining invariants interchangeable.
