# Cherry Pickup (LeetCode 741)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times N$ grid containing cherries (`1`), empty cells (`0`), and thorns/obstacles (`-1`), find the maximum cherries collectable by walking from $(0, 0)$ to $(N-1, N-1)$ moving only Right and Down, and then returning to $(0, 0)$ moving only Left and Up. Picked cherries become empty cells (`0`). If no valid path exists to complete the round trip, return `0`.
- **Core Pattern**: **Simultaneous Two-Agent Dynamic Programming with State Space Reduction**.
  - **Why Greedy / Two-Pass DP Fails**: Finding the best path from $(0, 0) \to (N-1, N-1)$, clearing cherries, and then finding the best path back fails optimal substructure. Greedily maximizing cherries on the forward pass can block the return trip or steal cherries that would have enabled a collectively higher combined sum. Both paths are coupled and must be optimized simultaneously.
  - **Path Inversion Equivalence**: Walking from $(N-1, N-1)$ back to $(0, 0)$ using only Left and Up is mathematically identical to a second person starting at $(0, 0)$ and walking to $(N-1, N-1)$ using only Right and Down.
  - **State Space Reduction**:
    - Tracking two paths naively requires 4 coordinates: $(r_1, c_1, r_2, c_2) \implies \mathcal{O}(N^4)$ states.
    - Since both agents move one cell per step, after $k$ steps their Manhattan distances from $(0, 0)$ are equal:
      $$r_1 + c_1 = r_2 + c_2 = k \implies c_2 = r_1 + c_1 - r_2$$
    - Eliminating $c_2$ compresses the state space to 3 dimensions: $(r_1, c_1, r_2) \implies \mathcal{O}(N^3)$ states.
  - **Recurrence**:
    $$dp(r_1, c_1, r_2) = \text{cherries}(r_1, c_1, r_2) + \max_{\Delta_1, \Delta_2 \in \{\text{Down}, \text{Right}\}} dp(r_1 + \Delta_{1, r}, c_1 + \Delta_{1, c}, r_2 + \Delta_{2, r})$$
    where:
    $$\text{cherries}(r_1, c_1, r_2) = \begin{cases} grid[r_1][c_1], & \text{if } r_1 = r_2 \text{ (same cell)} \\ grid[r_1][c_1] + grid[r_2][c_2], & \text{if } r_1 \ne r_2 \end{cases}$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Round-Trip Commuter Dispatch & Fare Collection / Peak Hour Dual Pool)**: "An Uber driver starts at garage $(0, 0)$, drives across a city grid picking up morning commuters (`cherries = 1`) to the financial district $(N-1, N-1)$ navigating only East and South. Road closures/construction blocks (`thorns = -1`) are impassable. In the evening, the driver returns from $(N-1, N-1)$ back to $(0, 0)$ moving West and North picking up evening commuters. A commuter picked up in the morning cannot be picked up again in the evening. How do we maximize total fares collected across the entire round trip?"
- 🏢 **Meta (Dual-Crawler Web Ingestion & Deduplication Pipeline)**: "In Meta's distributed feed indexing engine, two parallel scraper bots traverse a directed dependency matrix from entry $(0, 0)$ to exit $(N-1, N-1)$ moving only Right and Down. Nodes contain indexing signals (`cherries = 1`), dead servers (`thorns = -1`), or pass-through nodes (`0`). If both scrapers touch the same node at any point, the document must be processed and credited only once to avoid duplicate pipeline work. Find the maximum unique signal count extracted."
- 🔍 **Google (Subsea Autonomous Inspection Submersibles with Shared Resource Pickup)**: "Google deploys two autonomous underwater vehicles (AUVs) simultaneously from ocean surface dock $(0, 0)$ to deep-sea sensor buoy $(N-1, N-1)$ moving only East and Down. Environmental sensors (`cherries = 1`) broadcast telemetry packets to be retrieved, while volcanic vents and thermal plumes (`thorns = -1`) destroy submersibles. If both AUVs harvest data from the same sensor node, only one data token is credited. Compute the optimal coordinated trajectory maximizing recovered sensor telemetry."
- 📦 **Amazon (Kiva Robotics Dual Fulfillment Picking & Returning Loop)**: "In an Amazon automated fulfillment center, a warehouse Kiva robot navigates an aisle grid from packing station $(0, 0)$ to storage bay $(N-1, N-1)$ picking items (`cherries = 1`) moving Right/Down. It then returns to $(0, 0)$ moving Left/Up picking additional items. Obstacles (`thorns = -1`) block robot travel. Once an item is retrieved from a bin, the bin is empty. Maximize total items picked on the round trip."

---

## Key Edge Cases to Speak Out Loud
- **Start or Target Cell is Blocked (`grid[0][0] == -1` or `grid[N-1][N-1] == -1`)**: Impossible to enter the grid or reach the target; return `0` immediately.
- **No Path Exists to Destination**: When obstacles partition the grid, all branches encounter dead ends. The recursion must propagate a sentinel $-\infty$ (`-1e9`), and the final return value must clamp to $\max(0, \text{result}) = 0$.
- **Single Cell Grid ($N = 1$)**: Path length is zero. If $grid[0][0] = 1$, only 1 cherry is collected (cannot double-count on round-trip). If $grid[0][0] = -1$, returns `0`.
- **Agents Cross or Land on Identical Cell ($r_1 == r_2 \land c_1 == c_2$)**: Must credit $grid[r_1][c_1]$ exactly once. Never add $grid[r_2][c_2]$ when positions coincide.
- **Grid Free of Cherries**: All open cells are `0`. If a valid path exists, return `0`.

---

## Follow-up Questions (Round 2)
1. **Can we optimize auxiliary space from $\mathcal{O}(N^3)$ to $\mathcal{O}(N^2)$?**
   - *Answer*: Yes. At step $k = r_1 + c_1$, the subproblems at step $k$ depend strictly on states at step $k-1$ (or $k+1$). We can iterate over step count $k \in [0, 2N-2]$ and maintain a 2D table $dp[r_1][r_2]$ updated in reverse order, reducing auxiliary space to $\mathcal{O}(N^2)$.
2. **What if there are $K$ simultaneous agents instead of 2?**
   - *Answer*: As $K$ grows, DP states scale exponentially as $\mathcal{O}(N^{K+1})$. For general $K$, this problem transforms into **Minimum Cost Maximum Flow (MCMF)**:
     - Split each cell $u$ into $u_{\text{in}}$ and $u_{\text{out}}$.
     - Add an edge $u_{\text{in}} \to u_{\text{out}}$ with capacity 1 and cost $-grid[u]$ (to collect the cherry once).
     - Add a parallel edge $u_{\text{in}} \to u_{\text{out}}$ with capacity $K-1$ and cost $0$ (for additional agents to pass without collecting).
     - Connect $u_{\text{out}}$ to neighbors $(r+1, c)_{\text{in}}$ and $(r, c+1)_{\text{in}}$ with capacity $\infty$ and cost $0$.
     - Run Min-Cost Max-Flow for flow $K$ in polynomial time $\mathcal{O}(K \cdot E \log V)$.
3. **How does this differ from Cherry Pickup II (LeetCode 1463)?**
   - *Answer*: In Cherry Pickup II, both robots start on row 0 at opposite corners $(0, 0)$ and $(0, C-1)$ and move strictly DOWN each step ($r \to r+1$) while choosing among 3 column directions $(c-1, c, c+1)$. Because the row is identical for both robots ($r_1 = r_2 = r$), the state space is $(r, c_1, c_2)$, with $3 \times 3 = 9$ branching choices per step instead of 4.
4. **How do we reconstruct the exact round-trip path?**
   - *Answer*: In the DP table, store choice pointers `choice[r1][c1][r2] \in \{0, 1, 2, 3\}` denoting which movement pair achieved the optimum. Backtrack from $(N-1, N-1, N-1)$ to $(0, 0, 0)$ to reconstruct Path 1 and Path 2. Reversing Path 2 yields the return leg from $(N-1, N-1)$ back to $(0, 0)$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does running two sequential greedy passes fail?**
  - *A*: Consider a grid where Path 1 can take a greedy choice collecting 5 cherries but leaving Path 2 stranded with 0 cherries (total = 5). If Path 1 had instead taken a slightly suboptimal route collecting 4 cherries, Path 2 could have collected 4 cherries on disjoint cells (total = 8). Path decisions are coupled; greedy selection destroys optimal substructure.
- **Q: Why is $-10^9$ used as a sentinel for invalid/blocked states instead of $-1$?**
  - *A*: If a branch reaches an obstacle and returns $-1$, adding a valid cherry ($+1$) from the current cell gives $1 + (-1) = 0$. The DP algorithm would mistake an impassable blocked path for a legitimate path yielding 0 cherries. Using $-10^9$ ensures invalid paths are never picked by $\max()$.
- **Q: Why does $r_1 == r_2$ guarantee $c_1 == c_2$?**
  - *A*: Because both agents advance synchronously: $r_1 + c_1 = r_2 + c_2 = k$. If $r_1 = r_2$, subtracting $r_1$ from both sides gives $c_1 = c_2$. Hence, checking $r_1 == r_2$ is necessary and sufficient to detect cell collision.
- **Q: When does Top-Down Memoization outperform Bottom-Up Tabulation for this problem?**
  - *A*: Top-Down only visits reachable states. In grids with many obstacle walls (`-1`), vast subtrees of the state space are unreachable and pruned immediately, often making Top-Down run significantly faster than computing all $N^3$ states iteratively.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-Down Memoization ($\mathcal{O}(N^3)$ Time, $\mathcal{O}(N^3)$ Space - Current Solution)
```cpp
int helper(int r1, int c1, int r2, vector<vector<int>>& grid, vector<vector<vector<int>>>& dp) {
    int n = grid.size();
    int c2 = r1 + c1 - r2;
    if (r1 >= n || c1 >= n || r2 >= n || c2 >= n || grid[r1][c1] == -1 || grid[r2][c2] == -1)
        return -1e9;
    if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];
    if (dp[r1][c1][r2] != -1) return dp[r1][c1][r2];

    int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];
    int best_next = max({
        helper(r1 + 1, c1, r2 + 1, grid, dp), // Down, Down
        helper(r1 + 1, c1, r2, grid, dp),     // Down, Right
        helper(r1, c1 + 1, r2 + 1, grid, dp), // Right, Down
        helper(r1, c1 + 1, r2, grid, dp)      // Right, Right
    });

    return dp[r1][c1][r2] = cherries + best_next;
}
```

### Approach 2: Bottom-Up Tabulation by Step Count $k$ ($\mathcal{O}(N^3)$ Time, $\mathcal{O}(N^3)$ Space)
```cpp
int cherryPickupBottomUp(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<vector<int>>> dp(2 * n - 1, vector<vector<int>>(n, vector<int>(n, -1e9)));
    dp[0][0][0] = grid[0][0];

    for (int k = 1; k <= 2 * n - 2; k++) {
        for (int r1 = max(0, k - (n - 1)); r1 <= min(n - 1, k); r1++) {
            for (int r2 = max(0, k - (n - 1)); r2 <= min(n - 1, k); r2++) {
                int c1 = k - r1, c2 = k - r2;
                if (grid[r1][c1] == -1 || grid[r2][c2] == -1) continue;

                int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];
                int prev = -1e9;
                for (int dr1 : {0, -1}) {
                    for (int dr2 : {0, -1}) {
                        int pr1 = r1 + dr1, pr2 = r2 + dr2;
                        if (pr1 >= 0 && pr2 >= 0) {
                            prev = max(prev, dp[k - 1][pr1][pr2]);
                        }
                    }
                }
                if (prev >= 0) dp[k][r1][r2] = prev + cherries;
            }
        }
    }
    return max(0, dp[2 * n - 2][n - 1][n - 1]);
}
```

### Approach 3: Space-Optimized 2D Rolling Tabulation ($\mathcal{O}(N^3)$ Time, $\mathcal{O}(N^2)$ Space)
```cpp
int cherryPickupSpaceOpt(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<int>> dp(n, vector<int>(n, -1e9));
    dp[0][0] = grid[0][0];

    for (int k = 1; k <= 2 * n - 2; k++) {
        vector<vector<int>> next_dp(n, vector<int>(n, -1e9));
        for (int r1 = max(0, k - (n - 1)); r1 <= min(n - 1, k); r1++) {
            for (int r2 = max(0, k - (n - 1)); r2 <= min(n - 1, k); r2++) {
                int c1 = k - r1, c2 = k - r2;
                if (grid[r1][c1] == -1 || grid[r2][c2] == -1) continue;

                int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];
                int best_prev = -1e9;
                for (int dr1 : {0, -1}) {
                    for (int dr2 : {0, -1}) {
                        int pr1 = r1 + dr1, pr2 = r2 + dr2;
                        if (pr1 >= 0 && pr2 >= 0)
                            best_prev = max(best_prev, dp[pr1][pr2]);
                    }
                }
                if (best_prev >= 0) next_dp[r1][r2] = best_prev + cherries;
            }
        }
        dp = move(next_dp);
    }
    return max(0, dp[n - 1][n - 1]);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Recursion Overhead | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **Top-Down Memoization (Current)** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^3)$ | $\mathcal{O}(N)$ recursion | Low | **Sparse grids with many obstacles / Fast interview coding** |
| **Bottom-Up 3D Tabulation** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^3)$ | None (Iterative) | Medium | Eliminating stack overflow risk |
| **Space-Optimized 2D DP** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^2)$ | None (Iterative) | Medium | **Production memory-constrained environments** |
| **Min-Cost Max-Flow (MCMF)** | $\mathcal{O}(K \cdot V \log V)$ | $\mathcal{O}(V + E)$ | None (Graph) | High | Generalized $K \ge 3$ agents |

---

## Pitfalls & Code Bugs to Avoid
1. **Coordinate Typo in Bounds Checking**:
   - Passing `isValid(newR1, newC1, newR1, newC2)` instead of `newR2` validates $r_1$ twice while letting $r_2$ escape bounds checks, causing out-of-bounds array reads.
2. **Double-Counting Cherries on Identical Cells**:
   - When both agents occupy $(r_1, c_1)$ and $(r_2, c_2)$ with $r_1 = r_2$ (and consequently $c_1 = c_2$), only add $grid[r_1][c_1]$ once. Adding both counts the single cherry twice.
3. **Invalid Path Sentinel Value**:
   - Returning `0` or `-1` for invalid paths allows unreachable paths hitting obstacles to falsely combine with valid cherry pickups. Always return a sufficiently large negative value like `-1e9`.
4. **Greedy Forward-Backward Decoupling Fallacy**:
   - Assuming you can run Dijkstra or standard DP once from $(0, 0) \to (N-1, N-1)$, zero out picked cells, and run it again backwards. Paths are mutually dependent; they must be resolved simultaneously.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^3)$
  - Total states are $(r_1, c_1, r_2)$ where $0 \le r_1, c_1, r_2 < N$. Since $c_2 = r_1 + c_1 - r_2$, there are at most $N \times N \times N = N^3$ reachable states. Each state evaluates $2 \times 2 = 4$ transitions in $\mathcal{O}(1)$ time. Overall time is $\mathcal{O}(N^3)$ (for $N \le 50$, $50^3 = 125,000$ operations, running in $< 15$ ms).
- **Space Complexity**: $\mathcal{O}(N^3)$ Auxiliary Space
  - Memoization table `dp[51][51][51]` stores $N^3$ integer states, plus $\mathcal{O}(N)$ recursion call stack depth (compressible to $\mathcal{O}(N^2)$ auxiliary space using step-by-step 2D rolling arrays).
