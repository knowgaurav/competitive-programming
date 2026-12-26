# Largest Subgrid (Max Subsquare where Every Subgrid Sum $\le \text{maxSum}$)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times N$ matrix of non-negative integers and an upper threshold `maxSum`, find the maximum side length $S \in [0, N]$ such that **every** square subgrid of dimension $S \times S$ has a sum $\le \text{maxSum}$. If no $1 \times 1$ square fits, return `0`.
- **Core Pattern**: **Streaming 2D Prefix Sum (Inclusion-Exclusion) + Binary Search on Answer**.
  - **Streaming 2D Prefix Table**: Build the $(N + 1) \times (N + 1)$ 2D cumulative sum table directly as numbers are streamed in, avoiding storing the raw matrix:
    $$\text{pre}[i][j] = x + \text{pre}[i - 1][j] + \text{pre}[i][j - 1] - \text{pre}[i - 1][j - 1]$$
  - **$\mathcal{O}(1)$ Subgrid Sum Query**: For any top-left corner $(r, c)$ (0-indexed) and side length $S$:
    $$\text{sum}(r, c, S) = \text{pre}[r + S][c + S] - \text{pre}[r][c + S] - \text{pre}[r + S][c] + \text{pre}[r][c]$$
  - **Monotonic Feasibility Predicate**: In a non-negative grid, the maximum subgrid sum of size $S \times S$ is monotonically non-decreasing as $S$ increases. If any $S \times S$ subgrid exceeds `maxSum`, no larger side $S' > S$ can be valid. We binary search $S \in [1, N]$ in $\mathcal{O}(\log N)$ checks.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (H3 Hexagonal/Square Geo-Grid Surge Safety Ceiling)**: "Uber Marketplace divides a city into an $N \times N$ spatial grid where each cell represents active ride requests. Dispatch safety regulations mandate that *every* active sub-region of dimension $S \times S$ must have total request density $\le \text{maxSum}$ to prevent server throttling. Find the largest allowable sub-region dimension $S$."
- 🏢 **Meta (Data Center Server Rack Thermal Density Map)**: "Meta Infra manages an $N \times N$ array of compute servers. Cooling units can uniformly manage cluster zones of dimension $S \times S$ only if *every* possible $S \times S$ subgrid generates heat dissipation $\le \text{maxSum}$. Find the maximum uniform zone size $S$ that can be safely scheduled without local thermal throttling."
- 🔍 **Google (Borg Cluster Node Memory Burst Allocations)**: "Google Borg orchestrator organizes server resources in an $N \times N$ topology. Find the maximum square cluster size $S \times S$ such that *every* contiguous subgrid has total concurrent memory consumption $\le \text{maxSum}$."
- 📦 **Amazon (Automated Warehouse Kiva Storage Pod Weight Bounds)**: "Amazon Fulfillment center uses an $N \times N$ robotic floor grid where each bin holds inventory weights. An automated gantry crane can safely lift any contiguous $S \times S$ square batch of storage pods only if *no* $S \times S$ square exceeds load capacity $\text{maxSum}$. Compute the maximum safe batch size $S$."

---

## Key Edge Cases to Speak Out Loud
- **$1 \times 1$ Exceeds `maxSum`**: If any single cell $> \text{maxSum}$, even $S = 1$ is invalid $\to$ returns `0`.
- **Entire $N \times N$ Grid Fits ($S = N$)**: If the sum of the entire $N \times N$ matrix is $\le \text{maxSum}$, the function returns $N$.
- **Streaming Input Memory Optimization**: Streaming values directly into `pre[i][j]` eliminates the need to allocate `grid[N][N]`, saving $\mathcal{O}(N^2)$ memory and improving CPU cache locality.
- **Large Sum Integer Overflow**: For $N = 1000$ and values up to $10^9$, cumulative sums reach $10^{15}$, requiring 64-bit integers (`long long` in C++).
- **Early Termination in `allSquaresFit`**: As soon as any subgrid of size $S \times S$ exceeds `maxSum`, immediately return `false` without checking the remaining coordinates.

---

## Follow-up Questions (Round 2)
1. **What if the grid contains negative values?**
   - *Answer*: Monotonicity breaks because larger subgrids could contain negative numbers that reduce the sum. Binary search fails; we must evaluate side lengths linearly or apply 2D Kadane / Sliding Window techniques.
2. **How does this variant ("EVERY subgrid $\le \text{maxSum}$") differ from ("EXISTS a subgrid $\le \text{maxSum}$")?**
   - *Answer*: 
     - *Every fits*: Predicate returns `false` if `squareSum > maxSum`, `true` if all fit. Valid sides form a prefix $[0, 1, \dots, S_{max}]$, so binary search finds the upper bound.
     - *Exists one*: Predicate returns `true` if `squareSum <= maxSum` for any subgrid. If elements are non-negative, the minimum sum of size $S$ is also monotonic.
3. **Can we support online cell updates with queries?**
   - *Answer*: Rebuilding 2D prefix sums takes $\mathcal{O}(N^2)$ per update. Use a **2D Binary Indexed Tree (2D Fenwick Tree)** or **2D Segment Tree** for $\mathcal{O}(\log^2 N)$ point updates and rectangle sum queries.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: How does the 2D Inclusion-Exclusion formula query rectangle sums in $\mathcal{O}(1)$?**
  - *A*: $\text{pre}[i][j]$ stores the sum of submatrix from $(0,0)$ to $(i-1, j-1)$. For top-left $(r, c)$ and side $S$:
    $$\text{sum} = \text{pre}[r + S][c + S] - \text{pre}[r][c + S] - \text{pre}[r + S][c] + \text{pre}[r][c]$$
    The top region and left region are subtracted, and their doubly subtracted intersection (top-left) is added back.
- **Q: Why is streaming into `pre` better than reading into `grid` then computing `pre`?**
  - *A*: Reading into `pre` on the fly uses only $(N + 1)^2$ integers instead of $2 \times N^2$, halving memory usage and reducing memory bus latency by half.
- **Q: What is the total time complexity?**
  - *A*: 2D Prefix sum build takes $\mathcal{O}(N^2)$. Binary search makes $\log_2(N)$ iterations. In each iteration, scanning $(N - S + 1)^2 \le N^2$ subgrids takes $\mathcal{O}(N^2 \cdot 1)$. Total runtime is $\mathcal{O}(N^2 \log N)$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Streaming 2D Prefix Sum + Binary Search ($\mathcal{O}(N^2 \log N)$ Time, $\mathcal{O}(N^2)$ Space - Optimal)
```cpp
int largestSubgrid(int N, int maxSum, const vector<vector<int>>& grid) {
    vector<vector<long long>> pre(N + 1, vector<long long>(N + 1, 0));
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            pre[i][j] = grid[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
        }
    }

    auto allSquaresFit = [&](int side) {
        for (int r = 0; r + side <= N; r++) {
            for (int c = 0; c + side <= N; c++) {
                long long sum = pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
                if (sum > maxSum) return false; // Early exit on first violation
            }
        }
        return true;
    };

    int lo = 1, hi = N, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (allSquaresFit(mid)) {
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
int largestSubgridLinear(int N, int maxSum, const vector<vector<long long>>& pre) {
    for (int side = N; side >= 1; side--) {
        bool ok = true;
        for (int r = 0; r + side <= N && ok; r++) {
            for (int c = 0; c + side <= N; c++) {
                long long sum = pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
                if (sum > maxSum) { ok = false; break; }
            }
        }
        if (ok) return side;
    }
    return 0;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Early Exit? | Best Use Case |
|---|---|---|---|---|
| **2D Prefix Sum + Binary Search** | $\mathcal{O}(N^2 \log N)$ | $\mathcal{O}(N^2)$ | **Yes** (on first breach) | **FAANG Standard**: Fast & handles $N \le 2000$ |
| **Linear Side Scan + 2D Prefix** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^2)$ | **Yes** | When grid contains negative values |
| **Brute Force Quadruple Loop** | $\mathcal{O}(N^5)$ | $\mathcal{O}(1)$ | No | Small matrices ($N \le 25$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Top-Left Addition in Query**: Forgetting `+ pre[r][c]` in Inclusion-Exclusion calculates inaccurate rectangle sums.
2. **Loop Boundary Off-by-One**: Using `r + side < N` skips the last valid row and column. Must be `r + side <= N`.
3. **Integer Overflow**: Prefix sums can exceed $2^{31} - 1$; use `long long` for `pre` and all sum variables.
4. **Flipping the Binary Search Condition**: In "every square fits", `allSquaresFit == true` means side `mid` is valid $\to$ search higher with `lo = mid + 1`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2 \log N)$ total time ($\mathcal{O}(N^2)$ streaming 2D prefix table build + $\mathcal{O}(\log N)$ binary search steps, each checking subgrids in $\mathcal{O}(N^2)$ with early exit).
- **Space Complexity**: $\mathcal{O}(N^2)$ Auxiliary Space for the $(N + 1) \times (N + 1)$ prefix sum table (zero raw grid allocation).
