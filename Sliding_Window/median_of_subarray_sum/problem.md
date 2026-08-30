# Median of Subarray Sums (K-th Smallest Subarray Sum)

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of length $N$ containing non-negative integers, compute the sum of every contiguous subarray. There are $M = \frac{N(N+1)}{2}$ such subarray sums. Find the **median** of all these subarray sums (the $\lceil M/2 \rceil$-th smallest sum in sorted order).
- **Core Pattern**: **Binary Search on Answer Space + Variable-Size Sliding Window Predicate**.
  - **Search Space**: The median sum must lie in the range $[\min(nums), \sum nums]$.
  - **Monotonic Predicate Function $f(X)$**: Count how many subarrays have a sum $\le X$. Because all $nums[i] \ge 0$, this count can be computed in $\mathcal{O}(N)$ using a Two-Pointer Sliding Window (`end - start + 1`).
  - **Binary Search**:
    - Let $k = \lfloor \frac{M + 1}{2} \rfloor$ be the median rank.
    - If $f(mid) \ge k$, $mid$ could be the answer; record `res = mid` and search the lower half `high = mid - 1`.
    - Else, search the upper half `low = mid + 1`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Median Driver Revenue Across All Trip Sub-Shifts)**: "Uber Driver Economics analyzes driver gross fares across a continuous shift of $N$ trips. Management wants to benchmark guaranteed hourly compensation by finding the median revenue earned across every possible contiguous trip sub-shift without generating $\mathcal{O}(N^2)$ subarrays in memory."
- 🏢 **Meta (Median Ad Viewership Duration Across Impression Windows)**: "Instagram Feed Ads engine logs watch time duration for $N$ consecutive ad impressions. To calibrate organic vs paid impression benchmarks, calculate the median aggregated watch time across all contiguous impression intervals."
- 🔍 **Google (Median Disk I/O Transfer Volume Across Batch Chunks)**: "Google Cloud BigQuery logs continuous bytes transferred for $N$ sequential disk reads. Compute the median data volume processed across all contiguous query sub-operations to calibrate distributed memory quotas."
- 📦 **Amazon (Median Package Conveyor Weight Across Delivery Batches)**: "Amazon Logistics sorts $N$ packages on a sorting lane. To calibrate autonomous forklift payload thresholds, find the median total weight across all possible contiguous batch selections of packages on the conveyor."

---

## Key Edge Cases to Speak Out Loud
- **$N = 1$**: Exactly $M = 1$ subarray; median is simply `nums[0]`.
- **Median Rank Definition**: Total subarrays $M = \frac{N(N+1)}{2}$. Median rank is $k = \frac{M + 1}{2}$ (1-indexed).
- **All Elements Equal (`[3, 3, 3]`)**: Subarray sums are `[3, 3, 3, 6, 6, 9]`. $M = 6, k = 3 \implies$ median is $3$.
- **64-Bit Integer Overflow**: For $N = 10^5$ and $nums[i] \approx 10^9$, $\sum nums \approx 10^{14}$ and $M \approx 5 \times 10^9$. All variables (`low`, `high`, `mid`, `curr_sum`, `total_subarrays`, `median_rank`) must be `long long`.
- **Non-Negative Assumption**: State out loud: *"The $\mathcal{O}(N)$ sliding window predicate requires $nums[i] \ge 0$. If negative values were allowed, the predicate would require $\mathcal{O}(N \log N)$ Merge Sort / Fenwick Tree."*

---

## Follow-up Questions (Round 2)
1. **How do you generalize this to find the $K$-th Smallest Subarray Sum (LeetCode 1918)?**
   - *Answer*: Exact same binary search framework: replace the target `median_rank` with arbitrary integer $K \in [1, \frac{N(N+1)}{2}]$.
2. **What if the array contains negative numbers ($nums[i] \in [-10^5, 10^5]$)?**
   - *Answer*: Sliding window fails because prefix sums are non-monotonic. In the predicate `countSubarraysWithSumAtMost(mid)`, use **Merge Sort** or **Fenwick Tree / Segment Tree** on prefix sums. Predicate time becomes $\mathcal{O}(N \log N)$, giving overall time $\mathcal{O}(N \log N \log(\sum |nums|))$.
3. **What if we want the $K$-th LARGEST Subarray Sum?**
   - *Answer*: The $K$-th largest subarray sum is identical to the $(M - K + 1)$-th smallest subarray sum where $M = \frac{N(N+1)}{2}$.
4. **When $K \ll M$ (e.g. Find Top 10 smallest subarray sums for huge $N$), can we do better than Binary Search?**
   - *Answer*: Use a **Min-Heap**: push initial single-element subarrays $(nums[i], i, i)$. Pop the minimum, and push the extended subarray $(sum + nums[j+1], i, j+1)$. Runs in $\mathcal{O}(K \log N)$ time and $\mathcal{O}(N)$ space.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does Binary Search on the answer space guarantee finding an actual subarray sum that exists in the array?**
  - *A*: The function $f(X) = \text{Count}(\text{Sum} \le X)$ is a monotonic step function. It only increases its value at points where $X$ equals an actual subarray sum. The smallest integer $X$ satisfying $f(X) \ge k$ must be a step boundary, which strictly corresponds to an authentic subarray sum.
- **Q: Why is generating and sorting all subarray sums unacceptable?**
  - *A*: There are $\frac{N(N+1)}{2} = \mathcal{O}(N^2)$ subarrays. Generating and sorting them requires $\mathcal{O}(N^2 \log N)$ time and $\mathcal{O}(N^2)$ memory. For $N = 10^5$, $N^2 = 10^{10}$ which will cause an instant Out-Of-Memory (OOM) and TLE. Binary Search uses $\mathcal{O}(1)$ space and runs in $\mathcal{O}(N \log(\sum nums))$.
- **Q: How many binary search iterations are performed in the worst case?**
  - *A*: Search space is $[0, \sum nums]$. For maximum sum $S \approx 10^{14}$, $\log_2(10^{14}) \approx 47$ iterations. Each iteration performs an $\mathcal{O}(N)$ scan. Total operations for $N = 10^5$ is $\approx 4.7 \times 10^6$, executing in $< 20$ ms.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Binary Search on Answer + Sliding Window ($\mathcal{O}(N \log(\sum nums))$ Time, $\mathcal{O}(1)$ Space - Optimal FAANG Standard)
```cpp
long long countAtMost(const vector<long long>& nums, long long target) {
    long long count = 0, curr = 0;
    int start = 0, n = nums.size();
    for (int end = 0; end < n; end++) {
        curr += nums[end];
        while (start <= end && curr > target) {
            curr -= nums[start++];
        }
        count += (end - start + 1);
    }
    return count;
}

long long medianOfSubarraySum(const vector<long long>& nums) {
    int n = nums.size();
    long long total_subarrays = (long long)n * (n + 1) / 2;
    long long k = (total_subarrays + 1) / 2;

    long long low = *min_element(nums.begin(), nums.end());
    long long high = accumulate(nums.begin(), nums.end(), 0LL);
    long long ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (countAtMost(nums, mid) >= k) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}
```

### Approach 2: Min-Heap K-Way Expansion ($\mathcal{O}(K \log N)$ Time, $\mathcal{O}(N)$ Space - Best when $K \ll N^2$)
```cpp
long long kthSmallestSubarraySumHeap(const vector<int>& nums, int k) {
    int n = nums.size();
    // {sum, {start, end}}
    priority_queue<pair<long long, pair<int, int>>, 
                   vector<pair<long long, pair<int, int>>>, 
                   greater<>> min_heap;

    for (int i = 0; i < n; i++) {
        min_heap.push({nums[i], {i, i}});
    }

    long long result = 0;
    for (int step = 0; step < k; step++) {
        auto [sum, range] = min_heap.top();
        min_heap.pop();
        result = sum;
        int i = range.first, j = range.second;
        if (j + 1 < n) {
            min_heap.push({sum + nums[j + 1], {i, j + 1}});
        }
    }
    return result;
}
```

### Approach 3: Brute Force Generation + Quickselect / Sort ($\mathcal{O}(N^2 \log N)$ Time, $\mathcal{O}(N^2)$ Space)
```cpp
long long medianSubarraySumBruteForce(const vector<int>& nums) {
    int n = nums.size();
    vector<long long> sums;
    sums.reserve((long long)n * (n + 1) / 2);

    for (int i = 0; i < n; i++) {
        long long cur = 0;
        for (int j = i; j < n; j++) {
            cur += nums[j];
            sums.push_back(cur);
        }
    }
    int mid_idx = ((int)sums.size() + 1) / 2 - 1;
    nth_element(sums.begin(), sums.begin() + mid_idx, sums.end());
    return sums[mid_idx];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles $N = 10^5$? | Handles Negative Values? | Best Use Case |
|---|---|---|---|---|---|
| **BS on Answer + Sliding Window** | $\mathcal{O}(N \log(\sum nums))$ | $\mathcal{O}(1)$ | ✅ Yes ($< 20$ ms) | ❌ No ($nums[i] \ge 0$) | **FAANG Standard Interview Solution** |
| **Min-Heap Expansion** | $\mathcal{O}(K \log N)$ | $\mathcal{O}(N)$ | Only if $K \le 10^6$ | ❌ No | When $K$ is small ($K \ll N^2$) |
| **BS on Answer + Merge Sort / BIT** | $\mathcal{O}(N \log N \log(\sum \|nums\|))$ | $\mathcal{O}(N)$ | ✅ Yes | ✅ **Yes** | When array contains negative numbers |
| **Brute Force + Nth-Element** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N^2)$ | ❌ No (OOM on $N > 2000$) | ✅ Yes | Small test verification ($N \le 1000$) |

---

## Pitfalls & Code Bugs to Avoid
1. **32-Bit Integer Overflow**:
   - $M = \frac{N(N+1)}{2}$ and the binary search range $\sum nums$ can exceed $2^{31} - 1$. Always use `long long`.
2. **Off-by-One in Binary Search Transition**:
   - When condition `count >= median_rank` is met, update `ans = mid; high = mid - 1;` to ensure we find the minimum valid value.
3. **Median Rank Indexing**:
   - For 1-based median rank, use `(total_subarrays + 1) / 2`. Using `total_subarrays / 2` selects the lower median on even counts.
4. **Assuming Sliding Window works for Negative Elements**:
   - State out loud to the interviewer that non-negativity is required for two-pointer monotonic sum contraction.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log(\sum nums))$ total. Binary search performs $\approx \log_2(\sum nums) \le 50$ iterations. Each iteration runs the $\mathcal{O}(N)$ two-pointer sliding window predicate.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space. Requires only a few scalar variables for binary search and window boundaries.
