# Number of Paths in Grid 2 (Paths with At Most K Obstacles / Budget DP)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times M$ grid where each cell is either empty (`0`) or contains an obstacle/toll (`1`), find the number of unique paths from $(0, 0)$ to $(N-1, M-1)$ moving only Right and Down such that the path encounters **at most $K$ obstacles**, modulo $10^9+7$.
- **Core Pattern**: **3D Grid Dynamic Programming with State Augmentation (Resource / Budget DP)**.
  - State: Let $dp[i][j][k]$ denote the number of distinct paths from $(0, 0)$ to $(i, j)$ containing **exactly** $k$ obstacles.
  - **Recurrence**:
    - If $grid[i][j] == 1$:
      $$dp[i][j][k] = (dp[i-1][j][k-1] + dp[i][j-1][k-1]) \pmod{10^9+7} \quad (\text{for } k \ge 1)$$
    - If $grid[i][j] == 0$:
      $$dp[i][j][k] = (dp[i-1][j][k] + dp[i][j-1][k]) \pmod{10^9+7} \quad (\text{for } k \ge 0)$$
  - **Base Case**:
    - At $(0, 0)$: if $grid[0][0] == 1$, $dp[0][0][1] = 1$ (provided $K \ge 1$); if $grid[0][0] == 0$, $dp[0][0][0] = 1$.
  - **Answer**:
    $$\text{Total Paths} = \sum_{k=0}^{K} dp[N-1][M-1][k] \pmod{10^9+7}$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Ride Dispatch with Toll Booth / Bottleneck Allowance)**: "An Uber driver navigates an $N \times M$ road grid from $(0, 0)$ to $(N-1, M-1)$ moving only south and east. Certain intersections have expensive congestion toll gantries (`1`). Riders are willing to pay for at most $K$ toll crossings on a trip. How many unique routes can the dispatch matching engine generate for the trip?"
- 🏢 **Meta (Feed Pipeline with Sponsored Ad Rate-Limiting)**: "In Meta's content delivery graph, items flow through a DAG grid from ingestion $(0, 0)$ to client feed $(N-1, M-1)$. Certain stages inject sponsored ad units (`1`). To ensure high user engagement, no path may inject more than $K$ sponsored units. Compute the total valid rendering sequences modulo $10^9+7$."
- 🔍 **Google (Fault-Tolerant Packet Routing with Degraded Switches)**: "In a Google data center spine-and-leaf matrix, packets traverse from ingress $(0, 0)$ to egress $(N-1, M-1)$. Due to hardware aging, certain switches have high packet drop probability (`1`). Forward error correction (FEC) can recover packets traversing at most $K$ degraded switches. Find the number of valid communication routes."
- 📦 **Amazon (Automated Warehouse Conveyor with Maintenance Rollers)**: "In an Amazon sortation center, parcels travel on an $N \times M$ conveyor grid from $(0, 0)$ to loading dock $(N-1, M-1)$. Some junctions have worn rollers (`1`) requiring sensor calibration. Safety policy limits any tote route to at most $K$ worn roller junctions. Find the total number of compliant routing paths."

---

## Key Edge Cases to Speak Out Loud
- **$K = 0$ with Obstacle at $(0, 0)$ or $(N-1, M-1)$**: If either the start or destination cell has $grid == 1$ and $K = 0$, the budget is immediately violated $\implies 0$ paths exist.
- **$K \ge N + M - 1$**: Any path from $(0, 0)$ to $(N-1, M-1)$ visits exactly $N + M - 1$ cells. If $K \ge N + M - 1$, obstacles never constrain the route, and the answer equals the unconstrained grid paths $\binom{N+M-2}{N-1} \pmod{10^9+7}$.
- **All Cells are Obstacles ($grid[i][j] == 1$ everywhere)**: Every valid path will encounter exactly $N + M - 1$ obstacles. If $K < N + M - 1$, result is $0$; otherwise, result is $\binom{N+M-2}{N-1} \pmod{10^9+7}$.
- **Single Row ($1 \times M$) or Single Column ($N \times 1$)**: Exactly one direct path exists. Output $1$ if the sum of obstacles along that single line is $\le K$, else $0$.
- **Modulo at Intermediate Additions**: Always add modulo after combining paths from top and left neighbors to prevent 64-bit integer overflow.

---

## Follow-up Questions (Round 2)
1. **How can you optimize the auxiliary space from $\mathcal{O}(N \cdot M \cdot K)$ to $\mathcal{O}(M \cdot K)$?**
   - *Answer*: Since computing row $i$ only accesses states from row $i-1$ and the current row $i$, we can compress the DP table into a 2D rolling buffer $dp[M][K+1]$, cutting auxiliary space by a factor of $N$.
2. **What if movement in all 4 directions is allowed and we want the SHORTEST path?**
   - *Answer*: If paths can move up/down/left/right, the problem is no longer a DAG. It transitions to **0-1 BFS / BFS on state $(r, c, k)$** (e.g., LeetCode 1293: *Shortest Path in a Grid with Obstacles Elimination*), where each state is visited at most once in $\mathcal{O}(N \cdot M \cdot K)$ time.
3. **What if cells have arbitrary non-negative tolls $w[i][j] \ge 0$ instead of binary values?**
   - *Answer*: The state remains $dp[i][j][w]$ where $w \le W$ is the cumulative toll, running in $\mathcal{O}(N \cdot M \cdot W)$. If $W$ is large, this is pseudo-polynomial (Constrained Shortest Path / 2D Knapsack).
4. **What if $N, M \le 10^5$ but obstacles are very sparse ($L \le 2000$)?**
   - *Answer*: Grid DP is $\mathcal{O}(N \cdot M \cdot K)$, which TLEs on $10^5 \times 10^5$. For sparse obstacles, sort the $L$ obstacles and use **Combinatorics + DP over obstacle pairs** using $\binom{\Delta r + \Delta c}{\Delta r}$ transitions in $\mathcal{O}(L^2 \cdot K)$ time.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why can't we use a 2D DP $dp[i][j]$ storing the minimum obstacles to reach $(i, j)$?**
  - *A*: We need the **total count of paths** satisfying the condition $\le K$, not just the existence of one optimal path. Two paths reaching $(i, j)$ with different obstacle counts both contribute valid branches forward. Collapsing the state destroys valid combinations.
- **Q: Why is the upper bound of $k$ in the inner loop bounded by $\min(K, i + j + 1)$?**
  - *A*: Any path from $(0, 0)$ to $(i, j)$ takes exactly $i + j + 1$ steps (cells). It is impossible to encounter more obstacles than the number of visited cells. Bounding $k \le \min(K, i + j + 1)$ avoids unreachable states.
- **Q: Why do we zero out the DP array explicitly inside `solve()` rather than relying on global initialization?**
  - *A*: In competitive programming and multi-test-case interview setups (e.g., Google/Codeforces `cin >> t`), global arrays retain dirty data from prior test cases. Re-zeroing up to $N, M, K$ prevents memory leaks between queries while avoiding the overhead of wiping the full MAXN buffer.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 3D Iterative Dynamic Programming ($\mathcal{O}(N \cdot M \cdot K)$ Time, $\mathcal{O}(N \cdot M \cdot K)$ Space - Standard Solution)
```cpp
int pathsWithObstacles3D(int N, int M, int K, vector<vector<int>>& grid) {
    vector<vector<vector<int>>> dp(N, vector<vector<int>>(M, vector<int>(K + 1, 0)));
    int start_cost = grid[0][0];
    if (start_cost <= K) dp[0][0][start_cost] = 1;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int cost = grid[i][j];
            for (int k = cost; k <= K; k++) {
                if (i > 0) dp[i][j][k] = (dp[i][j][k] + dp[i - 1][j][k - cost]) % 1000000007;
                if (j > 0) dp[i][j][k] = (dp[i][j][k] + dp[i][j - 1][k - cost]) % 1000000007;
            }
        }
    }
    int total = 0;
    for (int k = 0; k <= K; k++) total = (total + dp[N - 1][M - 1][k]) % 1000000007;
    return total;
}
```

### Approach 2: 2D Rolling Buffer DP ($\mathcal{O}(N \cdot M \cdot K)$ Time, $\mathcal{O}(M \cdot K)$ Space - Space Optimized)
```cpp
int pathsWithObstaclesRolling(int N, int M, int K, vector<vector<int>>& grid) {
    vector<vector<int>> dp(M, vector<int>(K + 1, 0));
    int start_cost = grid[0][0];
    if (start_cost <= K) dp[0][start_cost] = 1;

    for (int i = 0; i < N; i++) {
        vector<vector<int>> next_dp(M, vector<int>(K + 1, 0));
        for (int j = 0; j < M; j++) {
            int cost = grid[i][j];
            for (int k = cost; k <= K; k++) {
                if (i > 0) next_dp[j][k] = (next_dp[j][k] + dp[j][k - cost]) % 1000000007;
                if (j > 0) next_dp[j][k] = (next_dp[j][k] + next_dp[j - 1][k - cost]) % 1000000007;
            }
        }
        dp = move(next_dp);
    }
    int total = 0;
    for (int k = 0; k <= K; k++) total = (total + dp[M - 1][k]) % 1000000007;
    return total;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Call Stack Risk | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **3D DP Table (Static/Vector)** | $\mathcal{O}(N \cdot M \cdot K)$ | $\mathcal{O}(N \cdot M \cdot K)$ | None (Iterative) | Low | **Standard FAANG Coding Round** |
| **2D Rolling Buffer DP** | $\mathcal{O}(N \cdot M \cdot K)$ | $\mathcal{O}(M \cdot K)$ | None (Iterative) | Medium | **Strict Memory Limit ($< 64$ MB)** |
| **DFS + Memoization** | $\mathcal{O}(N \cdot M \cdot K)$ | $\mathcal{O}(N \cdot M \cdot K)$ | High ($\mathcal{O}(N + M)$ stack) | Medium | Sparse / Target-directed search |
| **Combinatorics + Sparse DP** | $\mathcal{O}(L^2 \cdot K)$ | $\mathcal{O}(L \cdot K)$ | None | High | Huge grids ($N, M \ge 10^5$) with few obstacles |

---

## Pitfalls & Code Bugs to Avoid
1. **Returning `dp[N-1][M-1][K]` Instead of the Sum**:
   - The question asks for paths with *at most* $K$ obstacles, not *exactly* $K$ obstacles. You must accumulate $\sum_{k=0}^K dp[N-1][M-1][k]$.
2. **Buffer Underflow on `k - 1`**:
   - When $grid[i][j] == 1$, accessing index $k - 1$ when $k = 0$ will crash or read garbage memory. Always guard with `k > 0` or start loop at `k = cost`.
3. **Dirty Multi-Test Case Global Memory**:
   - Reusing a large static 3D array across multiple test cases without re-zeroing causes previous test case counts to corrupt subsequent outputs.
4. **Ignoring Start Cell Obstacle Cost**:
   - If $grid[0][0] == 1$, the first step already consumes $1$ unit of budget. If $K = 0$, $dp[0][0][0]$ must remain $0$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M \times K)$
  - There are $N \times M \times (K + 1)$ states. Each state is populated via $\mathcal{O}(1)$ constant-time transitions from the top and left neighbors.
- **Space Complexity**: $\mathcal{O}(N \times M \times K)$ Auxiliary Space
  - Storing the 3D DP table (compressible to $\mathcal{O}(M \times K)$ using a 2D rolling buffer).
