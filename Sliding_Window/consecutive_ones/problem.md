# Max Consecutive Ones III (Longest Continuous 1s with at most K Flips)

## Problem Summary & Core Pattern
- **Problem**: Given a binary array `nums` of length $N$ and an integer $K$, find the maximum score defined as the length of the longest contiguous subsegment consisting entirely of $1$s after flipping at most $K$ zeros to ones.
- **Core Pattern**: **Variable-Size Sliding Window (Two Pointers)**.
  - Reframe the problem: *Find the longest contiguous subarray `[start, end]` that contains at most $K$ zeros.*
  - Maintain a running count `count_zeroes` within window `[start, end]`.
  - For each element `nums[end]`:
    1. **Expand**: If `nums[end] == 0`, increment `count_zeroes`.
    2. **Contract**: While `count_zeroes > K`, if `nums[start] == 0`, decrement `count_zeroes`, then advance `start++`.
    3. **Update**: Update `max_len = max(max_len, end - start + 1)`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver On-Time Rating Continuity Streak)**: "Uber Driver Operations tracks ride timeliness logs (`1` for on-time pickup, `0` for traffic delays). Drivers qualify for platinum tier incentives if their longest continuous streak of on-time rides—allowing for up to $K$ pardoned traffic delays—exceeds a milestone. Find the maximum eligible ride streak."
- 🏢 **Meta (Continuous Video Playback Quality Streak)**: "Instagram Reels video engine logs chunk streaming frames as smooth playback (`1`) or dropped frames (`0`). To report player Quality of Experience (QoE), compute the maximum continuous playback run possible if the client video decoder can interpolate across at most $K$ dropped frames."
- 🔍 **Google (Service Uptime SLA Compliance Window)**: "Google Cloud SRE monitors 1-minute server availability heartbeats (`1` for available, `0` for service degradation). Determine the longest operational uptime window possible given $K$ planned downtime exemptions under enterprise SLA agreements."
- 📦 **Amazon (Conveyor Automated Barcode Scanning Run)**: "Amazon Robotics conveyor cameras scan package barcodes (`1` for valid scan, `0` for optical read failure). Find the maximum continuous package stream that can pass without stopping the sorter, assuming secondary manual routing can handle at most $K$ misreads."

---

## Key Edge Cases to Speak Out Loud
- **$K = 0$**: No zeros can be flipped; the problem reduces to finding the maximum number of consecutive 1s.
- **$K \ge \text{count}(0)$ or $K \ge N$**: All zeros can be flipped into 1s; the answer is simply the entire array length $N$.
- **All 0s Array (`[0, 0, 0, 0]`)**: Can flip at most $K$ elements; output is $\min(K, N)$.
- **All 1s Array (`[1, 1, 1, 1]`)**: No flips needed; output is $N$.
- **$N = 1$**: Single element; returns $1$ if `nums[0] == 1` or $K \ge 1$, else $0$.
- **Alternating 0s and 1s (`[1, 0, 1, 0, 1]`) with $K = 1$**: Subarray spans between two non-adjacent ones, ensuring boundary index arithmetic `end - start + 1` correctly accounts for both endpoints.

---

## Follow-up Questions (Round 2)
1. **Can we achieve $\mathcal{O}(N)$ time with strict $\mathcal{O}(1)$ branch operations (Non-Shrinking Window)?**
   - *Answer*: Yes. Instead of while-loop shrinking, only shift `start++` by 1 whenever `count_zeroes > K`. The window size never decreases below the historical maximum. At the end of the iteration, `N - start` is the global maximum length.
2. **What if the stream is infinite and data arrives online (Streaming / Real-time)?**
   - *Answer*: Store only the **indices of zeros** in a `std::queue<int>` or `std::deque<int>` of maximum capacity $K$. When a new zero arrives and queue size exceeds $K$, pop the oldest zero index `old_idx` from the front and set `start = old_idx + 1`. Memory complexity is strictly $\mathcal{O}(K)$.
3. **What if flipping each zero has a variable cost $C_i$ and total budget is $B$?**
   - *Answer*: Expand window tracking `running_cost += C[end]`. When `running_cost > B`, shrink from `start` with `running_cost -= C[start++]`. Time remains $\mathcal{O}(N)$.
4. **How do you return the actual indices $[L, R]$ of the longest window instead of just the length?**
   - *Answer*: Maintain `best_start = 0, best_end = 0`. Whenever `end - start + 1 > max_len`, update `max_len = end - start + 1`, `best_start = start`, and `best_end = end`.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does the standard two-pointer while-loop run in $\mathcal{O}(N)$ despite the nested while-loop?**
  - *A*: **Aggregate Amortized Analysis**. The pointer `end` moves forward $N$ times. The pointer `start` only moves forward and never retreats, incrementing at most $N$ times across the entire algorithm execution. Total operations for both pointers combined is bounded by $2N \implies \mathcal{O}(N)$.
- **Q: How does the Non-Shrinking Window work without an inner while-loop?**
  - *A*: In the standard approach, we shrink the window back to a valid state (`count_zeroes <= K`). In the non-shrinking approach, if the window becomes invalid, we increment both `start` and `end` by 1. This preserves the window size at the maximum valid length discovered so far. When a larger valid window is encountered, `start` stays still while `end` advances, growing the window further.
- **Q: Can this problem be solved using Binary Search?**
  - *A*: Yes. Precompute the prefix sum of zeros: `pref[i]` = count of zeros in `nums[0..i]`. For each index $i$, binary search for the largest index $j$ such that `pref[j] - pref[i-1] <= K`. This runs in $\mathcal{O}(N \log N)$ time and $\mathcal{O}(N)$ space, which is useful if the search space is distributed across multiple compute nodes.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Standard Sliding Window ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal & Clean)
```cpp
int longestOnesStandard(const vector<int>& nums, int k) {
    int n = nums.size();
    int start = 0, max_len = 0, count_zeroes = 0;

    for (int end = 0; end < n; end++) {
        if (nums[end] == 0) count_zeroes++;

        while (count_zeroes > k) {
            if (nums[start] == 0) count_zeroes--;
            start++;
        }

        max_len = max(max_len, end - start + 1);
    }
    return max_len;
}
```

### Approach 2: Non-Shrinking Sliding Window ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Branchless / No Inner Loop)
```cpp
int longestOnesNonShrinking(const vector<int>& nums, int k) {
    int n = nums.size();
    int start = 0, end = 0;

    for (end = 0; end < n; end++) {
        if (nums[end] == 0) k--;
        if (k < 0) {
            if (nums[start] == 0) k++;
            start++;
        }
    }
    return end - start;
}
```

### Approach 3: Queue of Zero Indices ($\mathcal{O}(N)$ Time, $\mathcal{O}(K)$ Space - Streaming Friendly)
```cpp
int longestOnesQueue(const vector<int>& nums, int k) {
    int n = nums.size();
    queue<int> zero_indices;
    int start = 0, max_len = 0;

    for (int end = 0; end < n; end++) {
        if (nums[end] == 0) {
            zero_indices.push(end);
            if ((int)zero_indices.size() > k) {
                start = zero_indices.front() + 1;
                zero_indices.pop();
            }
        }
        max_len = max(max_len, end - start + 1);
    }
    return max_len;
}
```

### Approach 4: Prefix Sum + Binary Search ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Parallelizable)
```cpp
int longestOnesBinarySearch(const vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> pref_zeros(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref_zeros[i + 1] = pref_zeros[i] + (nums[i] == 0 ? 1 : 0);
    }

    int max_len = 0;
    for (int i = 1; i <= n; i++) {
        int target = pref_zeros[i - 1] + k;
        auto it = upper_bound(pref_zeros.begin() + i, pref_zeros.end(), target);
        int j = (it - pref_zeros.begin()) - 1;
        max_len = max(max_len, j - i + 1);
    }
    return max_len;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Simplicity | Streaming Friendly? | Best Use Case |
|---|---|---|---|---|---|
| **Standard Sliding Window** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | High | ✅ Yes | **FAANG Standard Interview Solution** |
| **Non-Shrinking Window** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Very High (3 lines) | ❌ No | Competitive programming speed |
| **Queue of Zero Indices** | $\mathcal{O}(N)$ | $\mathcal{O}(K)$ | Medium | ✅ Yes ($\mathcal{O}(K)$ buffer) | Online data streams where $N = \infty$ |
| **Prefix Sum + Binary Search**| $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | Medium | ❌ No | Multi-threaded / GPU batch processing |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Low | ❌ No | Sanity verification on small test suites |

---

## Pitfalls & Code Bugs to Avoid
1. **Window Size Length Off-by-One**:
   - For an inclusive 0-indexed window `[start, end]`, the length is `end - start + 1`. Using `end - start` undercounts by 1.
2. **Incorrect Zero Decrement on Contraction**:
   - Only decrement `count_zeroes` when `nums[start] == 0`. Unconditionally decrementing `count_zeroes` when advancing `start` corrupts the budget tracking.
3. **Updating `max_len` in an Invalid State**:
   - `max_len` must only be updated **after** the while-loop has restored the window invariant (`count_zeroes <= K`).
4. **Overcomplicating $K = 0$**:
   - Do not write special-case branches for $K = 0$; the standard sliding window logic handles $K = 0$ natively and correctly.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ total. The `end` pointer advances from $0$ to $N - 1$ ($N$ steps). The `start` pointer advances at most $N$ times across the entire run. Amortized $\mathcal{O}(1)$ work per element.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space. Requires only a few scalar counter and pointer variables.
