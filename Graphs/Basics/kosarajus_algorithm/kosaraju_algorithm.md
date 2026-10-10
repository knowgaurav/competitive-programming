---
title: "Kosaraju's Algorithm — Two-Pass DFS with Graph Transposition"
aliases:
  - "Kosaraju two-pass DFS"
  - "Kosaraju SCC walkthrough"
  - "Kosaraju's Algorithm Guide"
type: approach
approach: kosaraju_two_pass
parent_problem: "[[Graphs/Basics/kosarajus_algorithm/problem]]"
topic: graphs
patterns:
  - strongly_connected_components
  - graph_transposition
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/strongly_connected_components
  - dsa/pattern/graph_transposition
note_read_min: 12
---

# Kosaraju's Algorithm — Two-Pass DFS with Graph Transposition

[Study home](../../../Study_Home.md) · [Graphs roadmap](../../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Companion: Tarjan's single-pass algorithm](./tarjan_algorithm.md)

**Read and trace:** about 12 minutes. **Optional focused recall:** 5 minutes.

---

## 1. Teacher's Intuition: The Whiteboard Walkthrough

Let's break this down together at the whiteboard!

When you first encounter Strongly Connected Components, your intuition might whisper:
*"Why can't we just run a BFS or DFS and see what reaches what?"*

Here's why that intuition breaks down: **directed reachability is a one-way street**.
If node 2 can reach node 3, but node 3 can never reach node 2, a regular DFS starting at 2 will blindly walk over that bridge into 3. It cannot tell the difference between a mutual two-way cycle and an inescapable one-way cliff!

So, how do we conquer this? We use one of the most elegant geometric insights in graph theory:
**The Condensation DAG and the Sink Isolation Trick.**

---

## 2. Diagram 1: The Core Mental Leap (The SCC Condensation DAG & Sink Isolation)

![The Core Mental Leap: The SCC Condensation DAG & Sink Isolation](./assets/kosaraju_diagram1_scc_condensation.svg)

### The Teacher's Breakdown:
Look closely at the left side of the diagram:
1. **The Macro View (Condensation DAG)**:
   Notice how component $C_1 = \{0, 1, 2\}$, component $C_2 = \{3, 4\}$, and component $C_3 = \{5\}$ form a linear chain of components:
   $$C_1 \implies C_2 \implies C_3$$
   Inside each component, vertices can loop forever. But between components, the flow is strictly one-directional.
2. **The Topological Property**:
   Because $C_1$ flows into $C_2$, any DFS that starts in $C_1$ will explore $C_2$ as a sub-routine and finish $C_2$ first. Therefore, **vertices in $C_1$ finish LAST**.
3. **The Transposition Flip (The Right Side)**:
   Now look at the green panel on the right. When we reverse every single directed edge in the graph, our condensation DAG reverses its arrows:
   $$C_1 \Longleftarrow C_2 \Longleftarrow C_3$$
   $C_1$, which used to be a source, has become a **pure sink**! It has **zero outgoing edges**!
   If we now pick a node from $C_1$ and run DFS on this reversed graph $G^T$, the traversal is physically trapped inside $C_1$. It cannot escape into $C_2$ or $C_3$, because the cross edge now points *inward* towards $C_1$.

---

## 3. Diagram 2: Step-by-Step 3-Phase Execution Trace

![Step-by-Step 3-Phase Execution](./assets/kosaraju_diagram2_three_phases.svg)

### The Numbered Execution Walkthrough:
Let's trace our concrete 5-vertex graph:
* $V = 5, E = 6$
* Edges: $0 \to 1, 1 \to 2, 2 \to 0, 2 \to 3, 3 \to 4, 4 \to 3$

#### Phase 1: DFS on Original $G$ (Recording Finish Times)
1. Start DFS at node 0: walks $0 \to 1 \to 2$.
2. From 2, DFS follows the bridge $2 \to 3$, entering the second component.
3. From 3, walks $3 \to 4$.
4. At node 4, the only outgoing edge $4 \to 3$ leads to an already visited node. Node 4 has nowhere left to explore!
   - **Node 4 finishes at $t = 4$**: pushed to stack $\to [\mathbf{4}]$.
5. Returns to node 3: all branches complete.
   - **Node 3 finishes at $t = 5$**: pushed to stack $\to [\mathbf{3}, 4]$.
6. Returns to node 2: edge $2 \to 0$ leads to visited 0.
   - **Node 2 finishes at $t = 8$**: pushed to stack $\to [\mathbf{2}, 3, 4]$.
7. Returns to node 1:
   - **Node 1 finishes at $t = 9$**: pushed to stack $\to [\mathbf{1}, 2, 3, 4]$.
8. Returns to node 0:
   - **Node 0 finishes at $t = 10$**: pushed to stack $\to [\mathbf{0}, 1, 2, 3, 4]$.
Notice that node 0 sits at the very top of the stack!

#### Phase 2: Building the Transposed Graph $G^T$
We iterate through all edges and reverse their direction:
* Edge $0 \to 1$ becomes $1 \to 0$.
* Edge $1 \to 2$ becomes $2 \to 1$.
* Edge $2 \to 0$ becomes $0 \to 2$.
* **Edge $2 \to 3$ becomes $3 \to 2$** (Crucial: now points from 3 back into 2!).
* Edges $3 \leftrightarrow 4$ remain reciprocal.

#### Phase 3: DFS on $G^T$ in Stack Pop Order
1. **Pop 0** (Unvisited):
   - Run DFS on $G^T$ starting at 0: visits $0 \to 2 \to 1$.
   - At node 2: the edge is $3 \to 2$ (entering 2). There is NO outgoing edge from 2 to 3!
   - DFS cannot leak into component 2!
   - **Emits SCC 1**: $\{0, 2, 1\}$.
2. **Pop 1**: Already visited $\implies$ skip.
3. **Pop 2**: Already visited $\implies$ skip.
4. **Pop 3** (Unvisited):
   - Run DFS on $G^T$ starting at 3: visits $3 \to 4$.
   - **Emits SCC 2**: $\{3, 4\}$.
5. **Pop 4**: Already visited $\implies$ skip.
Stack is empty! Exactly 2 SCCs found in linear time!

---

## 4. Diagram 3: The Concrete Trap (Why Reversing Edges is Mandatory)

![The Concrete Trap: Why Reversing Edges Prevents Cross-Component Leakage](./assets/kosaraju_diagram3_leak_counterexample.svg)

### The Side-by-Side Reality Check:
* **What happens if you skip edge reversal (Left Box - Red Fail)**:
  - You pop node 0 from the stack.
  - You run DFS on the original graph $G$.
  - Node 0 reaches 1 and 2.
  - But at node 2, original $G$ still has the directed bridge $2 \to 3$!
  - Your DFS crosses that bridge and gobbles up nodes 3 and 4!
  - You incorrectly output a single merged component $\{0, 1, 2, 3, 4\}$.
* **Why Transposition saves you (Right Box - Green Success)**:
  - On $G^T$, the edge is $3 \to 2$.
  - When DFS reaches node 2, it looks for outgoing edges in `adjT[2]`.
  - It finds edges to 1 and 0, but NO edge to 3!
  - The cross-leak is physically severed.

---

## 5. Diagram 4: The Mathematical Invariant (Finish Time Ordering Proof)

![The Mathematical Invariant: Finish Time Ordering Proof](./assets/kosaraju_diagram4_finish_time_invariant.svg)

### The 5-Second Invariant Proof:
Why does the top of the stack **always** belong to a source SCC?
Consider any two components $C_1$ and $C_2$ where $C_1 \to C_2$:
* **Case A (DFS enters $C_1$ first)**:
  DFS starts in $C_1$, eventually traverses the bridge to $C_2$, explores and finishes all vertices in $C_2$, and only then unwinds back to finish the starting vertex in $C_1$.
  Therefore: $\text{finish}(C_1) > \text{finish}(C_2)$.
* **Case B (DFS enters $C_2$ first)**:
  DFS starts in $C_2$ and finishes all vertices in $C_2$. Because $C_2$ cannot reach $C_1$ (it's a DAG!), DFS cannot touch $C_1$. Later, the outer loop calls DFS on $C_1$.
  Since $C_1$ was started after $C_2$ had already finished, all its finish times are strictly larger!
  Therefore: $\text{finish}(C_1) > \text{finish}(C_2)$.

In **all possible cases**, the maximum finish time belongs to the upstream component $C_1$.

---

## 6. Diagram 5: 30-Second Rapid Revision Flashcard

![30-Second Interview Flashcard](./assets/kosaraju_diagram5_interview_flashcard.svg)

### Whiteboard Delivery Script Table

| # | Visual Anchor | Core Mechanism | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | **Finish Order Stack** | DFS on $G$, push upon exit | *"Run DFS on the original graph, pushing nodes to a stack as they finish. This topological-sorts the condensation DAG."* |
| **2** | **Transposed Graph $G^T$** | Reverse every directed edge | *"Reverse all directed edges so $u \to v$ becomes $v \to u$. This converts source components into sink components."* |
| **3** | **Pop & Collect SCC** | DFS on $G^T$ from stack top | *"Pop nodes from the stack; for each unvisited node, run DFS on $G^T$. Each traversal collects exactly one isolated SCC."* |

---

## 7. Clean Production Implementation

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
private:
    // Phase 1: Record finishing times
    void dfsFinishOrder(int node, const vector<vector<int>>& adj, 
                        vector<bool>& visited, stack<int>& st) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsFinishOrder(neighbor, adj, visited, st);
            }
        }
        st.push(node); // Invariant: pushed only after all descendants finish
    }

    // Phase 3: Collect component members in transposed graph
    void dfsCollect(int node, const vector<vector<int>>& adjT, 
                    vector<bool>& visited, vector<int>& component) {
        visited[node] = true;
        component.push_back(node);
        for (int neighbor : adjT[node]) {
            if (!visited[neighbor]) {
                dfsCollect(neighbor, adjT, visited, component);
            }
        }
    }

public:
    vector<vector<int>> getSCCs(int V, const vector<vector<int>>& adj) {
        stack<int> st;
        vector<bool> visited(V, false);

        // Step 1: DFS on original graph G to record finish order
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfsFinishOrder(i, adj, visited, st);
            }
        }

        // Step 2: Build transposed graph G^T
        vector<vector<int>> adjT(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                adjT[v].push_back(u);
            }
        }

        // Step 3: DFS on G^T in decreasing finish time order
        fill(visited.begin(), visited.end(), false);
        vector<vector<int>> allSCCs;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!visited[node]) {
                vector<int> currentSCC;
                dfsCollect(node, adjT, visited, currentSCC);
                allSCCs.push_back(currentSCC);
            }
        }

        return allSCCs;
    }
};
```
