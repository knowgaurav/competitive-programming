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

| Implemented approach | Code reference | Time / auxiliary space | Mental complexity |
| :--- | :--- | :--- | :--- |
| `All-Pairs BFS (Cross-Edge Level Collision)` | [solution.cpp](./solution.cpp) | $\mathcal{O}(V(V + E))$ / $\mathcal{O}(V + E)$ | Moderate — BFS tree layer collision, parent guard, and distance summation |

The complete implementation is in [solution.cpp](./solution.cpp). This graph girth problem frequently appears in tier-1 Big Tech algorithmic interviews under production aliases such as *"Smallest Deadlock Loop in Distributed Dependency Graphs"*, *"Tightest Mutual Referral Ring"*, *"Minimum Packet Recirculation Loop"*, and *"Autonomous Robot Route Choke Detection"*.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"To find the shortest cycle (girth) in an unweighted undirected graph, DFS fails because back-edges can detect arbitrarily large cycles rather than the minimum one. Instead, we run a Breadth-First Search (BFS) rooted at every vertex $1 \dots V$. Because BFS expands level by level, when we encounter an edge $(u, v)$ to an already visited node $v$ that is NOT the direct parent of $u$, the two BFS tree branches have collided to form the shortest cycle passing through the current root. The cycle length is exactly $\text{dist}[u] + \text{dist}[v] + 1$. Taking the minimum over all vertices yields the global girth in $\mathcal{O}(V(V + E))$ time and linear $\mathcal{O}(V + E)$ auxiliary space."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an unweighted, undirected graph $G = (V, E)$ with $V$ vertices and $M$ edges, find the length of the shortest cycle in the entire graph (known in graph theory as the **girth** of the graph). If the graph contains no cycles (i.e., it is a forest or a tree), return `-1`.

* **The Interviewer's Trap (Why DFS Fails to Find the SHORTEST Cycle)**:
  * 🗣️ **Interviewer**: *"You mentioned cycle detection. We usually detect cycles using DFS and back-edges. Can't we just run a single DFS, record the cycle when we hit a back-edge, and return its length?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That is a trap that knocks out many candidates! A DFS traversal explores as deeply as possible before backtracking. If node $1$ has a triangle $1 - 2 - 3 - 1$ (cycle of length 3), but DFS dives deep through a long alternate loop $1 - 4 - 5 - 6 - \dots - 100 - 1$, DFS will identify the back-edge for the giant cycle of length 100 first!*
  * *DFS provides zero guarantee on shortest path distances in unweighted graphs. To guarantee finding the shortest path or shortest loop, BFS is mathematically required because BFS expands outwards in concentric rings of uniform edge distance $\mathcal{O}(1), \mathcal{O}(2), \dots$."*

* **The Core Mental Leap (BFS Tree Cross-Edge Collisions)**:
  * **Invariant 1: Concentric Wavefronts**:
    When running a BFS from a root source vertex $s$, `dist[node]` represents the strictly shortest path length from $s$ to `node`.
  * **Invariant 2: Cycle Formation via Cross-Edges**:
    Suppose vertex $u$ is currently being expanded and looks at an adjacent neighbor $v$:
    1. If $v$ is unvisited: we set $\text{dist}[v] = \text{dist}[u] + 1$ and record $u$ as $v$'s parent in the BFS tree.
    2. If $v$ is already visited AND $v \neq \text{parent}[u]$: we have discovered an alternate path from the root $s$ to $v$ that does not simply retrace the edge $(parent[u], u)$!
  * **Invariant 3: The Shortest Cycle Formula**:
    The path from root $s$ to $u$ has length $\text{dist}[u]$. The path from root $s$ to $v$ has length $\text{dist}[v]$. The cross-edge between $u$ and $v$ adds $1$. Thus, the total cycle length formed through root $s$ is:
    $$\text{Cycle Length} = \text{dist}[u] + \text{dist}[v] + 1$$
  * **Invariant 4: Why All-Pairs BFS is Necessary**:
    If we only ran BFS from one arbitrary vertex $s$, and the shortest cycle in the graph lived far away in another connected component, or did not pass through $s$, our formula would measure paths from $s$ to the cycle and back, overcounting the cycle length. By initiating an independent BFS from *every* vertex $i \in [1 \dots V]$, we are guaranteed that when $i$ is chosen as a node residing on the true shortest cycle, the collision directly measures the exact girth!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Deadlocked Distributed Locks & Microservice Call Loops)**:
  > *"Our distributed ride-dispatch microservices acquire mutual locks on spatial geospatial shards. If microservice $A$ waits on $B$, which waits on $C$, which waits on $A$, a cyclic distributed deadlock occurs. To implement an automated dead-letter monitor, find the tightest (shortest) dependency loop among active locks so engineers can break the cycle with minimal transaction rollback cost."*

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

### Dialogue 1: Why does `dist[curr] + dist[neighbour] + 1` give the exact cycle length?
* 🗣️ **Interviewer**: *"Walk me through the geometry of that formula. Why is it guaranteed to be a cycle, and why doesn't it double-count edges?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Think of the BFS tree rooted at $s$. There is a unique tree path from $s$ to $curr$, and a unique tree path from $s$ to $neighbour$.*
* *Because $curr$ and $neighbour$ are connected by a direct edge, joining those two paths creates a closed walk. When $s$ lies on the shortest cycle itself, the path from $s$ to $curr$ and the path from $s$ to $neighbour$ diverge immediately at $s$ (they don't share any intermediate vertices). Therefore, the cycle consists of:*
  $$\text{length}(s \to curr) + \text{length}(s \to neighbour) + \text{edge}(curr, neighbour) = \text{dist}[curr] + \text{dist}[neighbour] + 1$$
* *Because neither path can be shortened (BFS guarantees shortest paths from $s$), this cycle is minimal for that root."*

### Dialogue 2: What happens if the root $s$ is NOT on the cycle?
* 🗣️ **Interviewer**: *"What if the cycle is a triangle $\{A, B, C\}$, but we started our BFS at an external node $s$ connected to $A$ via a long chain of 10 edges?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Great observation! If BFS starts at $s$, the wavefront travels 10 steps to reach $A$, then explores $B$ and $C$. When the cross-edge between $B$ and $C$ is encountered, our formula would compute $\text{dist}[B] + \text{dist}[C] + 1 = 11 + 11 + 1 = 23$. That overestimates the true triangle length (3) because it includes the stem $s \to A$ twice!*
* *However, because our outer loop runs BFS starting from **every single vertex** in the graph, we will eventually run a BFS starting directly at node $A$ (or $B$, or $C$). At that iteration, the stem length is 0, and our BFS will compute $1 + 1 + 1 = 3$! Because we take the global `min` across all root runs, the inflated estimate from $s$ is harmlessly discarded."*

### Dialogue 3: Can we stop the BFS early once a cycle is detected?
* 🗣️ **Interviewer**: *"In your code, the BFS continues even after finding a cycle. Can we break early to optimize runtime?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"We can prune early, but we must be careful! When a cross-edge is discovered at layer $d$, it proves there is a cycle of length $2d + 1$ (if $\text{dist}[u] = \text{dist}[v]$) or $2d + 2$ (if $\text{dist}[v] = d+1$).*
* *Could there be an even shorter cycle found later in the same BFS? No, because any subsequent nodes popped from the queue will have distance $\ge d$, so any future cycle will have length $\ge 2d + 1$. However, another cross-edge at the current level could give an odd cycle ($2d + 1$) instead of an adjacent-level even cycle ($2d + 2$).*
* *Furthermore, once our current BFS exploration depth $d$ reaches $\lfloor (\text{res} - 1) / 2 \rfloor$, any new cycle discovered from this root would have length $\ge 2d + 1 \ge \text{res}$, meaning it could never beat our best global answer so far! We can terminate that BFS immediately. This provides a massive practical speedup on dense or clustered graphs."*

### Dialogue 4: How does this compare to finding the shortest cycle in a Directed Graph?
* 🗣️ **Interviewer**: *"How would your approach change if the graph were directed instead of undirected?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"In a directed graph, finding the shortest cycle through vertex $s$ is actually simpler conceptually! We run a standard BFS starting at $s$, and our goal is to find the shortest directed path that leads back to $s$.*
* *We initialize $\text{dist}[s] = 0$, but do not mark $s$ visited initially, or we initialize the queue with all outgoing neighbors of $s$ with distance 1. The first time the BFS reaches $s$ again, $\text{dist}[s]$ is the shortest cycle containing $s$. The undirected case is trickier specifically because edges are two-way, requiring parent-tracking to distinguish between a genuine cycle and an immediate backtrack."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Reconstructing the Actual Shortest Cycle (Vertex Sequence)**:
  * *Interviewer Twist*: *"Don't just return the integer length. Return the exact ordered list of vertices forming the cycle (e.g., `[2, 5, 8]`)."*
  * *Solution*: When the optimal cross-edge $(u, v)$ is found during BFS from root $s$, backtrack using the `parent` array:
    1. Collect path $1$: $u \to \text{parent}[u] \to \dots \to s$.
    2. Collect path $2$: $v \to \text{parent}[v] \to \dots \to s$.
    3. Reverse path 1, concatenate $v$, and follow path 2 back to $s$ to produce the complete simple cycle.

* 🎯 **Curveball 2: Weighted Graph Girth (Shortest Weighted Cycle)**:
  * *Interviewer Twist*: *"Now each edge has a positive real/integer weight $w(u, v) > 0$. Find the cycle with the minimum sum of edge weights."*
  * *Solution*: BFS no longer guarantees shortest paths. Instead:
    - **Approach A (Edge-Removal Dijkstra)**: For each edge $e = (u, v)$ with weight $w$, temporarily remove $e$ from the graph. Run Dijkstra's algorithm to find the shortest path between $u$ and $v$. The cycle weight is $\text{dist}(u, v) + w(u, v)$. Total time: $\mathcal{O}(E(E + V \log V))$.
    - **Approach B (Floyd-Warshall modification)**: In $\mathcal{O}(V^3)$, during the outer loop $k$ of Floyd-Warshall, compute $\min_{i < k, j < k} (d[i][j] + w[i][k] + w[k][j])$.

* 🎯 **Curveball 3: Scaling to Large Sparse Graphs ($V = 10^5, E = 10^5$)**:
  * *Interviewer Twist*: *"What if $V = 10^5$ and running $V$ BFS passes takes $\approx 10^{10}$ operations and TLEs? How can we optimize?"*
  * *Solution*: Use **Bidirectional / Depth-Bounded BFS**. If the problem guarantees that the shortest cycle is small (e.g., girth $\le 6$), we only run BFS up to depth $3$. Any BFS tree exceeding depth 3 is pruned. Alternatively, run BFS on the edge-dual: iterating over edges rather than vertices, or removing degree-0 and degree-1 vertices recursively (topological peeling) since leaves can never be part of any cycle!

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach Snippet: BFS Layer Collision (C++ Style, No `std::`)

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
| **DFS Back-Edge Traversal** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ | Low | **Fails**. Only finds *an* arbitrary cycle, not the *shortest* cycle. Use only to point out why it is flawed. |
| **Floyd-Warshall (APSP)** | $\mathcal{O}(V^3)$ | $\mathcal{O}(V^2)$ | Low (3 nested loops) | Good for small dense graphs ($V \le 400$). TLEs on $V \ge 1000$. |
| **All-Pairs BFS (Current Code)** | $\mathcal{O}(V(V + E))$ | $\mathcal{O}(V + E)$ | Moderate (BFS tree invariants) | **The Gold Standard**. Optimal for unweighted graphs with $V \le 2500$. Standard FAANG expected answer. |
| **Edge-Removal BFS** | $\mathcal{O}(E(V + E))$ | $\mathcal{O}(V + E)$ | Moderate (Remove edge, BFS end-to-end) | Ideal when $E \ll V$ (very sparse graphs) or when extending to weighted edges with Dijkstra. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Arbitrary Sentinel Value Underflow / Collision**:
   * *Bug*: In the raw implementation, `int cycle_length = 2510;` is used because the problem had $N \le 2500$.
   * *Consequence*: If testing on testcases where $N > 2500$, or if the graph has an acyclic component, hardcoded magic numbers lead to subtle bugs or false positives. Always use a clear sentinel like `INF = 1e9` or `1e18` and define it explicitly.
2. **Missing Parent Guard (`nbr != parent[curr]`)**:
   * *Bug*: Forgetting to verify `nbr != parent[curr]` in the visited branch.
   * *Consequence*: In an undirected graph, every edge $(u, v)$ is symmetric. Without checking the parent, $curr$ will immediately see its parent as visited and compute $\text{dist}[curr] + \text{dist}[parent] + 1 = d + (d - 1) + 1 = 2d$, falsely claiming a 2-cycle on every single edge!
3. **Queue Push vs. Pop Visited Marking**:
   * *Bug*: Marking `visited[node] = true` when popping from the queue instead of when pushing.
   * *Consequence*: Multiple adjacent nodes can push the same unvisited neighbor into the queue multiple times in the same level, causing exponential queue blowup, redundant work, and corrupting the `dist` array. Always mark visited at the moment of `q.push()`.
4. **Leaf Nodes Slowing Down Execution**:
   * *Bug*: Running full BFS from degree-0 or degree-1 vertices.
   * *Consequence*: A vertex with degree 0 or degree 1 can never be part of any simple cycle! While running BFS from them is technically correct (it simply finds no cross-edges or finds cycles deeper in the component), skipping nodes with degree $< 2$ or pruning leaves with Kahn's algorithm is an easy 2x speedup to mention to the interviewer.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **Graph Representation**: Building the adjacency list takes $\mathcal{O}(V + E)$ time.
  * **BFS Traversal per Root**: Each BFS visits each reachable vertex at most once and inspects each incident edge at most twice. Thus, each single BFS runs in $\mathcal{O}(V + E)$ time.
  * **All-Pairs BFS Loop**: We launch exactly $V$ BFS runs (one rooted at each vertex $1 \dots V$).
  * **Total Time**: $\mathcal{O}(V \cdot (V + E))$.
  * **Practical Benchmark**: For $V = 2500$ and $E = 2500$ (typical Big Tech constraints), total operations are $\approx 2500 \times 5000 \approx 1.25 \times 10^7$ operations. In C++, this completes in $\approx 35\text{ ms}$, comfortably within standard 1.0–2.0 second runtime limits.

* **Space Complexity**:
  * **Adjacency List**: Stores $V$ vertex vectors with $2E$ total directed entries: $\mathcal{O}(V + E)$ memory.
  * **Auxiliary BFS Buffers**: The `dist`, `parent`, and `visited` arrays each require size $V + 1$ ($\approx 3 \times 2500 \times 8\text{ bytes} \approx 60\text{ KB}$).
  * **Queue**: The FIFO queue holds at most $V$ integers at any moment ($\approx 20\text{ KB}$).
  * **Total Auxiliary Space**: $\mathcal{O}(V + E)$, consuming less than $2\text{ MB}$ of memory in production, well within the standard 256MB limit.
