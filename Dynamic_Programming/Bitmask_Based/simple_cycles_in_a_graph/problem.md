# Simple Cycles in a Graph (CF 11D - A Simple Task)

## Problem Summary & Core Pattern
- **Problem**: Given an undirected simple graph with $N$ vertices ($N \le 19$) and $M$ edges, calculate the total number of simple cycles (cycles of length $\ge 3$ where all intermediate vertices are distinct and no edge is traversed multiple times).
- **Core Pattern**: **Bitmask Dynamic Programming with Canonical Cycle Representation (Minimum-Vertex Anchoring)**.
  - **Symmetry Elimination (Rotation)**: Every cycle of length $k$ can start at any of its $k$ vertices. To ensure each cycle is counted with a unique starting point, we **fix the starting vertex (`startNode`) to be the vertex with the lowest index in the cycle**. All subsequent visited vertices must have index $> \text{startNode}$.
  - **Symmetry Elimination (Orientation)**: In an undirected graph, any cycle can be traversed clockwise or counter-clockwise. Since both orientations start and end at the minimum vertex and visit all identical vertices $> \text{startNode}$, every simple cycle is discovered exactly twice. We divide the total result by $2$ at the end ($\text{res} / 2$).
  - **State Representation**: `dp(node, mask)` = number of simple paths starting from fixed `startNode`, ending at `node`, having visited the vertex subset represented by `mask`.
  - **Transitions**:
    - **Closing the Cycle**: If there is an edge `(node, startNode)` and the path length $> 2$ (i.e. $\ge 3$ vertices, preventing 2-cycles $u - v - u$), add $1$ to cycle count.
    - **Extending the Path**: For any unvisited neighbor $\text{child} > \text{startNode}$ where `(mask & (1 << child)) == 0`, transition to `helper(child, mask | (1 << child), pathLen + 1)`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Deadlock & Transfer Loop Detection in Multi-Leg Relay Dispatch)**: "In an Uber Freight or urban relay pooling network, container loads or vehicle legs are swapped between regional transfer depots ($N \le 19$). Circular swap dependencies of length $\ge 3$ lead to systemic transfer deadlock loops or arbitrage cycles. Count all distinct simple closed relay loops in the hub connectivity topology."
- 🏢 **Meta (Circular Social Co-Endorsement / Fraud Engagement Rings)**: "Meta's Integrity team detects small, coordinated bot clusters ($N \le 19$) that circularly like, share, and cross-promote each other's content without external user interaction. Count all distinct simple closed engagement loops of size $\ge 3$ to assess cluster ring density."
- 🔍 **Google (Distributed Deadlock Detection in Distributed Lock Manager / Spanner Transactions)**: "Google Cloud Spanner maintains a transaction wait-for graph. A simple cycle among mutually blocked transactions represents an isolated circular deadlock condition. For an active contention subgraph of size $N \le 19$, compute the total count of distinct simple deadlock cycles."
- 📦 **Amazon (Automated Conveyor Recirculation Loop Vulnerability)**: "In an Amazon Robotics fulfillment center, tote conveyors connect $N \le 19$ sorting diverter junctions. Mechanical sensor failures can trap packages in endless closed loops of length $\ge 3$. Determine the total number of distinct simple recirculation loops in the layout."

---

## Key Edge Cases to Speak Out Loud
- **Trivial 2-Cycles ($u - v - u$)**: In an undirected graph, moving back and forth across a single edge forms a closed walk of length 2. This is NOT a simple cycle. Enforcing `pathLen > 2` (or `__builtin_popcount(mask) >= 3`) strictly avoids counting edges as cycles.
- **Small Graphs ($N < 3$)**: A simple cycle requires at least 3 distinct vertices. If $N < 3$, output must be `0`.
- **Acyclic Graphs (Trees / Forests)**: Graphs with no cycles (e.g. $M = N - 1$ and connected) should output `0` without infinite recursion.
- **Complete Graph $K_N$**: Yields the theoretical maximum number of cycles ($\sum_{k=3}^N \binom{N}{k} \frac{(k-1)!}{2}$). For $N = 19$, this count is large ($\sim 10^{17}$) but fits comfortably within a 64-bit signed integer (`long long`).
- **Multiple Disconnected Components**: Anchoring the cycle at its unique minimum vertex naturally visits and processes every connected component independently without requiring explicit graph partition logic.

---

## Follow-up Questions (Round 2)
1. **What if the graph is Directed rather than Undirected?**
   - *Answer*: In a directed graph, cycles have an intrinsic orientation (clockwise and counter-clockwise are distinct directed cycles). We still fix the lowest vertex as `startNode` to break rotation symmetry, but we **do not divide by 2** at the end.
2. **How do you optimize memory from $\mathcal{O}(N \cdot 2^N)$ down to tighter limits?**
   - *Answer*:
     - **Observation 1**: For a fixed `startNode`, all vertices $< \text{startNode}$ are ignored, so the active mask needs only $N - \text{startNode}$ bits.
     - **Observation 2 (Iterative DP)**: In bottom-up DP, the state table can be organized as `dp[mask][node]`. Because paths only extend to masks with higher popcounts or higher integer values, we can iterate masks in increasing order $1 \dots (1 \ll N) - 1$, eliminating table resets between starting nodes.
3. **What if $N$ is up to 50 or 100, but we only need to count cycles of length $\le K$ (e.g., $K \le 5$)?**
   - *Answer*: Bitmask DP is intractable for $N > 25$. For bounded cycle lengths $K \le 5$, we can count closed walks of length $K$ using matrix exponentiation (computing $\text{Trace}(A^K)$ of the adjacency matrix $A$) and subtract self-intersecting walks (closed walks containing lower-order sub-cycles) using inclusion-exclusion.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does dividing by 2 at the end handle all overcounting?**
  - *A*: By fixing the cycle start at its minimum index vertex $v_0$, rotation symmetry is completely eliminated (a cycle of vertices $\{v_0, v_1, \dots, v_{k-1}\}$ can only start and end at $v_0 = \min(v_i)$). Since the graph is undirected, the cycle can only be traversed in two opposite directions: $v_0 \to v_1 \to \dots \to v_{k-1} \to v_0$ and $v_0 \to v_{k-1} \to \dots \to v_1 \to v_0$. Both valid paths satisfy that all intermediate nodes are $> v_0$. Thus, every simple cycle is counted exactly twice.
- **Q: Why is `pathLen` not needed in the DP state `dp[node][mask]`?**
  - *A*: The subset of visited vertices is explicitly encoded in `mask`. Since every vertex on a simple path is distinct, `pathLen` is strictly identical to the number of set bits in `mask` (`__builtin_popcount(mask)`). A deterministic function of an existing state variable does not add a new degree of freedom, so `(node, mask)` fully defines the subproblem.
- **Q: Why not just run simple DFS from every node without bitmasks?**
  - *A*: An unmemoized DFS would traverse all simple paths, which can be $\mathcal{O}(N!)$ in dense graphs (e.g., $19! \approx 1.2 \times 10^{17}$ operations, resulting in catastrophic TLE). Memoizing with `(node, mask)` collapses overlapping subproblems to $\mathcal{O}(N^2 2^N)$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-Down Recursion with Memoization (Current Solution)
```cpp
// For each starting node i in 0..N-1:
//   dp[node][mask] memoizes paths starting at i.
//   Clear dp table for each starting node i.
// Total cycles = res / 2.
```

### Approach 2: Bottom-Up Iterative Bitmask DP (Standard CF 11D Formulation)
```cpp
long long countSimpleCyclesBottomUp(int N, const vector<vector<int>>& adj) {
    int totalMasks = 1 << N;
    // dp[mask][v]: paths starting at lowest set bit of mask, ending at v
    vector<vector<long long>> dp(totalMasks, vector<long long>(N, 0));

    for (int i = 0; i < N; i++) {
        dp[1 << i][i] = 1;
    }

    long long total_cycles = 0;

    for (int mask = 1; mask < totalMasks; mask++) {
        int startNode = __builtin_ctz(mask); // Lowest set bit is canonical start
        for (int u = 0; u < N; u++) {
            if (!dp[mask][u]) continue;

            for (int v = startNode; v < N; v++) {
                if (!adj[u][v]) continue;

                if (v == startNode && __builtin_popcount(mask) >= 3) {
                    total_cycles += dp[mask][u];
                } else if (!(mask & (1 << v)) && v > startNode) {
                    dp[mask | (1 << v)][v] += dp[mask][u];
                }
            }
        }
    }

    return total_cycles / 2;
}
```

### Approach 3: Johnson's Cycle Finding Algorithm (Sparse Graphs with Arbitrary $N$)
```cpp
// Backtracking with vertex blocking/unblocking.
// Optimal when graph is sparse (few cycles) but N is large (N > 30).
// Time: O((V + E)(C + 1)) where C is the number of elementary cycles.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Max $N$ Supported | Best Use Case |
|---|---|---|---|---|
| **Top-Down Bitmask DP** | $\mathcal{O}(N^2 \cdot 2^N)$ | $\mathcal{O}(N \cdot 2^N)$ | $N \le 20$ | Intuitive to write, visits only reachable states |
| **Bottom-Up Bitmask DP** | $\mathcal{O}(M \cdot 2^N)$ | $\mathcal{O}(N \cdot 2^N)$ | $N \le 21$ | **FAANG Standard**: Fast cache locality, single pass over masks |
| **Johnson's Algorithm** | $\mathcal{O}((V + E)(C + 1))$ | $\mathcal{O}(V + E)$ | $N \le 10^5$ (if $C$ small) | Sparse graphs with few cycles where $2^N$ is impossible |
| **DFS Backtracking (Unmemoized)** | $\mathcal{O}(N!)$ | $\mathcal{O}(N)$ | $N \le 10$ | Small brute-force verification generator |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing 2-Cycle Guard**: Forgetting `pathLen > 2` or `__builtin_popcount(mask) >= 3` will treat every undirected edge $(u, v)$ as a cycle of length 2 ($u \to v \to u$), inflating the count by $M$.
2. **Dividing by 2 in Directed Graphs**: For directed graphs, cycles have fixed orientation; dividing by 2 erroneously halves the answer.
3. **32-Bit Integer Overflow**: The number of simple cycles can easily exceed $2 \times 10^9$. Ensure `res`, return values, and DP tables use `long long` (int64).
4. **Stale DP Cache Between Starts**: When running top-down DP with a fixed `startNode`, `dp[node][mask]` must be reset (`memset(dp, -1, sizeof(dp))`) for each new `startNode` because the valid domain of subsequent vertices changes ($child > startNode$).
5. **Bit Shift Overflow**: Writing `1 << child` with `child >= 31` causes undefined behavior. Use `1LL << child` whenever bit widths exceed 30.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2 \cdot 2^N)$
  - In the top-down formulation: For each of the $N$ starting nodes, there are at most $N \times 2^{N - \text{startNode}}$ states.
  - From each state, we iterate over at most $N$ neighbors.
  - Total operations: $\sum_{i=0}^{N-1} N \cdot (N - i) 2^{N - 1 - i} \approx \mathcal{O}(N^2 \cdot 2^N)$.
  - For $N = 19$: $\approx 19 \times 524,288 \times 19 \approx 1.8 \times 10^8$ operations, completing in $\sim 0.4\text{s}$ in C++.
- **Space Complexity**: $\mathcal{O}(N \cdot 2^N)$
  - Table `dp[20][1 << 20]` holds $20 \times 1,048,576 \times 8 \text{ bytes} \approx 167.7 \text{ MB}$.
  - Recursion call stack depth is at most $\mathcal{O}(N)$ frames.
