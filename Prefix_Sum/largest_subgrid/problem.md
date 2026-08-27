# Largest Subgrid (Max Subsquare with Sum Threshold / 2D Prefix Sum + Binary Search)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times N$ matrix of integers and an upper threshold $K$, find the maximum dimension $\text{side} \in [0, N]$ of a square subgrid such that a subgrid of size $\text{side} \times \text{side}$ has sum $\le K$.
- **Core Pattern**: **2D Prefix Sum (Inclusion-Exclusion) + Binary Search on Side Length**.
  - **2D Prefix Sum**: Build an $(N + 1) \times (N + 1)$ 2D cumulative sum table $\text{pre}$ in $\mathcal{O}(N^2)$ time:
    $$\text{pre}[i][j] = \text{grid}[i - 1][j - 1] + \text{pre}[i - 1][j] + \text{pre}[i][j - 1] - \text{pre}[i - 1][j - 1]$$
  - **$\mathcal{O}(1)$ Subgrid Sum Query**: For any top-left corner $(r, c)$ and side length $S$:
    $$\text{sum}(r, c, S) = \text{pre}[r + S][c + S] - \text{pre}[r][c + S] - \text{pre}[r + S][c] + \text{pre}[r][c]$$
  - **Binary Search on Answer**: Subgrid sum is monotonic with respect to `side` for non-negative grids. Binary search on $\text{side} \in [1, N]$ in $\mathcal{O}(\log N)$ iterations, checking feasibility in $\mathcal{O}(N^2)$ per step.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (H3 Geo-Grid Cluster Capacity Allocation)**: "Uber Marketplace divides a metro region into an $N \times N$ spatial grid where each cell represents active rider demand. Find the largest square dispatch zone $\text{side} \times \text{side}$ whose total active driver capacity/demand does not exceed the emergency dispatch budget $K$."
- 🏢 **Meta (Data Center Server Rack Heat Density Map)**: "Meta Infra manages an $N \times N$ grid of server CPU thermal sensors. Cooling systems can safely manage thermal squares of size $\text{side} \times \text{side}$ only if total heat dissipation remains $\le K$. Determine the maximum cluster footprint that can be safely scheduled without overheating."
- 🔍 **Google (Image Satellite Convolution Heatmap Filter / Vision AI)**: "Google Earth processing pipelines apply convolutional square kernels across $N \times N$ terrain elevation data. Find the largest square terrain tile whose total elevation variance or reflectance integral stays within threshold $K$."
- 📦 **Amazon (Automated Warehouse Kiva Storage Grid Weight Capacity)**: "Amazon Fulfillment center uses an $N \times N$ automated floor storage matrix where each cell holds package weights. Robotic lift pods can safely hoist a contiguous square zone of storage pods of dimension $\text{side} \times \text{side}$ only if total lifted weight is $\le K$. Find the maximum safe lifting side length."

---

## Key Edge Cases to Speak Out Loud
- **$K = 0$ or No Valid Subgrid**: If every single cell has weight $> K$, no square can be formed $\to$ returns `0`.
- **Full Grid Valid ($\text{side} = N$)**: If the sum of the entire $N \times N$ grid is $\le K$, the function returns $N$.
- **1-Based Zero Padding**: Creating `pre` of size $(N + 1) \times (N + 1)$ with initial 0s avoids index-out-of-bounds checks for boundary coordinates $r = 0, c = 0$.
- **Large Value Integer Overflow**: For $N = 1000$ and cell values up to $10^9$, full matrix sum reaches $10^{15}$, requiring 64-bit integers (`long long` in C++).
- **Variant Clarification (ALL vs AT LEAST ONE)**: Clarify whether the condition requires *every* subgrid of size `side` to be $\le K$ (Amazon OA version: `max_sum <= K`) or *at least one* subgrid to be $\le K$ (`min_sum <= K`).

---

## Follow-up Questions (Round 2)
1. **What if the grid contains negative numbers?**
   - *Answer*: Monotonicity breaks because adding cells can decrease the total sum. Binary search on side length is no longer valid. You must check side lengths linearly or use 2D Kadane / Sliding Window techniques.
2. **Can we support real-time dynamic cell updates online?**
   - *Answer*: Static 2D Prefix Sum requires $\mathcal{O}(N^2)$ to rebuild on each update. Use a **2D Binary Indexed Tree (2D Fenwick Tree)** or **2D Segment Tree with 2D Quadtree** to support $\mathcal{O}(\log^2 N)$ point updates and range sum queries.
3. **What if we want arbitrary rectangular subgrids $H \times W$ instead of squares?**
   - *Answer*: Iterate over all pairs of top and bottom rows $(r_1, r_2)$ in $\mathcal{O}(N^2)$, compress column sums into a 1D array, and apply standard 1D Two Pointers / Prefix Sum with Hash Set in $\mathcal{O}(N)$ per row pair $\to \mathcal{O}(N^3)$ total time (LeetCode 363).

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: How is the 2D Inclusion-Exclusion formula derived?**
  - *A*: Let $(0,0)$ to $(r_2, c_2)$ be area $A_{all}$. Subtract top area $(0,0)$ to $(r_1 - 1, c_2)$ and left area $(0,0)$ to $(r_2, c_1 - 1)$. The top-left corner $(0,0)$ to $(r_1 - 1, c_1 - 1)$ was subtracted twice, so we add it back once: $\text{sum} = \text{pre}[r_2][c_2] - \text{pre}[r_1 - 1][c_2] - \text{pre}[r_2][c_1 - 1] + \text{pre}[r_1 - 1][c_1 - 1]$.
- **Q: Why is Binary Search valid for this problem?**
  - *A*: For a matrix of non-negative elements, any subgrid of side $S+1$ contains subgrids of side $S$. If no subgrid of side $S$ has sum $\le K$, then no subgrid of side $> S$ can have sum $\le K$. This monotonic predicate allows $\mathcal{O}(\log N)$ binary search.
- **Q: What is the exact overall time complexity?**
  - *A*: Precomputing `pre` takes $\mathcal{O}(N^2)$. Binary search takes $\log_2(N)$ iterations. In each iteration, scanning all $(N - \text{side} + 1)^2 \le N^2$ subgrids takes $\mathcal{O}(N^2 \cdot 1)$. Total time is $\mathcal{O}(N^2 \log N)$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D Prefix Sum + Binary Search on Side Length ($\mathcal{O}(N^2 \log N)$ Time, $\mathcal{O}(N^2)$ Space - Optimal)
```cpp
int maxSubgridSizeBinarySearch(const vector<vector<int>>& grid, int K) {
    int n = grid.size();
    vector<vector<long long>> pre(n + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            pre[i][j] = grid[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
        }
    }

    auto canForm = [&](int side) {
        for (int r = 0; r + side <= n; r++) {
            for (int c = 0; c + side <= n; c++) {
                long long sum = pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
                if (sum <= K) return true;
            }
        }
        return false;
    };

    int lo = 1, hi = n, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canForm(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}
```

### Approach 2: Linear Side Length Scan with 2D Prefix Sum ($\mathcal{O}(N^3)$ Time, $\mathcal{O}(N^2)$ Space)
```cpp
int maxSubgridSizeLinear(const vector<vector<int>>& grid, int K) {
    int n = grid.size();
    vector<vector<long long>> pre(n + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            pre[i][j] = grid[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];

    for (int side = n; side >= 1; side--) {
        for (int r = 0; r + side <= n; r++) {
            for (int c = 0; c + side <= n; c++) {
                long long sum = pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
                if (sum <= K) return side;
            }
        }
    }
    return 0;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Monotonicity Required? | Best Use Case |
|---|---|---|---|---|
| **2D Prefix Sum + Binary Search** | $\mathcal{O}(N^2 \log N)$ | $\mathcal{O}(N^2)$ | **Yes** (non-negative) | **FAANG Standard**: Fast, scalable ($N \le 2000$) |
| **Linear Side Scan + 2D Prefix Sum** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^2)$ | No | When grid contains negative values |
| **Brute Force Quadruple Loop** | $\mathcal{O}(N^5)$ | $\mathcal{O}(1)$ | No | Tiny grids ($N \le 20$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Incorrect Sign in 2D Query**: Using `- pre[r][c]` instead of `+ pre[r][c]` (the doubly-subtracted region must be added back).
2. **Boundary Loop Condition**: Using `r + side < N` instead of `r + side <= N` (misses the bottom-most and right-most subgrids).
3. **32-Bit Integer Overflow**: Subgrid sums can reach $10^{15}$; prefix sum matrix and sum variables must use `long long`.
4. **Coordinate Confusion**: Remember that `pre` has dimensions $(N + 1) \times (N + 1)$, so 0-indexed cell $(r, c)$ maps to 1-indexed $(r + 1, c + 1)$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2 \log N)$ ($\mathcal{O}(N^2)$ to build the 2D prefix table + $\mathcal{O}(\log N)$ binary search iterations with $\mathcal{O}(N^2)$ validation each).
- **Space Complexity**: $\mathcal{O}(N^2)$ Auxiliary Space for the $(N + 1) \times (N + 1)$ 2D prefix table.
