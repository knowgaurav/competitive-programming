---
title: "Tarjan's Algorithm — Single-Pass DFS with Low-Link Values"
aliases:
  - "Tarjan single-pass SCC"
  - "Tarjan low-link walkthrough"
  - "Tarjan's Algorithm Guide"
type: approach
approach: tarjan_single_pass
parent_problem: "[[Graphs/Basics/kosarajus_algorithm/problem]]"
topic: graphs
patterns:
  - strongly_connected_components
  - low_link_values
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/strongly_connected_components
note_read_min: 10
---

# Tarjan's Algorithm — Single-Pass DFS with Low-Link Values

[Study home](../../../Study_Home.md) · [Graphs roadmap](../../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Primary: Kosaraju's two-pass algorithm](./kosaraju_algorithm.md)

**Read and trace:** about 10 minutes. **Optional focused recall:** 5 minutes.

---

## 1. Teacher's Intuition: Why Single-Pass Matters

In Kosaraju's algorithm, we needed two separate DFS passes and had to allocate an entire transposed graph $G^T$.
In systems where graphs have tens of millions of edges (e.g. distributed dependency trackers, real-time query engines), allocating $G^T$ doubles memory consumption.

Robert Tarjan's insight is: **Can we detect the boundary of an SCC during the recursion unwinding of a single DFS pass?**

Yes, by tracking two integer timestamps for each vertex:
1. **`tin[u]` (Discovery Time)**: The chronological counter timestamp when vertex $u$ was first visited.
2. **`low[u]` (Low-Link Value)**: The smallest `tin` timestamp reachable from $u$ via its DFS sub-tree and at most one back edge to a node still active in the current component recursion stack.

---

## 2. Diagram 1: Discovery Time (`tin`) vs Low-Link (`low`) Mechanics

![Discovery Time and Low-Link Mechanics](./assets/tarjan_diagram1_discovery_lowlink.svg)

### The 3 Edge Rules in Tarjan's DFS:
When exploring an outgoing directed edge $u \to v$:

1. **Tree Edge ($v$ is unvisited)**:
   - Recurse on $v$: `dfsTarjan(v)`.
   - As recursion returns from $v$, propagate $v$'s reachability back to $u$:
     $$\text{low}[u] = \min(\text{low}[u], \text{low}[v])$$
2. **Back Edge ($v$ is already visited AND currently on the stack)**:
   - Node $v$ is an ancestor that belongs to the current open component!
   - Update $u$'s reachability to $v$'s discovery timestamp:
     $$\text{low}[u] = \min(\text{low}[u], \text{tin}[v])$$
   - *Why `tin[v]` and not `low[v]`?* Because $v$ is an ancestor, not a sub-tree descendant! Using `low[v]` could erroneously pull values from disjoint cycles.
3. **Cross Edge ($v$ is visited but NOT on the stack)**:
   - Node $v$ belongs to an SCC that has **already finished, been popped, and closed**!
   - Node $u$ can reach $v$, but $v$ can never reach $u$ back.
   - **Ignore this edge completely**! Do not update `low[u]`.

---

## 3. Diagram 2: Stack Unwinding at Component Root (`low[u] == tin[u]`)

![Stack Unwinding at Component Root](./assets/tarjan_diagram2_stack_unwinding.svg)

### The Component Root Invariant:
When all outgoing edges of vertex $u$ have been processed, we check:
$$\text{low}[u] == \text{tin}[u]$$

* **What this means**:
  Vertex $u$ was the **very first entry point** into this SCC! None of the vertices in $u$'s DFS sub-tree could reach any ancestor above $u$.
  Therefore, vertex $u$ is the **Root (Head)** of this Strongly Connected Component!
* **The Stack Unwinding Action**:
  All members of this component currently sit at the top of the stack, stacked directly above $u$.
  We pop elements in a `while` loop:
  - Pop `topNode`
  - Set `inStack[topNode] = false`
  - Append `topNode` to the current component
  - Stop immediately when `topNode == u`!
* **Why Outer Ancestors are Protected**:
  Because we stop popping as soon as $u$ is popped, all earlier ancestors sitting lower in the stack (belonging to parent components) remain completely untouched and safe!

---

## 4. Tarjan vs Kosaraju Trade-off Summary

| Metric | Kosaraju's Algorithm | Tarjan's Algorithm |
| :--- | :--- | :--- |
| **DFS Passes** | Exactly 2 passes | **Single pass (1 DFS)** |
| **Auxiliary Memory** | $\mathcal{O}(V + E)$ (Requires $G^T$ adjacency list) | **$\mathcal{O}(V)$** (Only arrays & 1 stack) |
| **Mental Invariant** | Condensation DAG & Sink Isolation | Low-link timestamps & Stack membership |
| **Code Length** | ~40 lines (straightforward) | ~45 lines (delicate edge conditions) |
| **Interview Risk** | Low (almost impossible to mess up) | Moderate (easy to confuse `tin[v]` vs `low[v]`) |

---

## 5. Complete Clean Production Implementation

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class TarjanSCC {
private:
    int timer = 0;

    void dfsTarjan(int u, const vector<vector<int>>& adj,
                   vector<int>& tin, vector<int>& low,
                   stack<int>& st, vector<bool>& inStack,
                   vector<vector<int>>& allSCCs) {
        tin[u] = low[u] = ++timer;
        st.push(u);
        inStack[u] = true;

        for (int v : adj[u]) {
            if (tin[v] == -1) {
                // Case 1: Tree edge (forward exploration)
                dfsTarjan(v, adj, tin, low, st, inStack, allSCCs);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v]) {
                // Case 2: Back edge to an ancestor in the active component
                low[u] = min(low[u], tin[v]);
            }
            // Case 3: Cross edge to an already-completed SCC (do nothing)
        }

        // If u is the root of an SCC, unwind the stack
        if (low[u] == tin[u]) {
            vector<int> currentSCC;
            while (true) {
                int topNode = st.top();
                st.pop();
                inStack[topNode] = false;
                currentSCC.push_back(topNode);
                if (topNode == u) break;
            }
            allSCCs.push_back(currentSCC);
        }
    }

public:
    vector<vector<int>> getSCCs(int V, const vector<vector<int>>& adj) {
        timer = 0;
        vector<int> tin(V, -1);
        vector<int> low(V, -1);
        vector<bool> inStack(V, false);
        stack<int> st;
        vector<vector<int>> allSCCs;

        for (int i = 0; i < V; ++i) {
            if (tin[i] == -1) {
                dfsTarjan(i, adj, tin, low, st, inStack, allSCCs);
            }
        }

        return allSCCs;
    }
};
```
