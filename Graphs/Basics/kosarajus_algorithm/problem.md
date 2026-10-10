---
title: "Kosaraju's Algorithm for Strongly Connected Components"
aliases:
  - "Kosaraju's Algorithm"
  - "Strongly Connected Components"
  - "SCC"
  - "Kosaraju-Sharir Algorithm"
type: problem
topic: graphs
patterns:
  - strongly_connected_components
  - topological_sort
  - graph_transposition
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/strongly_connected_components
  - dsa/pattern/graph_transposition
note_read_min: 12
first_learn_min: 60
recall_min: 12
solve_min: 25
estimate_basis: "Classic directed graph decomposition primitive; two DFS passes, topological finish ordering, condensation DAG, and sink component isolation"
status: unassessed
last_reviewed:
next_review:
---

# Kosaraju's Algorithm for Strongly Connected Components — Big Tech Field Notes

[Study home](../../../Study_Home.md) · [Graphs roadmap](../../../Topics/Graphs.md) · [Strongly connected components](../../../Patterns/strongly_connected_components.md) · [Graph transposition](../../../Patterns/graph_transposition.md)

**Study budget (mentor estimate):** learn 60 min · recall 12 min · timed re-solve 25 min. **This file:** about 12 min to read, included in learning. Start with Kosaraju's two-pass guide; Tarjan's single-pass guide is an optional companion comparison.

| Implemented approach | Visual revision guide | Time / auxiliary space | Read and trace |
| :--- | :--- | :--- | :--- |
| `Solution::getSCCs` / `Solution::kosaraju` | [Kosaraju's two-pass algorithm](./kosaraju_algorithm.md) | $\mathcal{O}(V + E)$ / $\mathcal{O}(V + E)$ | 12 min |
| `OptimalApproaches::TarjanSCC::getSCCs` | [Tarjan's single-pass algorithm](./tarjan_algorithm.md) | $\mathcal{O}(V + E)$ / $\mathcal{O}(V)$ | 10 min |

Both implementations and a verification driver are in [solution.cpp](./solution.cpp). This classic graph problem appears frequently across FAANG and tier-1 algorithmic rounds (e.g. GFG "Strongly Connected Components (Kosaraju's Algo)", CSES Strongly Connected Components, LeetCode 1192 companion theory).

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"A Strongly Connected Component is a maximal subgraph where every vertex can reach every other vertex. If we collapse each SCC into a super-node, the component graph is strictly a Directed Acyclic Graph (DAG). Kosaraju's algorithm runs a first DFS to record vertices in decreasing order of finish time—giving us a topological sort of the condensation DAG. In the second pass, we reverse all edges to create $G^T$, turning source components into sink components. Popping nodes from our stack and running DFS on $G^T$ isolates each component perfectly with zero cross-leakage in $\mathcal{O}(V + E)$ time."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given a directed graph with $V$ vertices and $E$ edges, partition all vertices into their **Strongly Connected Components (SCCs)**. Two vertices $u$ and $v$ belong to the same SCC if and only if there is a directed path from $u$ to $v$ **and** a directed path from $v$ to $u$. Every vertex belongs to exactly one SCC.

* **The Interviewer's Trap (Why Naive Traversal Fails)**:
  * 🗣️ **Interviewer**: *"Why can't we just run a standard BFS or DFS from vertex 0, mark everything reachable as component 1, and repeat for unvisited nodes?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"Because reachability in a directed graph is NOT symmetric! If component $C_1$ has a directed edge pointing to component $C_2$ (e.g. $2 \to 3$), a DFS starting in $C_1$ will follow that bridge and greedily swallow all of $C_2$. But $C_2$ cannot reach $C_1$ back! Marking all those nodes as one component produces a catastrophic false merge. You'd claim 5 nodes form an SCC when in reality they are two separate islands with a one-way bridge."*

* **The Core Mental Leap (The SCC Condensation DAG & Sink Isolation)**:
  * **Invariant 1: The Condensation DAG**:
    Collapse each SCC into a single super-node. The resulting macro-graph contains **zero cycles**—it is strictly a DAG! If it had a cycle $C_1 \to C_2 \to C_1$, all vertices in $C_1$ and $C_2$ would be mutually reachable and would have already merged into a single larger SCC.
  * **Invariant 2: Finish Time Ordering**:
    If there is a directed edge $C_1 \to C_2$ in the condensation DAG, the vertex with the **latest finish time** across the entire graph is guaranteed to belong to the **source component** $C_1$, never the sink component $C_2$.
  * **Invariant 3: Transposition Turns Sources into Sinks**:
    In the transposed graph $G^T$ (where every edge direction is reversed), $C_1 \to C_2$ becomes $C_1 \leftarrow C_2$.
    The source component $C_1$ now has **zero outgoing edges** in $G^T$! It has become a pure **sink**!
    When we start a DFS on $G^T$ from the top of our finish stack (which lands inside $C_1$), the traversal cannot cross any outgoing bridge because none exist! It explores all of $C_1$, hits dead ends at the reversed incoming edges, and terminates cleanly—extracting $C_1$ with 100% precision.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

These scenarios frame SCC decomposition in production distributed systems:

* 🚗 **Uber (Microservice Circular Dependency & Deadlock Detection)**:
  > *"At Uber, hundreds of microservices make asynchronous gRPC calls to one another. During outage post-mortems, we need to detect circular call chains (Service A calls B calls C calls A) that trigger cascading retry storms and distributed deadlocks. How do you partition the entire microservice dependency graph into mutually dependent circular clusters?"*

* 🏢 **Meta (Bidirectional Engagement Communities & Follow Equivalence)**:
  > *"In Instagram's creator graph, users follow each other in directed relationships. Growth teams want to identify tightly knit creator rings where every creator in the cluster mutually reaches every other creator through some chain of endorsements, while separating them from one-way consumer audiences."*

* 🔍 **Google (Web Crawler Trap Elimination & PageRank Condensation)**:
  > *"Googlebot crawls billions of URLs. Some domains set up circular redirect loops or spider traps. To compute PageRank block matrices efficiently, distributed graph engines condense strongly connected subwebs into single super-nodes to form a DAG of the web, ensuring PageRank convergence."*

* 📦 **Amazon (Automated Warehouse Conveyor Routing & Return Depots)**:
  > *"In an automated fulfillment center, packages travel along directional conveyor belts. If totes can cycle indefinitely between stations without an exit spur, the line jams. Amazon engineers run SCC analysis on conveyor junctions to isolate closed circulation loops and verify that every loop has a valid feeder exit to packing."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Pure Directed Acyclic Graph (DAG)**:
   - *Verbal Script*: *"If the input graph is already a DAG with zero directed cycles, every single vertex is its own trivial singleton SCC of size 1. For $V$ nodes, the algorithm must output exactly $V$ components. Kosaraju handles this naturally because the finish stack acts as a standard topological sort."*
2. **Entire Graph is a Single Giant Cycle**:
   - *Verbal Script*: *"If all $V$ vertices form one big loop (e.g. $0 \to 1 \to 2 \to \dots \to V-1 \to 0$), the entire graph is a single SCC. The first DFS visits all nodes, pops the root, and the second DFS on $G^T$ visits all nodes in one pass, outputting 1 component of size $V$."*
3. **Completely Disconnected Vertices (Forest of Components)**:
   - *Verbal Script*: *"If the graph has isolated vertices or disconnected components, a single DFS call from vertex 0 will miss unreachable nodes. In Phase 1 and Phase 3, we must wrap our DFS calls inside an outer loop `for (int i = 0; i < V; ++i)` to guarantee every vertex is pushed onto the stack and processed."*
4. **Self-Loops and Multiple Directed Edges**:
   - *Verbal Script*: *"A self-loop $u \to u$ is a valid 1-node cycle; vertex $u$ is strongly connected to itself. Duplicate edges between $u$ and $v$ do not alter reachability and are harmlessly traversed or skipped by our visited flags."*
5. **Cross-Bridges with Asymmetric Reachability**:
   - *Verbal Script*: *"When two dense clusters $C_1$ and $C_2$ are connected by a one-way edge $u \to v$ where $u \in C_1$ and $v \in C_2$, reversing the edge to $v \to u$ in $G^T$ is what prevents DFS from leaking from $C_1$ into $C_2$."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why do we push vertices onto the stack upon DFS finish time rather than discovery time?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"Because discovery time only tells you when you first entered a node, not when its downstream exploration completed! If you pushed on discovery time, a node in component $C_1$ that discovered a bridge into $C_2$ would be pushed BEFORE the nodes in $C_2$. But in DFS, a node can only finish after ALL its reachable descendants have finished. Therefore, pushing upon return guarantees that the node whose sub-tree spans downstream components finishes LAST, guaranteeing it sits at the TOP of the stack."*

* 🗣️ **Interviewer**: *"What happens if you omit Phase 2 and pop from the stack on the original graph $G$?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"You get an immediate bug! The top of the stack is in source component $C_1$. If you explore original $G$, $C_1$ still has its outgoing bridge $C_1 \to C_2$. The DFS will cross that bridge and devour $C_2$, falsely lumping both components together. Reversing the edges turns $C_1$ into a sink with zero outgoing edges, physically blocking any leakage."*

* 🗣️ **Interviewer**: *"Kosaraju vs Tarjan: Which would you pick in a real FAANG interview, and why?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"In a 45-minute coding interview, I pick **Kosaraju** every time! Why? Because Kosaraju consists of two textbook DFS traversals and a trivial edge-reversal loop. It is almost impossible to introduce subtle bugs. Tarjan requires maintaining `tin`, `low`, an explicit tracking stack, an `inStack` boolean array, and distinguishing tree edges from back edges vs cross edges to nodes already popped. One misplaced `min(low[u], tin[v])` vs `min(low[u], low[v])` will derail your interview. However, in production systems where memory is tight and allocating $G^T$ is prohibited, Tarjan's single-pass $\mathcal{O}(V)$ auxiliary memory is superior."*

* 🗣️ **Interviewer**: *"Can Kosaraju's algorithm be used to find bridges or articulation points in an undirected graph?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"No. Kosaraju is specifically designed for directed graph reachability via transposition. In undirected graphs, reversing edges produces the exact same graph ($G^T = G$), so transposition provides zero new structural information. For bridges and articulation points, Tarjan's discovery/low-link DFS tree is required."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Round 2 Escalation 1: The 2-SAT Problem (2-Satisfiability)**:
  - *Interviewer Prompt*: *"Given a boolean formula in 2-CNF (e.g. $(x_1 \lor \neg x_2) \land (\neg x_1 \lor x_3)$), determine if there exists a satisfying truth assignment in linear time."*
  - *Candidate Strategy*: *"We reduce 2-SAT to SCC decomposition on an **Implication Graph**!
    Each clause $(A \lor B)$ is logically equivalent to two implications: $(\neg A \implies B)$ and $(\neg B \implies A)$.
    We construct a directed graph with $2N$ vertices representing each variable $x_i$ and its negation $\neg x_i$.
    We run Kosaraju's algorithm to find all SCCs.
    **Key Invariant**: If any variable $x_i$ and its negation $\neg x_i$ belong to the **same SCC**, then $x_i \implies \neg x_i$ and $\neg x_i \implies x_i$, creating a logical contradiction! The formula is unsatisfiable.
    If no variable shares an SCC with its negation, a valid assignment exists! Furthermore, the reverse topological order of the SCCs gives the exact truth assignment."*

* 🎯 **Round 2 Escalation 2: Minimum Edges to Make Graph Strongly Connected**:
  - *Interviewer Prompt*: *"What is the minimum number of directed edges you must add to an arbitrary directed graph so that the entire graph becomes a single Strongly Connected Component?"*
  - *Candidate Strategy*: *"First, condense the graph into its SCC DAG using Kosaraju.
    If the condensation DAG has only 1 super-node, answer is 0.
    Otherwise, count the number of source super-nodes (in-degree = 0) as $S$, and the number of sink super-nodes (out-degree = 0) as $T$.
    The answer is strictly $\max(S, T)$! By routing edges from sinks back to sources, we wire all disconnected branches into a single Hamiltonian cycle of super-nodes."*

* 🎯 **Round 2 Escalation 3: Dynamic SCC (Incremental Edge Insertions)**:
  - *Interviewer Prompt*: *"What if edges are added dynamically one by one, and after each edge addition, we must report if the number of SCCs decreased?"*
  - *Candidate Strategy*: *"Re-running Kosaraju takes $\mathcal{O}(V + E)$ per insertion, leading to $\mathcal{O}(E(V + E))$. For dynamic SCC, we maintain the condensation DAG. When edge $u \to v$ is added, if $u$ and $v$ are in the same SCC, nothing changes. If $v$ can already reach $u$ in the condensation DAG, adding $u \to v$ creates a cycle of super-nodes, collapsing all super-nodes along that path into a single merged SCC using Tarjan's or Roditty-Zwick incremental algorithms."*

---

## 6. Alternative Solutions & Trade-off Matrix

### Production Implementation: Kosaraju's Algorithm (Recommended)

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
private:
    void dfs1(int node, const vector<vector<int>>& adj, 
              vector<bool>& visited, stack<int>& st) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs1(neighbor, adj, visited, st);
            }
        }
        st.push(node); // Push upon finish time
    }

    void dfs2(int node, const vector<vector<int>>& adjT, 
              vector<bool>& visited, vector<int>& component) {
        visited[node] = true;
        component.push_back(node);
        for (int neighbor : adjT[node]) {
            if (!visited[neighbor]) {
                dfs2(neighbor, adjT, visited, component);
            }
        }
    }

public:
    vector<vector<int>> getSCCs(int V, const vector<vector<int>>& adj) {
        stack<int> st;
        vector<bool> visited(V, false);

        // Pass 1: Finish order on original graph
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfs1(i, adj, visited, st);
            }
        }

        // Pass 2: Build transpose graph G^T
        vector<vector<int>> adjT(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                adjT[v].push_back(u);
            }
        }

        // Pass 3: DFS on G^T in stack pop order
        fill(visited.begin(), visited.end(), false);
        vector<vector<int>> sccs;

        while (!st.empty()) {
            int node = st.top();
            st.pop();
            if (!visited[node]) {
                vector<int> component;
                dfs2(node, adjT, visited, component);
                sccs.push_back(component);
            }
        }
        return sccs;
    }
};
```

### Trade-Off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Kosaraju's 2-Pass DFS (Recommended)** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ (stores $G^T$) | **Low** | **Best for Coding Rounds**: Fast to code, zero tricky edge cases, clean proof. |
| **Tarjan's 1-Pass DFS** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ (no $G^T$) | **Medium-High** | **Best for Space-Critical / Bridge Follow-ups**: Single pass, saves memory. |
| **Gabow / Cheriyan-Mehlhorn** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ (2 stacks) | **Medium** | Path-based alternative to Tarjan; rarely expected in interviews. |
| **Brute Force ($V \times \text{BFS}$)** | $\mathcal{O}(V \cdot (V + E))$ | $\mathcal{O}(V + E)$ | **Trivial** | Test reachability for every pair $(u, v)$ and $(v, u)$; too slow for $V > 500$. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **Forgetting to Reset the Visited Array for Pass 3**:
   ```cpp
   // BUG: visited still has 'true' from Pass 1!
   // while (!st.empty()) { int u = st.top(); if (!visited[u]) ... }
   ```
   *Fix*: Always call `fill(visited.begin(), visited.end(), false);` immediately after building $G^T$.

2. ⚠️ **Pushing to Stack on Entry Instead of Exit**:
   ```cpp
   // BUG: Pushing before exploring neighbors gives DISCOVERY order, not FINISH order!
   void dfs1(int node) {
       st.push(node); // WRONG!
       for (int v : adj[node]) dfs1(v);
   }
   ```
   *Fix*: Move `st.push(node);` to the very bottom of `dfs1`, right before returning.

3. ⚠️ **Reversing Only a Subset of Edges**:
   When building $G^T$, ensure you iterate over all $u \in [0, V-1]$ and all $v \in adj[u]$, pushing $u$ into $adjT[v]$. Missing self-loops or multi-edges will disconnect components.

4. ⚠️ **Assuming 1-Indexed vs 0-Indexed Vertices**:
   Check problem constraints. GFG and LeetCode use 0-indexing ($0$ to $V-1$), while competitive platforms (CSES, Codeforces) often use 1-indexing ($1$ to $V$). Allocate size $V+1$ if 1-indexed.

---

## 8. Complexity in Plain English

* **Time Complexity**: $\mathcal{O}(V + E)$
  - **Pass 1 (DFS on $G$)**: Every vertex is visited once ($\mathcal{O}(V)$), and every directed edge is traversed once ($\mathcal{O}(E)$). Cost: $\mathcal{O}(V + E)$.
  - **Pass 2 (Graph Transposition)**: Iterates through all adjacency lists and reverses edges. Cost: $\mathcal{O}(V + E)$.
  - **Pass 3 (DFS on $G^T$)**: Every vertex is popped from the stack and visited once in $G^T$ ($\mathcal{O}(V)$), traversing every reversed edge once ($\mathcal{O}(E)$). Cost: $\mathcal{O}(V + E)$.
  - **Total Operations**: Exactly $3 \times \mathcal{O}(V + E) = \mathcal{O}(V + E)$ linear time.

* **Space Complexity**: $\mathcal{O}(V + E)$ auxiliary memory
  - **Transposed Graph $G^T$**: Adjacency list storing $V$ vertex vectors and $E$ total reversed directed edges: $\mathcal{O}(V + E)$ RAM.
  - **Finish Stack & Visited Array**: The stack holds at most $V$ integers; the boolean visited array takes $V$ bytes: $\mathcal{O}(V)$.
  - **DFS Recursion Stack**: Depth at most $V$ stack frames in a linear chain graph: $\mathcal{O}(V)$.
  - For $V = 10^5, E = 5 \times 10^5$, total memory is well under 30 MB.
