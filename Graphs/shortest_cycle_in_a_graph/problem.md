---
title: "Shortest Cycle in an Undirected Graph (Graph Girth)"
aliases:
  - "Shortest Cycle in Graph"
  - "Graph Girth"
  - "Minimum Cycle Length"
  - "BFS Cross-Edge Cycle Detection"
type: problem
topic: graphs
patterns:
  - bfs_cycle_detection
  - shortest_cycle
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/bfs_cycle_detection
  - dsa/pattern/shortest_cycle
note_read_min: 10
first_learn_min: 50
recall_min: 12
solve_min: 25
estimate_basis: "All-pairs BFS tree cross-edge collision, parent edge guard, distance summation, and girth minimization"
status: unassessed
last_reviewed:
next_review:
---

# Shortest Cycle in an Undirected Graph (Graph Girth) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [BFS cycle detection](../../Patterns/bfs_cycle_detection.md)

**Study budget (mentor estimate):** learn 50 min · recall 12 min · timed re-solve 25 min. **This file:** about 10 min to read, included in learning.

| Implemented approach and visual guide | Code reference | Time / auxiliary space, excluding graph storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [BFS from every root: queue, shared stems, and global girth](./all_roots_bfs.md) | [solution.cpp](./solution.cpp) | O(V(V + E)) / O(V) | 20 min, included in learning |

The complete implementation is in [solution.cpp](./solution.cpp). The company stories below are hypothetical practice exercises for **unweighted, undirected** networks, not verified production examples. Directed wait-for dependencies require a different cycle algorithm.

> **Source interpretation:** `get_min_cycle(s)` returns a minimum BFS candidate, which can include a shared stem twice; it does not always return a simple cycle through s. The minimum over all roots is the graph girth. The saved sentinel `2510` relies on the source comment's N <= 2500 assumption, and no pruning or early exit is implemented. The visual guide follows the code without modifying it.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"I run BFS from every vertex to get shortest edge-count distances. A visited non-parent neighbor gives candidate `dist[u] + dist[v] + 1`. It can overcount a shared stem, but no candidate undercuts a real cycle, and a root on a shortest cycle gives an exact minimum. Across all roots, I get the girth in O(V(V + E)) time and O(V) extra space, excluding the graph. If no candidate beats the sentinel, I return -1."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an unweighted, undirected graph $G = (V, E)$ with $V$ vertices and $M$ edges, find the length of the shortest cycle in the entire graph (known in graph theory as the **girth** of the graph). If the graph contains no cycles (i.e., it is a forest or a tree), return `-1`.

* **The Interviewer's Trap (Why Returning the First DFS Cycle Is Insufficient)**:
  * 🗣️ **Interviewer**: *"You mentioned cycle detection. We usually detect cycles using DFS and back-edges. Can't we just run a single DFS, record the cycle when we hit a back-edge, and return its length?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"A DFS traversal explores as deeply as possible before backtracking. If node 1 has triangle 1—2—3—1, but adjacency order sends DFS through the much longer loop 1—4—5—6—…—100—1 first, the first discovered cycle is not the minimum.*
  * *An arbitrary DFS cycle is not a shortest-cycle guarantee. BFS gives shortest unweighted distances naturally, making repeated BFS a straightforward solution. Other correct approaches exist, so I would not claim BFS is the only possible method."*

* **The Core Mental Leap (BFS Tree Cross-Edge Collisions)**:
  * **Invariant 1: Concentric Wavefronts**:
    When running a BFS from a root source vertex $s$, `dist[node]` represents the strictly shortest path length from $s$ to `node`.
  * **Invariant 2: Cycle Formation via Cross-Edges**:
    Suppose vertex $u$ is currently being expanded and looks at an adjacent neighbor $v$:
    1. If $v$ is unvisited: we set $\text{dist}[v] = \text{dist}[u] + 1$ and record $u$ as $v$'s parent in the BFS tree.
    2. If v is already visited and is not `parent[u]`, this is a non-tree edge under the simple-graph assumption. It joins two root paths, which may share a prefix.
  * **Invariant 3: A Candidate, Not Always the Simple-Cycle Length**:
    The source uses `candidate = dist[u] + dist[v] + 1`. If the two tree paths share a prefix ending at vertex a, the actual fundamental cycle has length `candidate - 2*dist[a]`. The candidate is therefore an upper bound on that real cycle. The [shared-stem diagram](./all_roots_bfs.md) shows candidate 7 around a triangle of length 3.
  * **Invariant 4: Why All-Pairs BFS is Necessary**:
    If we only ran BFS from one arbitrary vertex $s$, and the shortest cycle in the graph lived far away in another connected component, or did not pass through $s$, our formula would measure paths from $s$ to the cycle and back, overcounting the cycle length. By initiating an independent BFS from *every* vertex $i \in [1 \dots V]$, we are guaranteed that when $i$ is chosen as a node residing on the true shortest cycle, the collision directly measures the exact girth!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Bidirectional Street-Network Practice)**:
  > *"Imagine a simplified neighborhood where every street is bidirectional and each segment counts as one step. Find the shortest closed route using distinct streets and vertices. Real travel-time or one-way-road constraints would change the model."*

* 🏢 **Meta (Tightest Social Mutual-Connection Pods & Fraud Rings)**:
  > *"In social network fraud analysis, organized syndicates create reciprocal follow/friend loops to artificially inflate trust scores and bypass bot heuristics. Detect the smallest closed referral loop in an unweighted friendship subgraph to isolate tightly clustered bot farms."*

* 🔍 **Google (Dynamic Mesh Telemetry & Broadcast Storm Bounds)**:
  > *"In an ad-hoc peer-to-peer data center switch mesh, unweighted broadcast messages can amplify indefinitely if they circulate through tight loops. To calculate packet TTL thresholds and prevent routing amplification storms, compute the graph girth—the length of the shortest topological cycle in the physical fiber connection fabric."*

* 📦 **Amazon (Automated Warehouse Conveyor Recirculation Loops)**:
  > *"In a robotic fulfillment center, automated sortation bins travel across bidirectional conveyor belts. If a diverter malfunctions, packages can become trapped in an infinite circulation loop. Identify the minimum loop length in the conveyor network so engineers can place optical sensors at the most sensitive recirculation choke points."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Acyclic Graphs (Forests & Trees)**:
   - *Verbal Script*: *"If the input graph is a tree or an unconnected forest with no cycles, no cross-edge will ever be triggered. The answer remains our sentinel value, so we must explicitly return `-1`."*
2. **The Immediate Parent Edge Trap (Trivial 2-Node Bounce-Back)**:
   - *Verbal Script*: *"Because the graph is undirected, every edge between $u$ and $v$ exists bidirectionally. When traversing from $u$, neighbor $v = \text{parent}[u]$ is already marked visited. We MUST skip `neighbour == parent[curr_node]`, otherwise every single edge would be falsely reported as a cycle of length 2!"*
3. **Disconnected Components**:
   - *Verbal Script*: *"The graph may consist of several disconnected components. By iterating our outer loop through every vertex $1 \dots V$ and launching an independent BFS, we automatically explore every component without needing manual component coloring."*
4. **Odd vs. Even Length Cycles**:
   - *Verbal Script*: *"A cycle can be odd or even. In a BFS tree:
     - An **odd cycle** occurs when the cross-edge connects two vertices at the **same level** ($\text{dist}[u] == \text{dist}[v]$), giving length $2d + 1$.
     - An **even cycle** occurs when the cross-edge connects vertices on **adjacent levels** ($\text{dist}[v] == \text{dist}[u] + 1$ or vice versa), giving length $2d + 2$. BFS handles both seamlessly."*
5. **No Self-Loops or Multi-Edges (Simple Graph Assumption)**:
   - *Verbal Script*: *"In standard interview problems, the graph is simple. If parallel edges exist between $u$ and $v$, they form a 2-cycle. If self-loops exist on $u$, they form a 1-cycle. If the problem specifies a simple graph, the minimum possible cycle length is 3 (a triangle)."*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: Is `dist[curr] + dist[neighbour] + 1` always exact?
* 🗣️ **Interviewer**: *"Walk me through the geometry of that formula. Why is it guaranteed to be a cycle, and why doesn't it double-count edges?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Not always. The two tree paths can share a stem, which the formula counts twice. Their connecting non-tree edge still creates a real cycle, so the candidate cannot be below the graph's girth. For a root on a shortest cycle of length g, distances are no longer than the shorter cycle arcs; some non-tree cycle edge then gives a candidate at most g. Those bounds prove the global minimum is exact. I do not need every per-root candidate to describe a simple cycle through its root."*

### Dialogue 2: What happens if the root $s$ is NOT on the cycle?
* 🗣️ **Interviewer**: *"What if the cycle is a triangle $\{A, B, C\}$, but we started our BFS at an external node $s$ connected to $A$ via a long chain of 10 edges?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Great observation! If BFS starts at $s$, the wavefront travels 10 steps to reach $A$, then explores $B$ and $C$. When the cross-edge between $B$ and $C$ is encountered, our formula would compute $\text{dist}[B] + \text{dist}[C] + 1 = 11 + 11 + 1 = 23$. That overestimates the true triangle length (3) because it includes the stem $s \to A$ twice!*
* *However, because our outer loop runs BFS starting from **every single vertex** in the graph, we will eventually run a BFS starting directly at node $A$ (or $B$, or $C$). At that iteration, the stem length is 0, and our BFS will compute $1 + 1 + 1 = 3$! Because we take the global `min` across all root runs, the inflated estimate from $s$ is harmlessly discarded."*

### Dialogue 3: Can we stop the BFS early once a cycle is detected?
* 🗣️ **Interviewer**: *"In your code, the BFS continues even after finding a cycle. Can we break early to optimize runtime?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Returning at the first collision is unsafe: the visual example offers candidate 4 and then candidate 3 in the same vertex's adjacency scan. The saved code keeps taking the minimum and finishes the queue.*
* *For a separate optimization, when popping distance d, every adjacent reachable vertex has distance at least d-1. Thus 2*d is a conservative lower bound on any candidate from this and later pops. If a known best answer satisfies `2*d >= best`, remaining work cannot improve it. The former floor threshold was unsafe: with best=4 and d=1, a same-level edge can still offer 3. No such pruning is implemented here, and I would not promise a speedup without measurements."*

### Dialogue 4: How does this compare to finding the shortest cycle in a Directed Graph?
* 🗣️ **Interviewer**: *"How would your approach change if the graph were directed instead of undirected?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"In a directed graph, finding the shortest cycle through vertex $s$ is actually simpler conceptually! We run a standard BFS starting at $s$, and our goal is to find the shortest directed path that leads back to $s$.*
* *One clean directed variant runs ordinary BFS with s marked visited, then checks incoming edges v → s from reachable v and minimizes `dist[v] + 1`. These are return paths with the correct direction. The undirected parent-guard formula cannot simply be reused for directed graphs."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Reconstructing the Actual Shortest Cycle (Vertex Sequence)**:
  * *Interviewer Twist*: *"Don't just return the integer length. Return the exact ordered list of vertices forming the cycle (e.g., `[2, 5, 8]`)."*
  * *Solution*: When the optimal cross-edge $(u, v)$ is found during BFS from root $s$, backtrack using the `parent` array:
    1. Collect path $1$: $u \to \text{parent}[u] \to \dots \to s$.
    2. Collect path $2$: $v \to \text{parent}[v] \to \dots \to s$.
    3. Find the paths' last shared ancestor, discard the common stem, join their disjoint portions, and close with edge u—v. Save the winning root's parent data before the next call replaces it. Simply concatenating both full root paths can repeat the stem.

* 🎯 **Curveball 2: Weighted Graph Girth (Shortest Weighted Cycle)**:
  * *Interviewer Twist*: *"Now each edge has a positive real/integer weight $w(u, v) > 0$. Find the cycle with the minimum sum of edge weights."*
  * *Solution*: BFS no longer guarantees shortest paths. Instead:
    - **Approach A (Edge-Removal Dijkstra, not implemented)**: Remove one identified edge u—v and run Dijkstra between its endpoints; add that edge's weight to the remaining-path distance. A binary-heap implementation gives O(E(V + E) log V) time across the searches.
    - **Approach B (Floyd-Warshall modification, not implemented)**: For a simple undirected graph, before relaxing through k, test distinct i < j < k using the prior distances and original edges i—k and k—j. Checking before the k relaxation prevents the path from already containing k. This costs O(V³) time and O(V²) space.

* 🎯 **Curveball 3: Scaling to Large Sparse Graphs ($V = 10^5, E = 10^5$)**:
  * *Interviewer Twist*: *"What if $V = 10^5$ and running $V$ BFS passes takes $\approx 10^{10}$ operations and TLEs? How can we optimize?"*
  * *Discussion*: A proven girth bound can justify a depth limit; a current best answer can justify candidate-bound pruning. Peeling degree-0/1 vertices preserves all cycles, while searching smaller components reduces traversal work. These changes are not implemented and do not guarantee a fast solution for every large graph. Switching to edge-removal searches costs O(E(V + E)) in general; it is an alternative, not a universal speedup.

---

## 6. Alternative Solutions & Trade-off Matrix

### BFS Layer-Collision Snippet (Illustrative, Not the Saved Signature)

```cpp
using namespace std;

int get_min_cycle(int start_node, int n, const vector<vector<int>>& adjL) {
    queue<int> q;
    vector<int> dist(n + 1, 0), parent(n + 1, -1);
    vector<bool> visited(n + 1, false);
    int min_cycle = 1e9; // Safe infinity sentinel

    q.push(start_node);
    visited[start_node] = true;

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        for (int nbr : adjL[curr]) {
            if (!visited[nbr]) {
                visited[nbr] = true;
                dist[nbr] = dist[curr] + 1;
                parent[nbr] = curr;
                q.push(nbr);
            } else if (nbr != parent[curr]) {
                // Cross-edge collision between two BFS branches
                min_cycle = min(min_cycle, dist[curr] + dist[nbr] + 1);
            }
        }
    }
    return min_cycle;
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Return the first DFS cycle (not implemented)** | O(V + E) | O(V) | Low | Correct for finding some cycle, insufficient for minimum length. |
| **Floyd-Warshall girth modification (not implemented)** | O(V³) | O(V²) | Moderate | Consider for small dense graphs; ordinary APSP alone is not a girth algorithm. |
| **BFS from every root (current code)** | O(V(V + E)) | O(V), excluding graph | Moderate | A straightforward exact method under the stated graph and sentinel assumptions; assess V and E together. |
| **Edge-removal BFS (not implemented)** | O(E(V + E)) | O(V), excluding graph | Moderate | Makes a cycle into an endpoint-to-endpoint path; choose based on edge count and reconstruction needs. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Arbitrary Sentinel Value Underflow / Collision**:
   * *Bug*: In the raw implementation, `int cycle_length = 2510;` is used because the problem had $N \le 2500$.
   * *Consequence*: The sentinel is safe for finite cycle lengths below 2510. A single cycle of length 2510 or more can be reported as -1; merely having an acyclic component does not cause a false positive. A future general implementation should use a bound safely above every possible answer. The saved code is unchanged.
2. **Missing Parent Guard (`nbr != parent[curr]`)**:
   * *Bug*: Forgetting to verify `nbr != parent[curr]` in the visited branch.
   * *Consequence*: The reverse adjacency entry reuses the same edge, offering a fake candidate `d + (d - 1) + 1 = 2*d`. At a child of the root this is 2, so even a tree would be reported as cyclic.
3. **Queue Push vs. Pop Visited Marking**:
   * *Bug*: Marking `visited[node] = true` when popping from the queue instead of when pushing.
   * *Consequence*: Multiple neighbors can enqueue the same vertex before its first pop, producing redundant work and possibly overwriting its parent or distance. The exact behavior depends on the pop-time guards. The saved code avoids this by marking at enqueue time.
4. **Leaf Nodes Slowing Down Execution**:
   * *Bug*: Running full BFS from degree-0 or degree-1 vertices.
   * *Consequence*: Such roots cannot lie on a simple cycle. They may still reach cycles and produce inflated candidates. Skipping those roots or peeling leaves can save work, but neither is implemented and there is no measured speedup here.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **Graph Representation**: Building the adjacency list takes $\mathcal{O}(V + E)$ time.
  * **BFS per Root**: Initializes three full-length V+1 vectors, visits each reachable vertex once, and scans both adjacency entries of each reachable edge. A call is O(V + E), including initialization; [BFS's shortest-distance and traversal properties](https://cp-algorithms.com/graph/breadth-first-search.html) justify this part of the approach.
  * **All-Pairs BFS Loop**: We launch exactly $V$ BFS runs (one rooted at each vertex $1 \dots V$).
  * **Total Time**: $\mathcal{O}(V \cdot (V + E))$.
  * **Concrete Work Count**: On the guide's connected five-vertex, five-edge graph, all roots together perform 25 queue pops and 50 adjacency-entry checks, plus vector initialization. No wall-clock benchmark was measured. Dense inputs can make the O(V(V + E)) bound much larger than sparse inputs with the same V.

* **Space Complexity**:
  * **Adjacency List**: Stores $V$ vertex vectors with $2E$ total directed entries: $\mathcal{O}(V + E)$ memory.
  * **Auxiliary BFS Buffers**: The `dist`, `parent`, and `visited` arrays each require size $V + 1$ ($\approx 3 \times 2500 \times 8\text{ bytes} \approx 60\text{ KB}$).
  * **Queue**: The FIFO queue holds at most $V$ integers at any moment ($\approx 20\text{ KB}$).
  * **Total Auxiliary Space**: O(V) excluding adjacency storage; O(V + E) including it. Calls run sequentially and release their local buffers, so there is no stored V-by-V distance table. Payload estimates above exclude allocator and container overhead; no measured total-memory claim is made.
