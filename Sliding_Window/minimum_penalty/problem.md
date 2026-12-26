# Minimum Penalty (Minimum Distinct Elements in Window of Size D)

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of length $N$ and an integer $D$, find the minimum penalty (defined as the number of distinct elements) across all contiguous subarrays (windows) of fixed size $D$.
- **Core Pattern**: **Fixed-Size Sliding Window with Frequency Map / Direct Hash Array**.
  - Maintain a sliding window of size $D$ using two pointers `[start, end]`.
  - Maintain a frequency map `freq` of elements currently inside the window.
  - When sliding the window right by adding `nums[end]`:
    1. **Add Incoming**: Increment `freq[nums[end]]`.
    2. **Evict Outgoing**: If `end >= D`, decrement `freq[nums[start]]`. If the frequency reaches $0$, erase it from the map (or decrement a `distinct_count` tracker), then increment `start`.
    3. **Evaluate Window**: Once the full window of size $D$ is established (`end >= D - 1`), update `min_distinct = min(min_distinct, distinct_count)`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Shift Region Switching Minimization)**: "Uber Driver Fleet Operations logs the pickup zone IDs of $N$ consecutive trips assigned to a driver. Switching across too many different zones causes deadheading and fatigue. Find a continuous sequence of $D$ trips that minimizes the penalty (the count of distinct zone IDs) to recommend optimal shift breaks."
- 🏢 **Meta (Feed Diversity Balancing for Topical Ad Campaigns)**: "Meta Ads engine analyzes a user's chronological reel viewing history of length $N$. To maximize conversion for a specialized single-topic sponsor, find a continuous viewing streak of $D$ reels that contains the minimum number of distinct content categories."
- 🔍 **Google (Container Pod Affinity Batching)**: "Google Borg scheduler manages a pipeline of $N$ service tasks arriving sequentially. Packing $D$ consecutive tasks onto a single server rack incurs context-switch penalty proportional to the number of distinct service namespaces. Find the sequence of $D$ tasks that minimizes the namespace footprint."
- 📦 **Amazon (Conveyor Packing Box Variety Minimization)**: "Amazon Fulfillment packing stations process orders on a conveyor belt. To minimize the variety of packaging boxes an operator must keep within arm's reach, find a batch of $D$ consecutive packages requiring the fewest distinct box dimension classes."

---

## Key Edge Cases to Speak Out Loud
- **$D = 1$**: Every window of size 1 contains exactly 1 distinct element; the answer is always $1$.
- **$D = N$**: Exactly one window encompassing the entire array; the answer is the total number of unique elements in `nums`.
- **All Elements Identical (`[2, 2, 2, 2]`)**: Frequency of the single element is $D$, distinct count is $1$; minimum penalty is $1$.
- **All Elements Unique (`[1, 2, 3, 4]`)**: Every window of size $D$ has $D$ distinct elements; minimum penalty is $D$.
- **Large Array Values ($nums[i] \le 10^9$)**: Array values may not fit into direct-indexed array buffers; an `unordered_map` or coordinate compression is required.
- **Window Expiration Zero-Check**: When decrementing `freq[nums[start]]`, failing to erase or check for zero will leave ghost entries in `freq.size()`.

---

## Follow-up Questions (Round 2)
1. **What if we want to find the MAXIMUM distinct elements (maximum diversity) in a window of size $D$?**
   - *Answer*: Use the exact same fixed-size sliding window, but track `max_distinct = max(max_distinct, distinct_count)` instead of `min`.
2. **What if the values arrive in an infinite real-time stream with memory constraints?**
   - *Answer*: The sliding window only holds $D$ elements at any time. Memory is strictly $\mathcal{O}(D)$, making it completely streamable with fixed buffer size.
3. **What if the interviewer asks for range queries: minimum penalty in subarray $[L, R]$ for $Q$ queries?**
   - *Answer*: If queries are offline, use **Mo's Algorithm** in $\mathcal{O}((N + Q)\sqrt{N})$. If online, use a **Persistent Segment Tree** storing last-seen positions to query unique elements in $\mathcal{O}(\log N)$ per query.
4. **How do you optimize execution speed if numbers are within a bounded range $[1, 10^6]$?**
   - *Answer*: Replace `std::unordered_map` with a flat `vector<int> freq(MAX_VAL + 1, 0)` and a running integer `distinct_count`. This eliminates dynamic hash allocation and achieves 10x cache locality speedup.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is `freq.erase()` necessary when using `std::unordered_map`?**
  - *A*: `freq.size()` returns the number of keys stored in the hash map. If an element's count drops to $0$ and is not erased, `freq.size()` still counts that key as present, yielding an incorrect distinct count.
- **Q: How can we avoid map re-allocations and `erase()` overhead while still using a hash map?**
  - *A*: Maintain a separate integer counter `distinct_count`. Increment it when `freq[x] == 0` before inserting, and decrement it when `freq[x] == 1` before decrementing. Never call `erase()`.
- **Q: What is the worst-case time complexity of `std::unordered_map` in C++, and how do we defend against it?**
  - *A*: Anti-hash test cases can force all keys into the same bucket, degrading average $\mathcal{O}(1)$ operations to $\mathcal{O}(D)$, leading to $\mathcal{O}(N \cdot D)$ worst-case time. In competitive programming/production, use a custom splitmix64 hash or `std::vector` direct indexing.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sliding Window + Running Counter (`distinct_count`) ($\mathcal{O}(N)$ Time, $\mathcal{O}(D)$ Space - Optimal & Clean)
```cpp
int minPenaltyCounter(const vector<int>& nums, int d) {
    int n = nums.size();
    unordered_map<int, int> freq;
    int distinct_count = 0;
    int min_distinct = d;

    int start = 0;
    for (int end = 0; end < n; end++) {
        if (freq[nums[end]] == 0) {
            distinct_count++;
        }
        freq[nums[end]]++;

        if (end >= d) {
            freq[nums[start]]--;
            if (freq[nums[start]] == 0) {
                distinct_count--;
            }
            start++;
        }

        if (end >= d - 1) {
            min_distinct = min(min_distinct, distinct_count);
        }
    }
    return min_distinct;
}
```

### Approach 2: Sliding Window + Direct Frequency Array ($\mathcal{O}(N)$ Deterministic Time, $\mathcal{O}(\max V)$ Space - Fastest Execution)
```cpp
int minPenaltyDirectArray(const vector<int>& nums, int d, int max_val) {
    int n = nums.size();
    vector<int> freq(max_val + 1, 0);
    int distinct_count = 0;
    int min_distinct = d;

    for (int end = 0; end < n; end++) {
        if (freq[nums[end]]++ == 0) distinct_count++;

        if (end >= d) {
            if (--freq[nums[end - d]] == 0) distinct_count--;
        }

        if (end >= d - 1) {
            min_distinct = min(min_distinct, distinct_count);
        }
    }
    return min_distinct;
}
```

### Approach 3: Brute Force Evaluation ($\mathcal{O}((N - D + 1) \cdot D)$ Time, $\mathcal{O}(D)$ Space - Baseline)
```cpp
int minPenaltyBruteForce(const vector<int>& nums, int d) {
    int n = nums.size();
    int min_distinct = d;

    for (int i = 0; i <= n - d; i++) {
        unordered_set<int> unique_elements(nums.begin() + i, nums.begin() + i + d);
        min_distinct = min(min_distinct, (int)unique_elements.size());
    }
    return min_distinct;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Deterministic? | Cache Friendliness | Best Use Case |
|---|---|---|---|---|---|
| **Sliding Window + Running Counter** | $\mathcal{O}(N)$ avg | $\mathcal{O}(D)$ | No (Hash map) | Medium | **FAANG Standard**: Arbitrary large values ($10^9$) |
| **Sliding Window + Direct Array** | $\mathcal{O}(N)$ worst-case | $\mathcal{O}(\max V)$ | Yes | Very High (Sequential array) | Maximum performance when values $\le 10^6$ |
| **Sliding Window + `std::map`** | $\mathcal{O}(N \log D)$ | $\mathcal{O}(D)$ | Yes | Low | When elements must remain ordered |
| **Brute Force** | $\mathcal{O}(N \cdot D)$ | $\mathcal{O}(D)$ | Yes | High | Small inputs ($N, D \le 100$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Leaving Zero-Count Keys in Hash Map**:
   - If relying on `freq.size()`, failing to call `freq.erase(nums[start])` when count hits $0$ causes the map size to never decrease.
2. **Incorrect Window Size Initialization**:
   - Initializing `res = N` is safe, but `res = D` is tighter since no window of size $D$ can contain more than $D$ distinct elements.
3. **Off-by-One in Window Shift**:
   - Starting the eviction at `end >= D` ensures exactly $D$ elements are in the window before evicting the leftmost element `nums[start]`.
4. **Using 1-based indexing improperly**:
   - When checking if the first window is ready, check `end >= D - 1` for 0-indexed loops.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$. Each element enters the window once and leaves the window at most once. Hash map / array operations are $\mathcal{O}(1)$ amortized per element.
- **Space Complexity**: $\mathcal{O}(\min(D, U))$ Auxiliary Space, where $U$ is the number of distinct values in `nums`. The window holds at most $D$ elements at any given moment.
