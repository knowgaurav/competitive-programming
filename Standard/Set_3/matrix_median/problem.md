# Matrix Median (Row-wise Sorted Matrix)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times M$ matrix where each row is sorted in non-decreasing order and $N \times M$ is odd, find the median value of the matrix (the element at index $\lfloor (N \cdot M) / 2 \rfloor$ in the overall sorted sequence).
- **Core Pattern**: **Binary Search on Value Range** combined with **Binary Search per Row (`std::lower_bound`)**. Instead of flattening and sorting the matrix in $\mathcal{O}(NM \log(NM))$, we binary search the search space $[V_{\min}, V_{\max}]$ and count elements strictly less than candidate $mid$ in $\mathcal{O}(N \log M)$ time per iteration.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Shift Duration Median across City Zones)**: "Uber tracks driver active shift durations organized by $N$ geographic regions (rows), where each region's data is pre-sorted chronologically (columns). Find the median shift duration across all regions without merging the massive regional database tables."
- 🏢 **Meta (Latency Distribution in Sharded Clusters)**: "Meta monitors microservice API end-to-end request latencies partitioned across $N$ backend servers, with each server reporting sorted latency buckets. Find the overall median P50 latency across all shards in sub-linear spatial memory."
- 🔍 **Google (Distributed Search Term Score Median)**: "Google's distributed search engine indexes document relevance scores across $N$ machines where scores on each machine are ordered. Compute the global median score without aggregating all document scores into a single machine."
- 📦 **Amazon (Warehouse Package Weight Median)**: "Amazon fulfillment centers log package weights across $N$ conveyor belts, where each belt outputs package weights in sorted order. Find the median package weight across all conveyor belts to calibrate automated sorting arms."

---

## Key Edge Cases to Speak Out Loud
- **$1 \times 1$ Matrix**: Single element; binary search range `low` and `high` collapse immediately to `a[0][0]`.
- **Single Row ($N = 1$) or Single Column ($M = 1$)**: Algorithm degrades gracefully to standard binary search on a 1D array.
- **Duplicate Values**: Matrix contains many repeated numbers (e.g., all 5s). Algorithm must correctly handle element counts with `lower_bound` / `upper_bound` without getting stuck in infinite loops.
- **Extreme Value Ranges ($V_{\min} = -10^9, V_{\max} = 10^9$)**: Potential integer overflow when calculating `(low + high) / 2`. Always use `low + (high - low) / 2`.
- **Even Number of Total Elements ($N \times M$ is even)**: Clarify with interviewer if median is the average of two middle elements or the lower median.

---

## Follow-up Questions (Round 2)
1. **How to optimize the initial search space $[low, high]$?**
   - *Answer*: Compute `low = min(a[i][0])` and `high = max(a[i][M-1])` across all $N$ rows in $\mathcal{O}(N)$ time rather than using arbitrary fixed bounds like $[1, 10^6]$ or $[-10^9, 10^9]$.
2. **What if the matrix is sorted both row-wise AND column-wise (Young Tableau / Matrix Search)?**
   - *Answer*: We can count elements $\le mid$ in $\mathcal{O}(N + M)$ time per binary search step using a staircase traversal from top-right `(0, M-1)` to bottom-left `(N-1, 0)`, reducing overall time complexity to $\mathcal{O}((N + M) \log(\text{Range}))$.
3. **What if data is too large for memory (Streaming Median)?**
   - *Answer*: Use two heaps (Max-Heap for lower half, Min-Heap for upper half) or dynamic bucket count / quantile approximation algorithms.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we use `lower_bound` instead of `upper_bound` when counting elements?**
  - *A*: `lower_bound` counts elements strictly less than `mid`. The target condition is `count <= (N*M - 1) / 2`. The largest candidate `mid` satisfying this condition is guaranteed to be an element present in the matrix. Alternatively, using `upper_bound` counts elements $\le mid$ with condition `count < (N*M + 1) / 2`.
- **Q: Why are we guaranteed that the resulting `res` actually exists in the matrix?**
  - *A*: The predicate "number of elements strictly less than $X$ is $\le \lfloor (N \cdot M) / 2 \rfloor$" is monotonic. The value threshold where the count jumps occurs exactly at values present in the matrix, so binary search converges on an actual matrix entry.
- **Q: Can we solve this using a Priority Queue / Min-Heap instead?**
  - *A*: Yes. Push the first element of each row into a Min-Heap of size $N$. Pop $k = \lfloor (N \cdot M) / 2 \rfloor + 1$ times, inserting the next column element from the popped row. Time complexity is $\mathcal{O}(NM \log N)$ with $\mathcal{O}(N)$ extra space.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Binary Search on Search Space ($\mathcal{O}(N \log M \log(\text{Range}))$ Optimal)
```cpp
int medianBinarySearch(vector<vector<int>>& a) {
    int N = a.size(), M = a[0].size();
    int low = INT_MAX, high = INT_MIN;
    for (int i = 0; i < N; i++) {
        low = min(low, a[i][0]);
        high = max(high, a[i][M - 1]);
    }
    int limit = (N * M - 1) / 2;
    int res = low;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cnt = 0;
        for (int i = 0; i < N; i++) {
            cnt += lower_bound(a[i].begin(), a[i].end(), mid) - a[i].begin();
        }
        if (cnt <= limit) {
            res = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return res;
}
```

### Approach 2: Min-Heap $K$-Way Merge ($\mathcal{O}(NM \log N)$)
```cpp
int medianHeap(vector<vector<int>>& a) {
    int N = a.size(), M = a[0].size();
    int target = (N * M) / 2 + 1;
    // {value, row, col}
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    for (int i = 0; i < N; i++) pq.push({a[i][0], i, 0});
    int val = 0;
    while (target--) {
        auto top = pq.top(); pq.pop();
        val = top[0];
        int r = top[1], c = top[2];
        if (c + 1 < M) pq.push({a[r][c + 1], r, c + 1});
    }
    return val;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Stack Risk | Best Use Case |
|---|---|---|---|---|
| **Binary Search on Value Range** | $\mathcal{O}(N \cdot \log M \cdot \log(\text{Range}))$ | $\mathcal{O}(1)$ | None | Optimal when Range is bounded ($10^6 / 10^9$) & $N, M$ are large |
| **Min-Heap $K$-way Merge** | $\mathcal{O}((N \cdot M) \log N)$ | $\mathcal{O}(N)$ | None | Best when $N \cdot M$ is small or streaming $N$ sorted arrays |
| **Flatten & Sort (Naive)** | $\mathcal{O}(NM \log(NM))$ | $\mathcal{O}(NM)$ | Heap Allocation | Quick baseline script, small matrices |

---

## Pitfalls & Code Bugs to Avoid
1. **Hardcoding Fixed Bounds**: Using arbitrary bounds like `high = 1e6` when matrix values can be up to $10^9$ or negative leads to incorrect results. Dynamically initialize `low = min(a[i][0])` and `high = max(a[i][M-1])`.
2. **Integer Overflow in Mid**: Writing `mid = (low + high) / 2` causes signed integer overflow when `high + low > INT_MAX`. Use `mid = low + (high - low) / 2`.
3. **Off-by-One in Counter**: Confusing `lower_bound` (elements `< mid`) with `upper_bound` (elements $\le mid$) and adjusting the boundary condition incorrectly.
4. **Infinite Binary Search Loops**: Using `low < high` without proper `low = mid + 1` / `high = mid - 1` adjustments when searching integer ranges.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \cdot \log M \cdot \log(\text{Range}))$, where $N$ is the number of rows, $M$ is the number of columns, and $\text{Range} = V_{\max} - V_{\min}$. For 32-bit integers, $\log(\text{Range}) \le 32$, making this effectively $\mathcal{O}(32 \cdot N \log M)$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space as binary search operates in-place on existing matrix bounds.
