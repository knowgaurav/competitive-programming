---
title: "Number of SCCs with In-degree Zero in Condensed Graph"
aliases:
  - "Number of SCCs with In-degree Zero"
  - "Source Components in Condensation Graph"
  - "Minimum Vertices to Reach All Nodes"
  - "Condensation Graph In-degree Zero"
type: problem
topic: graphs
patterns:
  - strongly_connected_components
  - graph_transposition
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/strongly_connected_components
  - dsa/pattern/graph_transposition
note_read_min: 10
first_learn_min: 50
recall_min: 10
solve_min: 25
estimate_basis: "SCC condensation DAG reduction, inter-component edge classification, in-degree tracking, and source component counting"
status: unassessed
last_reviewed:
next_review:
---

# Number of SCCs with In-degree Zero in Condensed Graph — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Strongly connected components](../../Patterns/strongly_connected_components.md) · [Graph transposition](../../Patterns/graph_transposition.md)

**Study budget (mentor estimate):** learn 50 min · recall 10 min · timed re-solve 25 min. **This file:** about 10 min to read, included in learning.

| Implemented approach | Code reference | Time / auxiliary space | Mental complexity |
| :--- | :--- | :--- | :--- |
| `Solution::countZeroIndegreeSCCs` (Kosaraju) | [solution.cpp](./solution.cpp) | $\mathcal{O}(V + E)$ / $\mathcal{O}(V + E)$ | Low — 2 DFS passes + linear edge scan |
| `OptimalApproaches::TarjanSolution` (Tarjan) | [solution.cpp](./solution.cpp) | $\mathcal{O}(V + E)$ / $\mathcal{O}(V)$ | Moderate — 1 DFS pass with low-link stack |

Both implementations and an 8-test unit verification driver are in [solution.cpp](./solution.cpp). This graph reduction pattern frequently appears in tier-1 Big Tech algorithmic interviews under real-world aliases such as *"Minimum Seed Nodes to Broadcast Network Alert"*, *"Dominoes Toppling Trigger Set"*, *"Mother Vertex Validation"*, and *"Distributed Build Pipeline Roots"*.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"If we collapse every Strongly Connected Component into a single super-node, the resulting condensation graph is strictly a Directed Acyclic Graph (DAG). In any finite DAG, every node is reachable from at least one source component with in-degree zero. We run Kosaraju's or Tarjan's algorithm to label each vertex with its component ID in $\mathcal{O}(V + E)$ time. Then, we iterate through all edges $(u, v)$: if $u$ and $v$ belong to different components, we mark component $C_v$ as having incoming edges. The number of components with zero incoming edges gives our exact answer in linear time and space."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  You are given a directed graph $G = (V, E)$. When you condense all mutually reachable vertices into their respective **Strongly Connected Components (SCCs)**, you produce a macro-graph $G_{cond}$ (called the condensation graph or kernel DAG). In $G_{cond}$, each node represents an entire SCC. A directed edge exists from $C_A$ to $C_B$ if there is at least one original edge $u \to v$ where $u \in C_A$ and $v \in C_B$ ($C_A \neq C_B$).
  
  Your goal is to count how many components in $G_{cond}$ have an **in-degree of 0** (i.e., components that have no incoming edges from any other component).

* **The Interviewer's Trap (Why Naive In-Degree Counting Fails Catastrophically)**:
  * 🗣️ **Interviewer**: *"Why don't we just count how many individual vertices in the original graph have an in-degree of 0?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"Because cycles swallow in-degrees! Consider two simple cycles: Cycle $A$ ($0 \to 1 \to 0$) and Cycle $B$ ($2 \to 3 \to 2$), connected by a bridge $1 \to 2$. In the original graph:*
    * *Node 0 has in-degree 1 (from 1).*
    * *Node 1 has in-degree 1 (from 0).*
    * *Node 2 has in-degree 2 (from 3 and from 1).*
    * *Node 3 has in-degree 1 (from 2).*
    * *Notice that **zero** vertices have in-degree 0 in the raw graph! A naive count says 0.*
    * *Yet Cycle $A$ receives zero external edges! Once you condense Cycle $A$ into super-node $C_A$ and Cycle $B$ into super-node $C_B$, the condensation graph is simply $C_A \to C_B$. Super-node $C_A$ has in-degree 0! The real answer is 1.*
    * *Looking at individual vertices completely blinds you to cycle structures. You must condense cycles first."*

* **The Core Mental Leap (The DAG Reachability Foundation)**:
  * **Invariant 1: The Condensation Graph is ALWAYS a DAG**:
    If $G_{cond}$ had any cycle, say $C_1 \to C_2 \to C_1$, all vertices across $C_1$ and $C_2$ would be mutually reachable and would have merged into a single larger SCC during decomposition. Thus, cycles can only exist *inside* SCCs, never *between* them.
  * **Invariant 2: Every Node in a Finite DAG is Reachable from a Source**:
    Because a finite DAG has no cycles, if you trace backwards along incoming edges from any node, you can never loop. You are mathematically guaranteed to terminate at a node with in-degree 0. Therefore, every node in $G_{cond}$ is reachable from at least one source SCC.
  * **Invariant 3: Intra-SCC vs. Inter-SCC Edges**:
    An edge $u \to v$ within the same component (`compId[u] == compId[v]`) is an internal circulatory path. It has zero effect on whether an external component feeds into it. Only boundary-crossing edges (`compId[u] != compId[v]`) register an in-degree for component $C_v$.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Autonomous Vehicle Fleet Dispatch & Incident Broadcast)**:
  > *"At Uber, city zones and one-way traffic corridors form a directed urban graph. If a severe road hazard occurs, we need to alert vehicles. Sending messengers or broadcasts into a strongly connected zone circulates to all vehicles in that zone, but cannot travel against one-way bridges. What is the minimum number of seed beacons we must trigger so that the broadcast ripples to every vehicle in the entire metropolitan grid?"*
  *(Answer: Exactly the number of in-degree 0 SCCs. Triggering one node in each source component covers the whole city.)*

* 🏢 **Meta (Viral Content Propagation & Feed Cluster Seeds)**:
  > *"On Instagram, mutual follow rings create circular community clusters. Product teams want to seed a sponsored campaign with the minimal set of influencers such that organic algorithmic resharing guarantees every user in the platform partition sees the campaign. How many distinct root clusters must the marketing system target?"*

* 🔍 **Google (Bazel Distributed Build & Airflow Pipeline Triggers)**:
  > *"In Google's monorepo build system, circular build target groupings and package dependencies form a complex directed dependency graph. When launching a full distributed integration test, which top-level target clusters must have their build tasks initiated without waiting for upstream package outputs?"*

* 📦 **Amazon (Automated Warehouse Conveyor Loops & Inflow Chutes)**:
  > *"In an Amazon fulfillment center, totes circulate along motorized looping conveyor tracks. Some loops feed into secondary packaging loops via one-way diversion gates. How many primary intake chutes (conveyor loops with zero external incoming feeder belts) must be loaded to ensure totes reach every packaging station?"*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Entire Graph is a Single Giant Directed Cycle**:
   - *Verbal Script*: *"If all $V$ nodes form a directed cycle (e.g., $0 \to 1 \to 2 \to \dots \to V-1 \to 0$), all nodes collapse into exactly 1 SCC. The condensation graph has 1 super-node and 0 edges. The in-degree of this super-node is 0, so the answer is 1."*
2. **Pure Directed Acyclic Graph (DAG)**:
   - *Verbal Script*: *"If the input is already a DAG without any cycles, every vertex is its own trivial singleton SCC of size 1 ($V$ SCCs total). The condensation graph is identical to the original graph, and the answer is simply the number of individual nodes that have in-degree 0."*
3. **Disconnected Forest of Independent Cycles**:
   - *Verbal Script*: *"If the graph consists of $K$ mutually unreachable cycles, each cycle collapses into an independent super-node with in-degree 0. The algorithm must output $K$."*
4. **Single Isolated Node ($V = 1, E = 0$) and Empty Graph ($V = 0$)**:
   - *Verbal Script*: *"For $V = 1$ and $E = 0$, there is 1 component with in-degree 0, returning 1. For an empty graph ($V = 0$), we guard upfront and return 0."*
5. **Multiple Duplicate Edges Between the Same Pair of SCCs**:
   - *Verbal Script*: *"If there are 5 different directed edges connecting nodes in component $C_A$ to nodes in component $C_B$, we must not double-count in-degrees. Using a boolean flag `hasIncoming[compId]` rather than an integer accumulator guarantees we handle multi-edges in $\mathcal{O}(1)$ without extra hash sets."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why do you use a boolean array `hasIncoming` instead of an integer array `inDegree`?"*
  * 🧑‍💻 **Candidate**: *"Because two different vertices in component $C_A$ might both have edges pointing to different vertices in component $C_B$. If we just incremented an integer counter `inDegree[C_B]++` for every raw edge, component $C_B$ might get an in-degree count of 3 even though only 1 external component points to it. While that wouldn't change whether in-degree is zero or non-zero, using a boolean flag `hasIncoming[c] = true` directly answers the exact question ('does this component have any incoming edge?') in $\mathcal{O}(1)$ time and avoids needing a set of pairs to deduplicate edges."*

* 🗣️ **Interviewer**: *"Can a non-empty directed graph ever have 0 SCCs with in-degree 0?"*
  * 🧑‍💻 **Candidate**: *"No! Never! That is a mathematical impossibility for any finite graph. The condensation graph is strictly a finite DAG. Any finite DAG must possess at least one topological source (a node with in-degree 0) and at least one topological sink (a node with out-degree 0). If there were no source, you could follow incoming edges backward indefinitely, which in a finite graph would force a cycle—contradicting the fact that the condensation graph is acyclic! So for any $V \ge 1$, the answer is always at least 1."*

* 🗣️ **Interviewer**: *"Do we actually need to allocate an explicit adjacency list for the condensation graph?"*
  * 🧑‍💻 **Candidate**: *"No! We do not need to build the condensed graph's adjacency list at all. Once each vertex $u$ is tagged with its `compId[u]`, we simply iterate over the original adjacency list of $G$. For each edge $u \to v$, if `compId[u] != compId[v]`, we immediately set `hasIncoming[compId[v]] = true`. This saves both memory allocation and overhead, keeping space at $\mathcal{O}(V)$ beyond the original graph."*

* 🗣️ **Interviewer**: *"How does this problem relate to the famous 'Mother Vertex' problem?"*
  * 🧑‍💻 **Candidate**: *"They are essentially two sides of the same coin! A mother vertex (a vertex that can reach every other vertex in the graph) exists if and only if the number of in-degree 0 SCCs is **exactly 1**. If there are 2 or more in-degree 0 SCCs, no single vertex can reach everything because those source components cannot reach each other. If there is exactly 1 in-degree 0 SCC, any vertex inside that unique component is a valid mother vertex!"*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: "Return the actual minimal set of vertices needed to reach all nodes in the graph."**
  * *Solution*:
    During the SCC extraction phase, record a representative vertex for each component: `compRepresentative[c] = node`.
    After marking `hasIncoming`, filter the components where `!hasIncoming[c]`, and return `compRepresentative[c]`.
    *Time*: $\mathcal{O}(V + E)$, *Space*: $\mathcal{O}(V)$. Implemented as `getSourceSCCRepresentatives` in [solution.cpp](./solution.cpp).

* 🎯 **Curveball 2: "What is the minimum number of directed edges we must add to make the entire graph strongly connected?"**
  * *Solution*:
    Collapse the graph into its condensation DAG.
    Count the number of source components ($S = \text{number of SCCs with in-degree 0}$) and sink components ($T = \text{number of SCCs with out-degree 0}$).
    - If the whole graph is already 1 SCC ($|SCC| == 1$), answer is $0$.
    - Otherwise, the minimum edges to add is $\max(S, T)$.
    - Why? Every source must receive an edge, and every sink must emit an edge. Pairing sinks back to sources in a cycle binds the entire DAG into a single strongly connected component!

* 🎯 **Curveball 3: "Can you optimize the memory footprint if the graph has 10 million vertices?"**
  * *Solution*:
    Kosaraju builds the transposed graph $G^T$, requiring an additional adjacency list of size $\mathcal{O}(V + E)$.
    Switching to **Tarjan's algorithm** extracts SCCs in a single DFS pass on the original graph $G$ using `tin`, `low`, and an explicit recursion stack, requiring only $\mathcal{O}(V)$ auxiliary space instead of duplicating $E$ edges! Implemented under `OptimalApproaches::TarjanSolution` in [solution.cpp](./solution.cpp).

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (Kosaraju Two-Pass + Flag Array)

```cpp
// Phase 1: Finish time order via standard DFS on G
stack<int> finishStack;
vector<bool> visited(V, false);
for (int i = 0; i < V; ++i) {
    if (!visited[i]) dfsFinishOrder(i, adj, visited, finishStack);
}

// Phase 2: Transpose graph G^T
vector<vector<int>> adjT(V);
for (int u = 0; u < V; ++u) {
    for (int v : adj[u]) adjT[v].push_back(u);
}

// Phase 3: Component assignment via DFS on G^T
vector<int> compId(V, -1);
int numSCCs = 0;
while (!finishStack.empty()) {
    int node = finishStack.top();
    finishStack.pop();
    if (compId[node] == -1) {
        dfsAssignComponent(node, adjT, compId, numSCCs);
        numSCCs++;
    }
}

// Phase 4: Inter-component edge evaluation
vector<bool> hasIncoming(numSCCs, false);
for (int u = 0; u < V; ++u) {
    for (int v : adj[u]) {
        if (compId[u] != compId[v]) {
            hasIncoming[compId[v]] = true;
        }
    }
}

// Phase 5: Count source components
int zeroIndegreeSCCs = 0;
for (int c = 0; c < numSCCs; ++c) {
    if (!hasIncoming[c]) zeroIndegreeSCCs++;
}
```

### Approach Comparison Table

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Kosaraju + Flag Array** *(Recommended)* | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ | Low | **Default choice**: Intuitive, easy to explain on a whiteboard, minimal bug surface. |
| **Tarjan + Flag Array** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ | Moderate | **Follow-up / Space constrained**: Single-pass DFS, avoids storing $G^T$. |
| **Naive All-Pairs Reachability (Floyd-Warshall / $V \times \text{BFS}$)** | $\mathcal{O}(V^3)$ or $\mathcal{O}(V(V + E))$ | $\mathcal{O}(V^2)$ | Low | Never for $V > 500$: Inefficient brute-force. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Counting Raw Node In-Degrees Instead of Component In-Degrees**:
   - *Bug*: Writing `vector<int> inDegree(V, 0)` on the original graph and counting `inDegree[i] == 0`.
   - *Consequence*: Gives completely wrong answers on cycles where every node has incoming edges, but the cycle itself is an isolated source component.
2. **Treating Internal (Intra-SCC) Edges as In-Degrees**:
   - *Bug*: Forgetting the `if (compId[u] != compId[v])` check when scanning edges.
   - *Consequence*: If an SCC has internal edges (which all non-trivial SCCs do), every SCC would falsely mark itself as having incoming edges, resulting in an answer of 0!
3. **Multi-Edge Inflation in Integer In-Degree Arrays**:
   - *Bug*: Using an integer `vector<int> inDegree(numSCCs, 0)` and expecting it to reflect the topological node in-degree of a simplified DAG without deduplicating multi-edges.
   - *Fix*: Use `vector<bool> hasIncoming(numSCCs, false)` which is inherently idempotent.
4. **Disconnected Graph Traversal Omission**:
   - *Bug*: Starting the Phase 1 DFS from vertex 0 only, without looping over all $0 \le i < V$.
   - *Consequence*: Any disconnected components or unreachable nodes will be skipped, failing to push all vertices onto the finish stack.

---

## 8. Complexity in Plain English

* **Time Complexity**: $\mathcal{O}(V + E)$
  - **Phase 1 (First DFS Pass)**: Visits each vertex once and traverses each edge once $\to \mathcal{O}(V + E)$.
  - **Phase 2 (Graph Transposition)**: Reverses each directed edge $\to \mathcal{O}(V + E)$.
  - **Phase 3 (Second DFS Pass on $G^T$)**: Traverses each reversed edge and vertex once $\to \mathcal{O}(V + E)$.
  - **Phase 4 (Inter-SCC Edge Evaluation)**: Scans all original edges $(u, v)$ once $\to \mathcal{O}(V + E)$.
  - **Total Operations**: Exactly $4 \times \mathcal{O}(V + E)$, which is strictly linear. On a standard graph with $V = 10^5, E = 2 \times 10^5$, execution completes in $\approx 25\text{ ms}$.

* **Space Complexity**: $\mathcal{O}(V + E)$
  - Original adjacency list: $\mathcal{O}(V + E)$.
  - Transposed adjacency list $G^T$: $\mathcal{O}(V + E)$.
  - Visited array, finish stack, and `compId` array: $3 \times \mathcal{O}(V)$.
  - `hasIncoming` boolean array: $\mathcal{O}(\text{numSCCs}) \le \mathcal{O}(V)$.
  - Maximum recursion call stack: $\mathcal{O}(V)$ in the worst case of a long line graph.
  - Total auxiliary memory for $V = 10^5, E = 2 \times 10^5$ is well within $\approx 15\text{ MB}$.
  - *(Tarjan approach reduces auxiliary space to $\mathcal{O}(V)$ by omitting $G^T$.)*
