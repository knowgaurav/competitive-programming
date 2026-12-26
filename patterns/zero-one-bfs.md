---
title: "0-1 BFS (Zero-One Breadth-First Search)"
aliases:
  - "0-1 BFS"
  - "Zero-one BFS"
  - "Deque BFS"
  - "Two-weight shortest path"
type: pattern
topic: graphs
patterns:
  - zero_one_bfs
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/zero_one_bfs
note_read_min: 5
estimate_basis: "Deque queue monotonicity invariant (distance difference <= 1), push_front for weight-0 transitions, push_back for weight-1 transitions, and linear-time O(V + E) execution"
---

# 0-1 BFS (Zero-One Breadth-First Search)

[Study home](../Study_Home.md) · [Graphs roadmap](../topics/graphs/README.md)

**Read:** about 5 minutes. Use this pattern whenever an unweighted-style graph or grid contains edge weights restricted strictly to two non-negative values: **$0$ and $1$** (or $0$ and $W$). Instead of spending $\mathcal{O}((V + E) \log V)$ using a binary min-heap priority queue (Dijkstra), a double-ended queue (`std::deque`) solves single-source shortest paths in optimal **$\mathcal{O}(V + E)$ linear time**.

### When to Apply
- Grid pathfinding where moving freely on open terrain costs $0$, but modifying the grid, punching through obstacles, or switching movement modes costs $1$.
- Directed graphs where traversing in the default direction costs $0$, but traversing a reversed edge costs $1$ (e.g., Minimum Edge Reversals).
- Any shortest-path problem where all edge weights $w \in \{0, 1\}$.

### The Core Invariants
1. **Deque Distance Monotonicity**:
   In standard BFS, all elements in the FIFO queue have distance either $D$ or $D + 1$.
   In 0-1 BFS, by using a `std::deque`:
   - An edge of weight $0$ leads to a vertex with distance $D + 0 = D$. We insert it at the **FRONT** of the deque (`push_front`). It will be processed before any vertices at distance $D + 1$.
   - An edge of weight $1$ leads to a vertex with distance $D + 1$. We insert it at the **BACK** of the deque (`push_back`).
   Thus, the contents of the deque remain strictly sorted in non-decreasing order of distance at all times! The difference between the head and tail distances never exceeds $1$.
2. **Linear Time Guarantee ($\mathcal{O}(V + E)$)**:
   Every vertex is popped with its true minimum distance at most once (guarded by a `done[u]` check or distance relaxation). Each edge is relaxed in $\mathcal{O}(1)$ time without any logarithmic priority queue re-balancing overhead.

### Algorithmic Skeleton

```cpp
using namespace std;

deque<int> dq;
vector<int> dist(V, INF);
vector<bool> done(V, false);

dist[source] = 0;
dq.push_back(source);

while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();

    if (done[u]) continue;
    done[u] = true;

    for (const auto& [v, weight] : adj[u]) {
        if (dist[u] + weight < dist[v]) {
            dist[v] = dist[u] + weight;
            if (weight == 0) {
                dq.push_front(v);
            } else { // weight == 1
                dq.push_back(v);
            }
        }
    }
}
```

| Canonical problem | Pattern insight |
| :--- | :--- |
| [One Punch Man (Stronger Takahashi)](../topics/graphs/one-punch-man/problem.md) | Grid traversal where walking orthogonal open cells costs 0 (`push_front`), and punching a $2 \times 2$ obstacle square costs 1 (`push_back`). |
