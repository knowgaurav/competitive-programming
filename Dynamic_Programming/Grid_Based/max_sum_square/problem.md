# Max Sum Square (Maximal Square of 1s in Binary Matrix)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times M$ binary matrix of `0`s and `1`s, find the maximum sum (area) of a square submatrix containing only `1`s.
- **Core Pattern**: **2D Dynamic Programming (Corner Extension / Min-of-Three Dependency)**.
  - Let $dp[i][j]$ represent the maximum side length of an all-1 square whose bottom-right corner ends at $(i, j)$.
  - **Recurrence**:
    $$dp[i][j] = \begin{cases} 1 + \min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]), & \text{if } grid[i][j] == 1 \\ 0, & \text{if } grid[i][j] == 0 \end{cases}$$
  - **Result**: Max sum / area $= (\max_{i, j} dp[i][j])^2$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Autonomous Fleet Staging & Vertiport Geofencing)**: "Uber Elevate / Autonomous fleet wants to designate a square drone vertiport / EV staging hub within an $N \times M$ city zone. Obstructed tiles are `0` and clear landing surfaces are `1`. Find the maximum square area of contiguous clear blocks available to construct the largest possible landing pad."
- 🏢 **Meta (Dense Canvas Ad Placement & Sticker Grids)**: "On Instagram Story canvas grids, certain pixel blocks are occupied by interactive stickers or user tags (`0`), while empty pixels are `1`. Find the largest square region of uninterrupted space to render a full-sized square sponsor banner without clipping any interactive elements."
- 🔍 **Google (Data Center Super-Pod Cluster Allocation)**: "Google Cloud data centers organize TPU server racks in an $N \times M$ grid. Due to high-speed optical torus wiring, a distributed AI training job requires a strictly square block of contiguous operational racks (`1` = healthy, `0` = maintenance). Find the maximum number of server nodes that can be bundled into a single square pod."
- 📦 **Amazon (Warehouse Robotics Pallet Buffer Zones)**: "Amazon fulfillment centers partition warehouse flooring into an $N \times M$ grid. Obstacles and support pillars are marked `0`, while open floor tiles are marked `1`. Autonomous Kiva mobile drives need a square assembly pad to stage robotic palletizers. Compute the maximum square area of unobstructed floor tiles."

---

## Key Edge Cases to Speak Out Loud
- **Matrix of All Zeros (`grid[i][j] == 0` everywhere)**: Handled cleanly; $dp[i][j]$ stays 0 for all cells $\implies res = 0$, area $= 0$.
- **Matrix of All Ones (`grid[i][j] == 1` everywhere)**: The maximum side length is limited by $\min(N, M) \implies$ area $= (\min(N, M))^2$.
- **Single Row ($1 \times M$) or Single Column ($N \times 1$)**: Any presence of `1` immediately bounds the max side length to `1` $\implies$ area $= 1$.
- **Disjoint / Isolated Ones**: When multiple `1`s exist but no $2 \times 2$ cluster of ones is present $\implies$ answer is $1 \times 1 = 1$.
- **Large Grid Dimensions ($N, M \le 1000$)**: Requires $\mathcal{O}(N \times M)$ time. $10^6$ operations easily executes within 100ms; integer overflow is avoided when squaring.

---

## Follow-up Questions (Round 2)
1. **Can you optimize the space complexity from $\mathcal{O}(N \times M)$ to $\mathcal{O}(M)$ or $\mathcal{O}(1)$?**
   - *Answer*: Since $dp[i][j]$ only depends on the previous row ($dp[i-1][j]$), the current row's left element ($dp[i][j-1]$), and the top-left diagonal ($dp[i-1][j-1]$), we can maintain a 1D array of size $M$ plus a single variable `prev` storing the top-left diagonal, reducing auxiliary space to $\mathcal{O}(M)$. If in-place mutation of the input matrix is permitted, we can directly update `grid[i][j]` for $\mathcal{O}(1)$ auxiliary space.
2. **What if the interviewer asks for the Largest RECTANGLE of 1s instead of Square?**
   - *Answer*: Convert each row into a histogram of consecutive vertical 1s up to that row ($heights[j] = grid[i][j] ? heights[j] + 1 : 0$), then execute the **Monotonic Stack (Largest Rectangle in Histogram)** algorithm per row in $\mathcal{O}(N \times M)$ total time and $\mathcal{O}(M)$ auxiliary space (LeetCode 85).
3. **What if cells contain arbitrary positive and negative weights, and we need the maximum sum square of ANY size?**
   - *Answer*: Construct a 2D Prefix Sum array in $\mathcal{O}(N \times M)$. Iterate through all candidate square side lengths $k \in [1, \min(N, M)]$ and evaluate all $(N - k + 1) \times (M - k + 1)$ subgrid sums in $\mathcal{O}(1)$ using 2D inclusion-exclusion in $\mathcal{O}(N \cdot M \cdot \min(N, M))$ time.
4. **What if the matrix is updated dynamically (cells flipped between 0 and 1)?**
   - *Answer*: Local DP state updates can propagate diagonally down-right. For fast dynamic point updates and range queries, use 2D Fenwick trees or 2D Range Trees / Quadtrees.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does taking the minimum of THREE neighbors (`top`, `left`, `top-left`) guarantee a valid all-1 square?**
  - *A*: If cell $(i, j)$ is to be the bottom-right corner of a square of size $k$, then:
    1. The region ending at $(i-1, j)$ must be an all-1 square of size at least $k-1$.
    2. The region ending at $(i, j-1)$ must be an all-1 square of size at least $k-1$.
    3. The region ending at $(i-1, j-1)$ must also be an all-1 square of size at least $k-1$.
    If any one of these three fails to reach size $k-1$, at least one zero exists in the $k \times k$ subgrid. Taking the minimum identifies the exact bottleneck limiting expansion.
- **Q: Why do we separate the first row and first column initialization?**
  - *A*: Boundary cells cannot expand upwards or leftwards; their maximum square side length is strictly bounded by their own value ($grid[i][0]$ or $grid[0][j]$). Handling them as base cases prevents out-of-bounds index lookups at `i - 1` and `j - 1`.
- **Q: What is the trade-off of the $\mathcal{O}(1)$ in-place grid mutation approach?**
  - *A*: Modifying the input grid directly saves memory allocation, but it violates functional immutability, creates race conditions in concurrent/multi-threaded microservices, and corrupts input data if callers need the original binary grid intact.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D Dynamic Programming ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space - Canonical Standard)
```cpp
int maximalSquare2D(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size(), max_side = 0;
    vector<vector<int>> dp(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                if (i == 0 || j == 0) {
                    dp[i][j] = 1;
                } else {
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                }
                max_side = max(max_side, dp[i][j]);
            }
        }
    }
    return max_side * max_side;
}
```

### Approach 2: 1D Rolling Array DP ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(M)$ Space - Space-Optimized)
```cpp
int maximalSquare1D(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size(), max_side = 0, prev = 0;
    vector<int> dp(m, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int temp = dp[j];
            if (grid[i][j] == 1) {
                if (i == 0 || j == 0) {
                    dp[j] = 1;
                } else {
                    dp[j] = 1 + min({dp[j], dp[j - 1], prev});
                }
                max_side = max(max_side, dp[j]);
            } else {
                dp[j] = 0;
            }
            prev = temp; // holds dp[i-1][j-1] for next column
        }
    }
    return max_side * max_side;
}
```

### Approach 3: 2D Prefix Sum + Binary Search on Side Length ($\mathcal{O}(N M \log(\min(N, M)))$ Time, $\mathcal{O}(N M)$ Space)
```cpp
// 1. Build 2D prefix sums: pref[i][j] = sum of rectangle (0,0) to (i,j)
// 2. Binary search on side length K in [1, min(N, M)]
// 3. For a fixed K, check if any K x K square has sum == K * K in O(1) via prefix sum.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | In-Place Safe? | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **2D Dynamic Programming** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | ✅ Yes (does not mutate input) | Low | **FAANG Standard Interview Solution** |
| **1D Rolling Array DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(M)$ | ✅ Yes | Medium | **High-memory constraint environments** |
| **In-Place Grid Mutation** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(1)$ | ❌ Mutates input | Low | Embedded systems / memory limits |
| **2D Prefix Sum + Binary Search** | $\mathcal{O}(N M \log(\min(N, M)))$ | $\mathcal{O}(N \times M)$ | ✅ Yes | High | Generalized arbitrary threshold subgrids |

---

## Pitfalls & Code Bugs to Avoid
1. **Returning Side Length Instead of Area (Sum)**:
   - The DP tracks maximum side length $k$. Forgetting to multiply $res \times res$ returns the dimension rather than the sum/area.
2. **Missing Diagonal State in 1D Space Optimization**:
   - In 1D DP, updating `dp[j]` overwrites $dp[i-1][j]$ before the next column can use it as $dp[i-1][j-1]$. Always preserve the overwritten cell in a `prev` variable.
3. **Forgetting to Reset `dp[j] = 0` on Zero Cells**:
   - In 1D rolling array optimization, if $grid[i][j] == 0$, you must explicitly set `dp[j] = 0`; otherwise, the stale value from the previous row persists.
4. **Boundary Condition Off-by-One**:
   - Indexing `i - 1` or `j - 1` without ensuring $i > 0$ and $j > 0$ triggers out-of-bounds segment faults.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$
  - Each cell in the $N \times M$ matrix is inspected and updated exactly once with $\mathcal{O}(1)$ constant arithmetic operations.
- **Space Complexity**: $\mathcal{O}(N \times M)$ Auxiliary Space
  - Storing the $N \times M$ 2D `dp` table (reducible to $\mathcal{O}(M)$ auxiliary space using 1D rolling buffer).
