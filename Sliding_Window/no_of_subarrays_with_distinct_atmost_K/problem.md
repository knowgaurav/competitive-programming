# Number of Subarrays with At Most K Distinct Elements

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `nums` of length $N$ and an integer $K$, count the total number of contiguous subarrays that contain at most $K$ distinct elements ($\text{distinct}(sub) \le K$).
- **Core Pattern**: **Variable-Size Sliding Window (Two Pointers) with Frequency Hash Map & Monotonic Subarray Counting**.
  - **Subset Monotonicity Invariant**: If a window $[start, end]$ contains $\le K$ distinct elements, then **every** subarray $[s, end]$ starting at $s \in [start, end]$ and ending at $end$ also contains at most $K$ distinct elements (as any inner subsegment is a subset of the elements in $[start, end]$).
  - For each `end`:
    1. **Expand**: Increment `freq[nums[end]]`.
    2. **Contract**: While `freq.size() > K`, decrement `freq[nums[start]]`. If count reaches $0$, erase `nums[start]` from `freq`. Advance `start++`.
    3. **Count**: Add `end - start + 1` to `res`.
- **Master Reduction Formula**:
  $$\text{Count}(\text{Exact } K \text{ Distinct}) = \text{Count}(\text{At Most } K \text{ Distinct}) - \text{Count}(\text{At Most } (K - 1) \text{ Distinct})$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Multi-Zone Shift Diversity Capping)**: "Uber Fleet Operations evaluates driver trips to prevent driver exhaustion from navigating unfamiliar territories. A shift subsegment is compliant if the sequence of pickup locations spans at most $K$ distinct zones. Given a driver's daily trip log, count all compliant continuous trip subsegments."
- 🏢 **Meta (Feed Topical Diversity Window Auditing)**: "Meta Feed ranking algorithm monitors user engagement across continuous post views. A browsing session interval is classified as 'topically focused' if it contains at most $K$ unique topic hashtags. Calculate the total number of topically focused continuous viewing intervals."
- 🔍 **Google (Distributed Microservice Log Batching)**: "Google Cloud logging aggregates distributed RPC trace logs. A batch processor can serialize a contiguous sequence of RPC calls into a low-overhead trace buffer if the batch touches at most $K$ distinct backend service endpoints. Count all valid log chunks."
- 📦 **Amazon (Conveyor Bin Packing Diversity Limit)**: "Amazon Fulfillment robotic sorting bins package contiguous conveyor runs. To ensure ergonomic sorting without needing more than $K$ distinct shelf slots at the packaging bay, count all continuous conveyor sequences containing at most $K$ distinct SKU categories."

---

## Key Edge Cases to Speak Out Loud
- **$K = 0$**: No distinct elements allowed $\implies$ return $0$ immediately.
- **$K \ge N$ or $K \ge \text{unique}(nums)$**: Every single subarray in the array is valid $\implies$ total count is $\frac{N(N+1)}{2}$.
- **All Elements Identical (`[5, 5, 5, 5]`)**: Only 1 distinct element overall; for any $K \ge 1$, all subarrays are valid $\implies \frac{N(N+1)}{2}$.
- **All Elements Distinct (`[1, 2, 3, 4]`)**: Window expands up to size $K$, then slides while maintaining size $K$.
- **32-Bit Integer Overflow ($N = 10^5$)**: Maximum possible valid subarrays is $\frac{N(N+1)}{2} \approx 5 \times 10^9$; `res` must be a 64-bit integer (`long long`).
- **Erase on Zero Frequency**: Forgetting to remove keys when count drops to $0$ leaves `freq.size()` bloated, corrupting window validity.

---

## Follow-up Questions (Round 2)
1. **How do you solve Subarrays with EXACTLY $K$ Distinct Integers (LeetCode 992)?**
   - *Answer*: Compute `countAtMostK(nums, K) - countAtMostK(nums, K - 1)`. This avoids complicated two-pointer prefix tracking.
2. **Can we achieve $\mathcal{O}(N)$ deterministic time without hash collision overhead?**
   - *Answer*: If array values are bounded ($nums[i] \le 10^6$), use a flat direct vector `vector<int> freq(max_val + 1, 0)` with a dedicated integer `distinct_count`. This eliminates dynamic hash overhead and avoids hash collision vulnerabilities.
3. **What if the stream is infinite and data arrives in real time?**
   - *Answer*: The sliding window only maintains state for the current active window of at most $K + 1$ keys. Memory is strictly $\mathcal{O}(K)$, making it streamable.
4. **How do you solve this for character strings (Longest Substring with At Most K Distinct Characters - LeetCode 340)?**
   - *Answer*: Maintain a fixed-size array `freq[256]` or `freq[26]` and track `max_len = max(max_len, end - start + 1)` instead of summing counts.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does adding `end - start + 1` correctly count all valid subarrays ending at `end`?**
  - *A*: If the window $[start, end]$ contains at most $K$ distinct elements, then any contiguous subsegment starting at index $s$ where $start \le s \le end$ and ending at $end$ is a subset of $[start, end]$. A subset of at most $K$ distinct elements cannot contain more than $K$ distinct elements. There are exactly $end - start + 1$ choices for $s$. Since every subarray has a unique ending index `end`, summing over all `end` partitions the total count without any duplication or omission.
- **Q: Why is `freq.erase(culprit)` required when frequency drops to 0?**
  - *A*: `std::unordered_map::size()` returns the number of distinct keys currently stored. If `freq[culprit]` becomes $0$ but remains in the map, `freq.size()` continues to count it as a distinct key, resulting in an artificially inflated distinct count.
- **Q: How does the Exact $K$ reduction `AtMost(K) - AtMost(K - 1)` work mathematically?**
  - *A*: The set of subarrays with *at most* $K$ distinct elements is the disjoint union of subarrays with *at most* $K - 1$ distinct elements and subarrays with *exactly* $K$ distinct elements. Therefore, $|\text{Exact}(K)| = |\text{AtMost}(K)| - |\text{AtMost}(K - 1)|$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sliding Window + Hash Map ($\mathcal{O}(N)$ Time, $\mathcal{O}(K)$ Space - Standard & Optimal)
```cpp
long long countAtMostKHashMap(const vector<int>& nums, int k) {
    if (k <= 0) return 0;
    int n = nums.size();
    unordered_map<int, int> freq;
    long long total = 0;
    int start = 0;

    for (int end = 0; end < n; end++) {
        freq[nums[end]]++;
        while (start <= end && (int)freq.size() > k) {
            int val = nums[start];
            if (--freq[val] == 0) freq.erase(val);
            start++;
        }
        total += (end - start + 1);
    }
    return total;
}
```

### Approach 2: Sliding Window + Direct Array & Counter ($\mathcal{O}(N)$ Deterministic Time, $\mathcal{O}(\max V)$ Space - Fastest Execution)
```cpp
long long countAtMostKDirectArray(const vector<int>& nums, int k, int max_val) {
    if (k <= 0) return 0;
    int n = nums.size();
    vector<int> freq(max_val + 1, 0);
    int distinct = 0, start = 0;
    long long total = 0;

    for (int end = 0; end < n; end++) {
        if (freq[nums[end]]++ == 0) distinct++;
        while (distinct > k) {
            if (--freq[nums[start]] == 0) distinct--;
            start++;
        }
        total += (end - start + 1);
    }
    return total;
}
```

### Approach 3: Three Pointers Single-Pass for Exact $K$ ($\mathcal{O}(N)$ Time, $\mathcal{O}(K)$ Space)
```cpp
// Counts EXACTLY K distinct subarrays in a single pass without running twice
long long countExactKSinglePass(const vector<int>& nums, int k) {
    int n = nums.size();
    unordered_map<int, int> freq;
    int start_near = 0, start_far = 0;
    long long total = 0;

    for (int end = 0; end < n; end++) {
        freq[nums[end]]++;
        while ((int)freq.size() > k) {
            if (--freq[nums[start_near]] == 0) freq.erase(nums[start_near]);
            start_near++;
            start_far = start_near;
        }
        if ((int)freq.size() == k) {
            while (freq[nums[start_near]] > 1) {
                freq[nums[start_near]]--;
                start_near++;
            }
            total += (start_near - start_far + 1);
        }
    }
    return total;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Large Values ($10^9$)? | Streaming Friendly? | Best Use Case |
|---|---|---|---|---|---|
| **Sliding Window + Hash Map** | $\mathcal{O}(N)$ avg | $\mathcal{O}(K)$ | ✅ Yes | ✅ Yes | **FAANG Standard Solution** |
| **Sliding Window + Direct Array**| $\mathcal{O}(N)$ worst-case | $\mathcal{O}(\max V)$ | ❌ No ($V \le 10^6$) | ✅ Yes | Maximum competitive execution speed |
| **Three Pointers (Exact $K$)** | $\mathcal{O}(N)$ | $\mathcal{O}(K)$ | ✅ Yes | ❌ No | When asked for single-pass Exact $K$ |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(K)$ | ✅ Yes | ❌ No | Sanity checks on small test arrays |

---

## Pitfalls & Code Bugs to Avoid
1. **Forgetting to Erase Key on Zero Count**:
   - `freq[culprit]--` does not remove the key from `unordered_map`. If count reaches $0$ and the key is not erased, `freq.size()` continues to count it as distinct.
2. **Missing `K <= 0` Guard**:
   - When calling `countAtMostK(nums, K - 1)` for $K = 1$, the parameter passed is $0$. Without `if (k <= 0) return 0;`, the while-loop condition `freq.size() > 0` misbehaves.
3. **32-Bit Integer Overflow**:
   - For $N = 10^5$, result can exceed $2 \times 10^9$. `res` must always be `long long`.
4. **Window Length Arithmetic**:
   - Number of valid subarrays is `end - start + 1`. Using `end - start` misses one subarray per step.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ total. The pointer `end` scans through the array once ($0$ to $N - 1$). The pointer `start` increments at most $N$ times across the entire runtime. Hash map operations take $\mathcal{O}(1)$ average time.
- **Space Complexity**: $\mathcal{O}(K)$ Auxiliary Space. The hash map stores at most $K + 1$ distinct keys at any point during execution.
