# Number of Subarrays with Sum At Most K

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of $N$ non-negative integers and an integer $K$, count the total number of contiguous subarrays whose elements sum to at most $K$ ($\sum \le K$).
- **Core Pattern**: **Variable-Size Sliding Window (Two Pointers) with Monotonic Subarray Counting**.
  - **Monotonicity Invariant**: Because all elements are non-negative ($nums[i] \ge 0$), expanding the window rightwards monotonically increases the sum, and contracting from the left monotonically decreases the sum.
  - For each `end`:
    1. **Expand**: Add `nums[end]` to `curr_sum`.
    2. **Contract**: While `start <= end && curr_sum > K`, subtract `nums[start]` from `curr_sum` and advance `start++`.
    3. **Count**: Any subarray starting at index $s \in [start, end]$ and ending at `end` has sum $\le curr\_sum \le K$. The number of such valid subarrays ending at `end` is exactly `end - start + 1`.
    4. Accumulate: `res += (end - start + 1)`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Trip Segment Promo Fare Capping)**: "Uber Rider Growth runs a promotion: any contiguous sequence of completed trips where the combined fare is at most $\$K$ is eligible for an instant rider cashback rebate. Given a driver's daily trip fare logs, compute the total count of qualifying contiguous trip segments."
- 🏢 **Meta (Feed Impression Ad Budget Windows)**: "Meta Ads engine evaluates continuous chains of feed impressions. An advertiser's micro-budget allows running consecutive ads as long as their cumulative CPM cost does not exceed $K$. Calculate the total number of valid continuous impression intervals."
- 🔍 **Google (RPC Micro-batch Latency Budget)**: "Google Cloud Spanner pipelines batch consecutive read/write database operations into atomic RPC transactions. A transaction is admitted only if the cumulative estimated latency sum is at most $K$ ms. Count all valid continuous transaction batches."
- 📦 **Amazon (Automated Warehouse Conveyor Weight Limit)**: "Amazon Fulfillment robotic sorting trays lift contiguous sequences of packages from a conveyor belt. The mechanical arm has a maximum payload limit of $K$ kg. Determine the number of valid package subsegments the arm can safely pick up."

---

## Key Edge Cases to Speak Out Loud
- **$K = 0$**: If all elements are positive ($> 0$), result is $0$. If the array contains zeros, zero-subarrays are valid and counted.
- **Individual Element $> K$**: When `nums[end] > K`, the while-loop shrinks `start` all the way to `end + 1`. The window size becomes `end - (end + 1) + 1 = 0`, correctly contributing 0 subarrays.
- **Large Result Overflow ($N = 10^5$)**: Maximum possible subarrays is $\frac{N(N+1)}{2} \approx 5 \times 10^9$, which exceeds 32-bit signed integer limits. Both `res` and `curr_sum` must be `long long` (64-bit).
- **All Elements Equal to $0$**: Any subarray has sum $0 \le K$. Total subarrays $= \frac{N(N+1)}{2}$.
- **Non-negative vs Negative Integers (Crucial Assumption)**: State clearly out loud: *"This $\mathcal{O}(N)$ sliding window approach requires $nums[i] \ge 0$. If negative numbers exist, the sum is non-monotonic and requires $\mathcal{O}(N \log N)$ Prefix Sum + Fenwick Tree / Merge Sort."*

---

## Follow-up Questions (Round 2)
1. **How do you use this to solve Exact Sum $K$ (`Count(Sum == K)`)?**
   - *Answer*: Using the fundamental At-Most subtraction identity:
     $$\text{Count}(\text{Sum} == K) = \text{Count}(\text{Sum} \le K) - \text{Count}(\text{Sum} \le K - 1)$$
     This avoids complex two-pointer edge cases when multiple zeros are present.
2. **What if we want the count of subarrays with sum in range $[L, R]$?**
   - *Answer*: Apply the same principle:
     $$\text{Count}(L \le \text{Sum} \le R) = \text{Count}(\text{Sum} \le R) - \text{Count}(\text{Sum} \le L - 1)$$
3. **What if the array contains negative numbers ($nums[i] \in [-10^5, 10^5]$) (LeetCode 327 / Count of Range Sum)?**
   - *Answer*: Sliding window fails. Maintain prefix sums $P[i]$. We need pairs $(i, j)$ with $i < j$ such that $P[j] - P[i] \le K \implies P[i] \ge P[j] - K$. Solve via **Coordinate Compression + Fenwick Tree (BIT)** or **Divide & Conquer (Merge Sort)** in $\mathcal{O}(N \log N)$ time.
4. **What if the condition is Product $\le K$ rather than Sum (LeetCode 713)?**
   - *Answer*: Identical sliding window structure with `curr_prod *= nums[end]`, shrink with `curr_prod /= nums[start++]` while `curr_prod > K`, and add `end - start + 1`.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does adding `end - start + 1` count all valid subarrays ending at `end` without duplication?**
  - *A*: Every subarray is uniquely identified by its starting and ending index pair `(s, end)`. Since the sum from `start` to `end` is $\le K$ and all elements are non-negative, any sub-segment starting at $s \in [start, end]$ and ending at `end` has a sum $\le curr\_sum \le K$. There are precisely `end - start + 1` such start indices. Since every subarray has a unique ending index `end`, summing across all `end` partitions the solution space with zero double-counting.
- **Q: What is the time complexity if `nums[i]` contains $0$s? Does the while loop hang?**
  - *A*: No. When `nums[start] == 0`, `curr_sum -= 0` does not change `curr_sum`, but `start++` advances the pointer. Since `start` and `end` strictly increment up to $N$ times, the total time remains bounded by $2N \implies \mathcal{O}(N)$.
- **Q: Why can't we use standard Two Pointers directly for `Count(Sum == K)` when $0$s are present?**
  - *A*: Zeros create ambiguities where multiple different `start` indices produce the exact same sum $K$ for a fixed `end`. Shrinking the window greedily would miss valid combinations. Converting to `Count(Sum <= K) - Count(Sum <= K - 1)` completely bypasses this ambiguity in $\mathcal{O}(N)$ clean code.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Variable Sliding Window ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal & Standard)
```cpp
long long countSubarraysSumAtMostK(const vector<int>& nums, long long k) {
    if (k < 0) return 0;
    int n = nums.size();
    long long curr_sum = 0, total = 0;
    int start = 0;

    for (int end = 0; end < n; end++) {
        curr_sum += nums[end];
        while (start <= end && curr_sum > k) {
            curr_sum -= nums[start];
            start++;
        }
        total += (end - start + 1);
    }
    return total;
}
```

### Approach 2: Prefix Sum + Binary Search ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Parallelizable)
```cpp
long long countSubarraysBinarySearch(const vector<int>& nums, long long k) {
    if (k < 0) return 0;
    int n = nums.size();
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + nums[i];

    long long total = 0;
    for (int i = 1; i <= n; i++) {
        // pref[j] - pref[i-1] <= k  =>  pref[j] <= pref[i-1] + k
        long long target = pref[i - 1] + k;
        auto it = upper_bound(pref.begin() + i, pref.end(), target);
        int count = (it - pref.begin()) - i;
        total += count;
    }
    return total;
}
```

### Approach 3: Fenwick Tree / Merge Sort ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Works with Negative Numbers)
```cpp
// General solution when nums[i] can be negative: Count pairs (i, j) with P[j] - P[i] <= K
long long countWithNegativesMergeSort(vector<long long>& pref, int left, int right, long long k) {
    if (left >= right) return 0;
    int mid = left + (right - left) / 2;
    long long count = countWithNegativesMergeSort(pref, left, mid, k) +
                      countWithNegativesMergeSort(pref, mid + 1, right, k);

    int j = mid + 1;
    for (int i = left; i <= mid; i++) {
        while (j <= right && pref[j] - pref[i] <= k) j++;
        count += (j - (mid + 1));
    }
    inplace_merge(pref.begin() + left, pref.begin() + mid + 1, pref.begin() + right + 1);
    return count;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Negative Numbers? | Streaming Friendly? | Best Use Case |
|---|---|---|---|---|---|
| **Variable Sliding Window** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ❌ No ($nums[i] \ge 0$ only) | ✅ Yes | **FAANG Standard**: Non-negative array |
| **Prefix Sum + Binary Search** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ❌ No | ❌ No | Parallelized / GPU query execution |
| **Merge Sort / Fenwick Tree** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ✅ **Yes** | ❌ No | General arrays with negative values |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | ✅ Yes | ❌ No | Baseline unit testing |

---

## Pitfalls & Code Bugs to Avoid
1. **32-bit Integer Overflow**:
   - Total subarrays for $N = 10^5$ can reach $\approx 5 \times 10^9$. Failing to use `long long` for `res` causes signed integer overflow.
2. **Applying to Arrays with Negative Numbers**:
   - The sliding window contraction condition (`curr_sum > K`) assumes removing `nums[start]` reduces the sum. If `nums[start] < 0`, removing it increases the sum, breaking correctness.
3. **Underflowing when $K < 0$**:
   - If $K < 0$ and $nums[i] \ge 0$, no subarray can sum to $\le K$. Early return `0` prevents edge condition loops.
4. **Window Length Arithmetic**:
   - Valid window length ending at `end` is `(end - start + 1)`. Writing `end - start` misses one subarray per step.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ total. The pointer `end` moves from $0$ to $N - 1$. The pointer `start` only advances forward and never retreats ($\le N$ increments). Amortized $\mathcal{O}(1)$ per element.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space. Requires only scalar pointer and accumulator variables.
