---
title: "Articulation Points and Cut Vertices in Undirected Graphs"
aliases:
  - "Articulation Points"
  - "Cut Vertices"
  - "Critical Network Nodes"
  - "Tarjan Cut Vertex Algorithm"
type: problem
topic: graphs
patterns:
  - articulation_points
  - dfs_tree
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/articulation_points
  - dsa/pattern/dfs_tree
note_read_min: 12
first_learn_min: 60
recall_min: 15
solve_min: 30
estimate_basis: "Tarjan DFS tree classification, tin/low discovery tracking, root vs non-root condition, and component split counting"
status: unassessed
last_reviewed:
next_review:
---

# Articulation Points and Cut Vertices in Undirected Graphs — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Articulation points](../../Patterns/articulation_points.md)

**Study budget (mentor estimate):** learn 60 min · recall 15 min · timed re-solve 30 min. **This file:** about 12 min to read, included in learning.

| Guide for the saved implementation | Source | Time / auxiliary space, excluding adjacency storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [Tarjan DFS: discovery times, escape routes, and root rule](./tarjan_dfs.md) | [solution.cpp — dfs](./solution.cpp) | O(V + E) / O(V) for detection and `extras` | 20 min |
| [Component impact: subtree sizes, fragments, and product limits](./component_impact.md) | [solution.cpp — subtreefinder and solve](./solution.cpp) | Passes: O(V + E) / O(V); product work adds repeated AP-neighbor scans | 18 min, optional extension |

> **Implementation reality:** The saved DFS identifies the cut-vertex set, but `AP.back()` can allow repeated output. `extras[u]` counts surviving fragments **inside u's original component**; the global deletion count is `totalCompo - 1 + extras[u]`. The product driver is valid on connected trees but can give wrong results on cyclic or disconnected graphs. Its first subtree pass starts only at vertex 1. The guides trace these limitations without changing the source.

The complete implementation and component-impact driver are in [solution.cpp](./solution.cpp). Use the company storylines below as hypothetical interview practice for critical intersections, communication relays, or transfer stations; they are not verified production examples. The first-learning budget covers the core detection path and one implementation attempt. Treat deeper product accounting as an optional extension.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"An articulation point is any vertex whose removal strictly increases the number of connected components in an undirected graph. Instead of a brute-force $\mathcal{O}(V(V + E))$ vertex-removal search, we construct a DFS spanning tree in linear $\mathcal{O}(V + E)$ time using Tarjan's algorithm. By tracking each node's discovery time `tin[u]` and the lowest discovery time reachable via at most one back-edge `low[u]`, a non-root vertex $u$ is an articulation point if it has any child $v$ where `low[v] >= tin[u]` (meaning $v$'s subtree cannot bypass $u$ to reach an ancestor). For the DFS tree root, it is an articulation point if and only if it has two or more independent children in the DFS tree."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an undirected graph $G = (V, E)$, find all vertices whose deletion (along with all incident edges) disconnects an existing connected component into two or more separate components. These vertices are known as **Articulation Points** or **Cut Vertices**. Furthermore, quantify the impact: how many disconnected fragments are formed upon deleting each vertex, and what is the product of their sizes?

* **The Interviewer's Trap (Why Repeated Deletion Costs More)**:
  * 🗣️ **Interviewer**: *"Can't we just iterate through every vertex $1 \dots V$, temporarily remove it, and run a standard BFS/DFS on the remaining graph to count the components?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That is a correct baseline, but it repeats an O(V + E) search for each of V deletions. For V = 100,000 and E = 200,000, the V(V + E) scale is about 30 billion units of traversal work. A single DFS reuses the structure instead. I would choose from the actual constraints rather than promise a particular runtime.*
  * *The fundamental flaw is throwing away all structural work and starting from scratch for every vertex. In a single DFS traversal, the traversal tree already encodes all reachability bypasses. If node $u$'s child $v$ can loop back to an ancestor of $u$, removing $u$ won't strand $v$. If $v$ cannot loop back above $u$, removing $u$ isolates $v$. We can track all of this simultaneously in a single linear pass!"*

* **The Core Mental Leap (DFS Tree Edge Classification & Low-Link Invariants)**:
  * **Invariant 1: No Cross-Edges in Undirected DFS Trees**:
    In an undirected graph, any edge is either a **Tree Edge** (part of the DFS spanning forest) or a **Back Edge** (connecting a descendant to an ancestor in the same DFS path). There are *never* cross-edges between separate sibling branches. If there were an edge between sibling subtrees $A$ and $B$, whichever subtree the DFS entered first would have traversed that edge immediately, turning it into a tree edge or ancestor back-edge!
  * **Invariant 2: Discovery Time `tin[u]` and Low-Link `low[u]`**:
    * `tin[u]`: The integer timestamp when vertex $u$ is first entered by DFS.
    * `low[u]`: The minimum `tin` reachable from $u$'s subtree by traversing zero or more tree edges followed by **at most one back-edge**.
  * **Invariant 3: Non-Root Articulation Condition (`low[v] >= tin[u]`)**:
    For a non-root vertex $u$ and its DFS child $v$:
    * If `low[v] < tin[u]`: Subtree $v$ has a back-edge sneaking around $u$ to a strictly earlier ancestor of $u$. Deleting $u$ does *not* disconnect $v$.
    * If `low[v] >= tin[u]`: Subtree $v$ cannot reach anything earlier than $u$. Any path from $v$ to the rest of the graph must pass through $u$. Therefore, deleting $u$ completely traps subtree $v$!
  * **Invariant 4: The Root Vertex Exception (`children >= 2`)**:
    Each DFS root has the earliest timestamp in its own component. The first root gets 0 in this source; later roots get larger timestamps because the timer continues across components. Every child v still satisfies `low[v] >= tin[root]`, because there is no ancestor above that root. Instead, the root is an articulation point if and only if it has **2 or more independent children** in the DFS tree. If it only has 1 child, the other vertices of its component remain connected without the root.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Critical City Transit Intersections & Arterial Bridges)**:
  > *"In an urban road network, certain roundabouts, intersections, or bridge interchanges act as choke points between neighborhoods. If an accident shuts down an intersection, does it fragment the metropolitan zone into isolated islands where drivers cannot reach emergency centers? Identify all single points of failure in the road grid."*

* 🏢 **Meta (Datacenter Fabric & Gossip Protocol Partitions)**:
  > *"Servers in a regional datacenter communicate via an ad-hoc peer-to-peer gossip protocol over bidirectional links. If a server rack controller or top-of-rack switch crashes, does it split the cluster into disconnected gossip rings that cause split-brain consensus failures? Return all critical controller nodes."*

* 🔍 **Google (Autonomous Swarm Communication & Critical Relay Drones)**:
  > *"A fleet of exploration drones forms a dynamic mesh network using peer-to-peer radio. Some drones act as critical bridgeheads between sub-swarms. Which relay drones, if their battery depletes, will partition the swarm into non-communicating sub-fleets?"*

* 📦 **Amazon (Warehouse Fulfillment Bottlenecks & Sortation Nodes)**:
  > *"In a multi-tier fulfillment network, robotic transport bins navigate bidirectional conveyor spurs. Some central divergence stations connect multiple packaging zones. Identify every sortation hub whose mechanical failure isolates fulfillment sub-zones, and calculate how many isolated sub-clusters it creates (`extras`)."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **The DFS Root Node Exception**:
   - *Verbal Script*: *"I must treat the root of the DFS tree as a special case. For the root, `low[child] >= tin[root]` is always true, but the root is only an articulation point if it has 2 or more distinct children in the DFS tree. A root with 1 child is just an endpoint of the spanning tree."*
2. **Disconnected Forest (Multiple Connected Components)**:
   - *Verbal Script*: *"The graph might not be connected initially. We must loop through all vertices $1 \dots V$ and initiate a DFS for every unvisited node, incrementing our component count and running the Tarjan logic independently for each tree."*
3. **Graph Leaves (Vertices of Degree 1)**:
   - *Verbal Script*: *"A leaf vertex is NEVER an articulation point. Removing a leaf reduces the size of its component by 1, but never splits the remaining vertices into separate components."*
4. **Duplicate Articulation Point Reporting**:
   - *Verbal Script*: *"Several children can prove the same vertex is a cut vertex. I would use a per-vertex marker for unique reporting. The saved `AP.back()` guard only removes adjacent repeats: a descendant report can intervene. The worked example prints `4 2 6 2`."*
5. **Cycle Back-Edge vs Parent Edge**:
   - *Verbal Script*: *"Because the graph is undirected, every edge $(u, v)$ also appears as $(v, u)$. When exploring neighbors from $u$, we must explicitly skip the direct parent edge `if (v == par) continue;`, otherwise every tree edge would be misclassified as a trivial back-edge!"*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: Why `min(low[u], tin[v])` instead of `min(low[u], low[v])` for back-edges?
* 🗣️ **Interviewer**: *"In your back-edge check when `vis[v] == 1`, you wrote `low[node] = min(low[node], tin[v])`. Why didn't you write `min(low[node], low[v])` like you did for tree edges?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"This is one of the most famous traps in graph theory! By definition, `low[node]` is the lowest discovery time reachable using zero or more tree edges followed by **at most ONE back-edge**.*
* *If we used `low[v]` for an ancestor back-edge, we would be assuming we could take our back-edge to $v$ and then ride $v$'s back-edge even further up. But in an undirected graph, that path would have to pass through $v$! If $v$ itself were an articulation point, we would falsely believe our current node could jump over $v$ to an earlier ancestor, disguising the fact that deleting $v$ actually isolates our subtree.*
* *Therefore, back-edges only contribute their direct discovery timestamp `tin[v]`, while tree edges propagate `low[v]`."*

### Dialogue 2: Why are there NO cross-edges in an undirected DFS tree?
* 🗣️ **Interviewer**: *"Could there be an edge between two unrelated branches of our DFS tree that helps a child bypass its parent?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"No, that is mathematically impossible in an undirected graph. Suppose there were an edge between node $A$ in branch 1 and node $B$ in branch 2. Without loss of generality, DFS must visit either $A$ or $B$ first.*
* *If DFS visits $A$ first, before exploring branch 2, it inspects all incident edges of $A$. Because the edge is undirected, DFS would immediately see the edge to $B$ and explore $B$ as a descendant of $A$! Thus, $B$ becomes part of $A$'s subtree, turning that edge into a tree edge or ancestor back-edge. Cross-edges only exist in directed graphs."*

### Dialogue 3: What is the exact difference between Bridges and Articulation Points?
* 🗣️ **Interviewer**: *"How does the condition for Articulation Points compare to the condition for Bridges (Cut Edges)?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"For a tree edge $u \to v$:*
  * *It is a **Bridge** if and only if `low[v] > tin[u]`. The strict inequality means $v$ cannot even reach $u$ itself via a back-edge. Removing edge $(u, v)$ cuts the graph.*
  * *Vertex $u$ is an **Articulation Point** if `low[v] >= tin[u]`. The non-strict inequality allows $v$ to have a back-edge to $u$, but nothing higher than $u$. Removing vertex $u$ destroys $u$ and all incident edges, cutting off $v$ even if $v$ had a back-edge to $u$!*
  * *Note also that an endpoint of a bridge is an articulation point unless that endpoint has degree 1."*

### Dialogue 4: How does `extras[node]` compute the exact component count upon deletion?
* 🗣️ **Interviewer**: *"Explain your `extras` logic in the code. How does it track the number of new components?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"It counts surviving pieces within u's original connected component, not the global count or the increase. When a non-root vertex u is deleted, that component splits into:
  1. The parent-side piece, including any child branches that can bypass u (which contributes 1 component).
  2. For every DFS child $v$ of $u$, if `low[v] >= tin[u]`, that child's subtree cannot reach any ancestor above $u$. It gets isolated as its own independent component! We increment `extras[u]` for each such child.
  3. If u is the root (`par == 0`), there is no ancestor piece, so `extras[root] = child`. An isolated root has zero pieces. If the original graph has C components, the global count after deletion is `C - 1 + extras[u]`, and the increase is `extras[u] - 1`."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Finding Bridges (LeetCode 1192 — Critical Connections in a Network)**:
  * *Interviewer Twist*: *"Now instead of finding critical servers (nodes), find critical communication links (edges) whose failure cuts the network."*
  * *Solution*: Change the condition from `low[v] >= tin[u]` to strictly `low[v] > tin[u]`. If `low[v] > tin[u]`, edge $(u, v)$ is a bridge. Handle multi-edges carefully (a double edge between $u$ and $v$ means neither is a bridge).

* 🎯 **Curveball 2: Biconnected Components (BCC) & Block-Cut Tree Decomposition**:
  * *Interviewer Twist*: *"Compress the graph into a tree representation where nodes are either 2-vertex-connected subgraphs (blocks) or articulation points (cuts)."*
  * *Solution*: Maintain an edge stack during the DFS. Whenever a cut vertex condition `low[v] >= tin[u]` triggers, pop edges from the stack until $(u, v)$ is popped; those popped edges form a maximal biconnected component (Block). The Block-Cut Tree connects each block to its constituent cut vertices.

* 🎯 **Curveball 3: Product or Maximum Component Size upon Deletion (User's `prod` logic)**:
  * *Interviewer Twist*: *"If we remove a single node, what is the product of the sizes of the resulting disconnected components? (Or which node's removal minimizes the size of the largest remaining component?)"*
  * *Solution idea*: For the original component size S, multiply sizes of separated **DFS-child** subtrees where `low[v] >= tin[u]`. For a non-root, include the remaining size `S - 1 - sum(separated subtree sizes)`; for a root, use just its DFS-child pieces. The saved `prod` loop does not implement this general formula: it multiplies every non-parent neighbor's subtree and can count overlapping sets. For global products on disconnected input, also include untouched components. See [the concrete counterexamples](./component_impact.md).

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach Snippet: Tarjan's Single-Pass DFS

```cpp
using namespace std;

void dfs(int node, int par) {
    vis[node] = 1;
    tin[node] = low[node] = timer++;
    int children = 0;

    for (int to : g[node]) {
        if (to == par) continue; // Skip immediate parent edge
        if (vis[to]) {
            // Back-edge to an ancestor
            low[node] = min(low[node], tin[to]);
        } else {
            // Forward tree-edge
            dfs(to, node);
            low[node] = min(low[node], low[to]);

            // Non-root articulation condition
            if (low[to] >= tin[node] && par != 0) {
                is_articulation[node] = true;
            }
            children++;
        }
    }

    // Root articulation condition
    if (par == 0 && children > 1) {
        is_articulation[node] = true;
    }
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Naive Vertex Deletion + BFS/DFS (not implemented)** | $\mathcal{O}(V(V + E))$ | O(V), excluding input graph | Simple | A small-input baseline or verification oracle; check actual constraints. |
| **Tarjan DFS (`tin` + `low`)** | $\mathcal{O}(V + E)$ | O(V), excluding input graph | Moderate | Linear-time cut-vertex detection; unique reporting needs a per-vertex marker. |
| **Hopcroft-Tarjan Biconnectivity** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ | High (explicit edge stack) | When the follow-up asks for actual Biconnected Components (blocks) or 2-vertex-connected subgraphs. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Back-Edge `low` vs `tin` Mutation**:
   * *Bug*: Writing `low[node] = min(low[node], low[v])` inside the `if (vis[v])` branch.
   * *Consequence*: You erroneously assume you can leap across multiple back-edges. This masks genuine cut vertices! Always write `low[node] = min(low[node], tin[v])` for back-edges.
2. **Missing Parent Guard**:
   * *Bug*: Forgetting `if (v == par) continue;`.
   * *Consequence*: In an undirected graph, every edge $(par, node)$ appears in `g[node]`. Without this check, $node$ will immediately see $par$ as visited and set `low[node] = min(low[node], tin[par])`, ruining all `low` values.
3. **Evaluating Root with the Non-Root Formula**:
   * *Bug*: Applying `low[v] >= tin[node]` to the root.
   * *Consequence*: The root has the earliest timestamp in its component, so every child satisfies `low[v] >= tin[root]`. A root with one DFS child would be falsely declared an articulation point. An isolated root has no child to trigger the condition.
4. **Duplicate Entries in AP List**:
   * *Bug*: Calling `AP.push_back(node)` inside the child loop without checking if `node` was already added by a previous child branch.
   * *Consequence*: A non-root parent can be reported more than once, especially when descendants report their own cut vertices between parent reports. A boolean array `is_AP[node]` prevents this; `AP.back()` alone does not. A DFS root is handled once after its loop.
5. **Multiple Parallel Edges Between Same Vertices**:
   * *Bug*: Skipping parent by vertex ID when there are parallel edges between $u$ and $par$.
   * *Consequence*: If there are two edges between $u$ and $par$, one is a tree edge, and the second is a back-edge! For articulation points, parallel edges don't change vertex connectivity, but for bridge finding, you must track edge IDs or edge counts.

6. **Assuming the Product Driver Handles Every Undirected Graph**:
   * *Bug*: Treating every non-parent neighbor as a disjoint child component, and using only vertex 1's subtree sizes across a forest.
   * *Consequence*: The seven-vertex guide example computes `prod[2] = 12` instead of 6, and `prod[4] = 30` instead of 5. Other components have zero subtree sizes. Products may also overflow signed 64-bit arithmetic; no guard is implemented.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **Graph Construction**: $\mathcal{O}(V + E)$ to build the adjacency list.
  * **Subtree Size Pass**: O(V₁ + E₁), visiting only the component containing vertex 1 in the saved code.
  * **Tarjan DFS Pass**: $\mathcal{O}(V + E)$ single DFS traversal. Each vertex is visited once; each undirected edge is inspected exactly twice (once from each endpoint).
  * **Detection and `extras`**: O(V + E), including the loops over stored DFS children. The standard cut-vertex conditions and traversal bound are derived in [CP-Algorithms](https://cp-algorithms.com/graph/cutpoints.html).
  * **Complete saved driver**: Adds a scan of `g[u]` for each entry u in `AP`, including duplicate entries. The extra work is the sum of degrees over those entries and can be superlinear. A center with k length-two arms can incur Θ(k²) repeated scans on an O(k)-edge graph. No wall-clock benchmark was measured for these notes.

* **Space Complexity**:
  * **Adjacency List**: $\mathcal{O}(V + E)$ space.
  * **Auxiliary Arrays**: `tin`, `low`, `vis`, `parent`, `subtree`, `extras`, `prod` each take $\mathcal{O}(V)$ integer words.
  * **Call Stack**: In the worst-case degenerate graph (a linear chain of $V$ vertices), the DFS recursion call stack reaches depth $V$, requiring $\mathcal{O}(V)$ stack frames.
  * **Total Auxiliary Space**: O(V), excluding input adjacency storage; O(V + E) including it. All live `childnodes` vectors together store at most one entry per DFS tree edge. The file's integer macro makes these arrays 64-bit. A chain can exhaust the recursion stack; actual memory depends on compiler and container overhead, so no measured memory figure is claimed.
