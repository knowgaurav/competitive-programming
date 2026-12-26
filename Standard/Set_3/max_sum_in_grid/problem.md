# Maximum Sum Submatrix in a 2D Grid

## Problem Summary & Core Pattern
- **Problem**: Find the maximum sum among all non-empty contiguous rectangular submatrices in an $N \times M$ 2D grid containing positive and negative integers.
- **Core Pattern**: **2D Matrix Compression + 1D Kadane's Algorithm**. By fixing starting and ending boundaries along the smaller dimension $\min(N, M)$ and accumulating column/row sums into a 1D array, the 2D problem reduces to executing Kadane's $\mathcal{O}(K)$ algorithm across the larger dimension $\max(N, M)$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Geospatial Demand Heatmap Surge Optimization)**: "Uber Rides divides a metropolitan city into an $N \times M$ grid of spatial cells. Each cell contains net profitability score (driver fares minus traffic delays & fuel cost). Find the contiguous rectangular sub-region of cells that yields the maximum net profit for a targeted surge promotion."
- 🏢 **Meta (Feed Recommendation Bounding Box Engagement)**: "Meta's UI layout team places sponsored image/video posts on an $N \times M$ grid. Each grid cell has a user engagement delta (+/-). Find the contiguous grid rectangle that maximizes total engagement score."
- 🔍 **Google (Ad Impression Heatmap Maximum Revenue Sub-region)**: "Google Ads tracks user clicks on an $N \times M$ display ad matrix, where cells represent pixel regions with revenue values (positive for clicks, negative for ad-block skips). Find the optimal submatrix boundary to highlight for advertisers."
- 📦 **Amazon (Warehouse Floor Storage Profitability)**: "Amazon Robotics analyzes an $N \times M$ warehouse storage grid where each cell holds net revenue throughput (positive for high-demand items, negative for holding costs). Identify the contiguous sub-block of storage cells that maximizes net warehouse yield."

---

## Key Edge Cases to Speak Out Loud
- **All Negative Matrix**: If every grid entry is negative, initializing `curr_sum = 0` or `res = 0` incorrectly returns `0`. `res` must be initialized to `INT_MIN` or `-1e18`, and Kadane's algorithm must return the single least negative element.
- **$1 \times 1$ Matrix**: Single element; output is simply `grid[0][0]`.
- **Single Row ($N = 1$) or Single Column ($M = 1$)**: Algorithm degrades gracefully to standard 1D Kadane's algorithm in $\mathcal{O}(\max(N, M))$ time.
- **Highly Asymmetric Grid ($N \gg M$ or $M \gg N$)**: Choosing $\min(N, M)$ for the outer double loop optimizes runtime from $\mathcal{O}(N^2 M)$ to $\mathcal{O}(M^2 N)$ when $M < N$.
- **All Positive Matrix**: The optimal rectangle is the entire $N \times M$ grid.

---

## Follow-up Questions (Round 2)
1. **How do you return the exact 4 boundary coordinates `(r1, c1, r2, c2)` of the maximum submatrix?**
   - *Answer*: Track column start and end indices during 1D Kadane's algorithm (`start_col`, `end_col`) alongside the current outer row bounds `(i, j)`. Update global coordinate variables whenever a new maximum sum is recorded.
2. **What if we need the maximum submatrix sum $\le K$ (bounded max sum)?**
   - *Answer*: Replace 1D Kadane's algorithm with prefix sums of the 1D compressed array and use `std::set` with `lower_bound` to query $\text{pref}[r] - \text{pref}[l] \le K$ in $\mathcal{O}(\max(N, M) \log(\max(N, M)))$ time per row-pair.
3. **Can we achieve $\mathcal{O}(N^2)$ time for an $N \times N$ matrix?**
   - *Answer*: No known $\mathcal{O}(N^2)$ solution exists for arbitrary real numbers. The best known algorithm uses fast matrix multiplication variants running in $\mathcal{O}(N^3 / \sqrt{\log N})$ time.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why compress along $\min(N, M)$ instead of fixed rows?**
  - *A*: The outer loop pair evaluation takes $\mathcal{O}(D^2)$ iterations where $D$ is the compressed dimension. Selecting $D = \min(N, M)$ minimizes the outer loop count to $\frac{\min(N, M)(\min(N, M)+1)}{2}$, significantly speeding up non-square matrices ($N \gg M$ or $M \gg N$).
- **Q: Why does Kadane's algorithm work on the compressed 1D array?**
  - *A*: Summing cell values across rows $i \dots j$ for each column $k$ collapses the 2D slice $[i..j] \times [0..M-1]$ into a 1D array where each element represents the total sum of column $k$ between rows $i$ and $j$. Any 1D contiguous subarray in this array maps 1-to-1 to a 2D contiguous rectangle from $(i, \text{start\_col})$ to $(j, \text{end\_col})$.
- **Q: How does this compare to 2D Prefix Sums?**
  - *A*: 2D Prefix Sums allow $\mathcal{O}(1)$ query for a *known* submatrix boundary, but finding the maximum submatrix via brute-force checking all 4 coordinates requires $\mathcal{O}(N^2 M^2)$ time. Kadane's 1D compression reduces this to $\mathcal{O}(\min(N, M)^2 \cdot \max(N, M))$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Dimension-Optimized 2D Kadane's Compression ($\mathcal{O}(\min(N, M)^2 \cdot \max(N, M))$ - Optimal)
```cpp
int maxSubmatrixSum(vector<vector<int>>& grid) {
    int N = grid.size(), M = grid[0].size();
    int res = -1e18;
    int min_dim = min(N, M), max_dim = max(N, M);

    for (int i = 0; i < min_dim; i++) {
        vector<int> compressed(max_dim, 0);
        for (int j = i; j < min_dim; j++) {
            for (int k = 0; k < max_dim; k++) {
                compressed[k] += (N <= M ? grid[j][k] : grid[k][j]);
            }
            // 1D Kadane's Algorithm
            int curr = 0;
            for (int val : compressed) {
                curr += val;
                res = max(res, curr);
                if (curr < 0) curr = 0;
            }
        }
    }
    return res;
}
```

### Approach 2: 2D Prefix Sum Brute Force ($\mathcal{O}(N^2 M^2)$ Time, $\mathcal{O}(NM)$ Space)
```cpp
int maxSubmatrixPrefixSum(vector<vector<int>>& grid) {
    int N = grid.size(), M = grid[0].size();
    vector<vector<int>> P(N + 1, vector<int>(M + 1, 0));
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++)
            P[r + 1][c + 1] = grid[r][c] + P[r][c + 1] + P[r + 1][c] - P[r][c];

    int res = -1e18;
    for (int r1 = 0; r1 < N; r1++)
        for (int c1 = 0; c1 < M; c1++)
            for (int r2 = r1; r2 < N; r2++)
                for (int c2 = c1; c2 < M; c2++) {
                    int sum = P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
                    res = max(res, (long long)sum);
                }
    return res;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Negative Grid? | Best Use Case |
|---|---|---|---|---|
| **Optimized 2D Kadane's** | $\mathcal{O}(\min(N, M)^2 \cdot \max(N, M))$ | $\mathcal{O}(\max(N, M))$ | Yes | **Production / Optimal**: Standard solution for 2D grids |
| **2D Prefix Sum Brute Force** | $\mathcal{O}(N^2 M^2)$ | $\mathcal{O}(N \cdot M)$ | Yes | Small grids ($N, M \le 30$) / verification baseline |
| **Naive 6-Loop Brute Force** | $\mathcal{O}(N^3 M^3)$ | $\mathcal{O}(1)$ | Yes | Trivial sanity check |

---

## Pitfalls & Code Bugs to Avoid
1. **Kadane Initialization Bug for All-Negative Grids**: Setting `res = 0` or `curr_sum = 0` initially. If all grid entries are negative, `res` will incorrectly stay `0` instead of returning the least negative single cell. Initialize `res = -1e18` or `INT_MIN`.
2. **Index Mapping Confusion during Transposition**: Swapping indexing `grid[j][k]` vs `grid[k][j]` when $N > M$. Ensure `(N <= M ? grid[j][k] : grid[k][j])` is correctly oriented.
3. **Clearing Compressed Array**: Forgetting to reset `compressed_grid` to zero when changing the starting boundary `i`.
4. **Signed 32-Bit Integer Overflow**: Submatrix sums can overflow standard signed 32-bit `int` when grid values are large. Use `long long` for sums.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(\min(N, M)^2 \cdot \max(N, M))$ time.
- **Space Complexity**: $\mathcal{O}(\max(N, M))$ auxiliary space for 1D column compression array.
