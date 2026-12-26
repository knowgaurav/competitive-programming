# Longest Subarray with Distinct Elements (Longest Substring Without Repeating Characters)

## Problem Summary & Core Pattern
- **Problem**: Given an array of integers `nums` of length $N$, find the maximum length of a contiguous subarray consisting entirely of unique (distinct) elements (i.e., no element appears more than once in the subsegment).
- **Core Pattern**: **Variable-Size Sliding Window with Last-Seen Index Map (Jump-to-Index)**.
  - Maintain a hash map `last_seen[val]` storing the most recent 0-based index of each value.
  - Maintain window `[start, end]`.
  - For each `end`:
    1. **Jump**: If `nums[end]` was previously seen, update `start = max(start, last_seen[nums[end]] + 1)`. The `max()` ensures `start` never retreats backwards if the previous duplicate lies outside the current window.
    2. **Record Position**: Update `last_seen[nums[end]] = end`.
    3. **Update Answer**: `max_len = max(max_len, end - start + 1)`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Unique Passenger Pickup Corridor Matching)**: "Uber Pool Driver matches multiple consecutive rider pickups along an express airport corridor. To minimize confusion and passenger route conflicts, find the longest consecutive sequence of pickup requests where no two riders share the exact same drop-off zone ID."
- 🏢 **Meta (Feed Continuous Fresh Content Impression Streak)**: "Meta Feed ranking algorithm tracks the sequence of content creator IDs viewed by a user. To evaluate a user's organic discovery engagement, compute the maximum length of a continuous browsing session containing only unique creator IDs without any repeated creators."
- 🔍 **Google (RPC Unique Client Request Window)**: "Google Distributed Load Balancer receives a continuous log of incoming client IP hashes. To distinguish between distributed crawling patterns vs diverse natural traffic, determine the longest contiguous stream of incoming requests where every single request originated from a distinct client IP."
- 📦 **Amazon (Conveyor Distinct Category Packing Run)**: "Amazon Fulfillment conveyor robots sort packages into specialized diverse variety boxes. Find the maximum number of consecutive packages that can be bundled together such that every package belongs to a completely unique product category."

---

## Key Edge Cases to Speak Out Loud
- **$N = 0$ or $N = 1$**: Length is $0$ or $1$.
- **All Elements Distinct (`[1, 2, 3, 4, 5]`)**: Window expands smoothly from $start = 0$ to $end = N - 1$; result is $N$.
- **All Elements Identical (`[7, 7, 7, 7]`)**: On every step after index $0$, `start` jumps to `end`; result is $1$.
- **Duplicates at Boundaries (`[1, 2, 3, 4, 1]`)**: Duplicates occur at the extreme ends; window resets `start = 1`, resulting in maximum length $4$.
- **Stale Index Outside Current Window (`[1, 2, 3, 1, 2, 1]`)**: When encountering the third `1` at index 5, the first `1` (at index 0) must not pull `start` backwards. `start = max(start, ...)` guards against this.
- **Large & Negative Integers ($nums[i] \in [-10^9, 10^9]$)**: Stored seamlessly via hash map keys.

---

## Follow-up Questions (Round 2)
1. **Can we achieve $\mathcal{O}(N)$ strictly in a single pass without an inner while loop (Jump-to-Index)?**
   - *Answer*: Yes. By storing `last_seen[val]`, `start` jumps directly to `last_seen[val] + 1` in $\mathcal{O}(1)$ without having to increment `start` element by element.
2. **How do you return the ACTUAL subarray elements / indices $[L, R]$ instead of just the length?**
   - *Answer*: Maintain `best_start = 0, best_len = 0`. Whenever `end - start + 1 > best_len`, update `best_len = end - start + 1` and `best_start = start`. Return subarray slice `nums[best_start ... best_start + best_len - 1]`.
3. **What if the stream is infinite and data arrives in real time?**
   - *Answer*: The algorithm is completely online. As each item arrives at timestamp/index $t$, update `last_seen` and output the current rolling distinct streak in $\mathcal{O}(1)$ time. Memory is bounded by the number of unique elements seen in the active window.
4. **What if at most $K$ duplicates are allowed instead of 0?**
   - *Answer*: Revert to frequency map sliding window with `duplicates_count` (number of elements with `freq > 1`). Shrink `start` while `duplicates_count > K`.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why is `start = max(start, last_seen[nums[end]] + 1)` necessary? Why not simply `start = last_seen[nums[end]] + 1`?**
  - *A*: Consider `nums = [1, 2, 2, 1]`.
    - At index 2 (`nums[2] = 2`), `start` jumps to index $2$.
    - At index 3 (`nums[3] = 1`), `last_seen[1]` is index $0$.
    - If we set `start = last_seen[1] + 1 = 1`, `start` would move **backwards** from $2$ to $1$, including the duplicate `2` back into the window! `max(start, ...)` guarantees that `start` only moves forward monotonically.
- **Q: What is the trade-off between the Incremental While-Loop approach and the Jump-to-Index approach?**
  - *A*: Both have $\mathcal{O}(N)$ asymptotic time. Incremental while-loop performs at most $2N$ pointer steps and requires map `erase()` operations to maintain size. Jump-to-index runs in strictly $N$ iterations with zero erase operations, significantly lowering CPU instruction overhead.
- **Q: How does using a direct-indexed array compare with `std::unordered_map`?**
  - *A*: If values are within $[0, 10^6]$ (or characters $[0, 255]$), `vector<int> last_seen(MAX_VAL + 1, -1)` gives direct $\mathcal{O}(1)$ deterministic memory access with zero dynamic heap allocations and cache-friendly contiguous access.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Jump-to-Index with Hash Map ($\mathcal{O}(N)$ Time, $\mathcal{O}(\min(N, U))$ Space - Optimal FAANG Standard)
```cpp
int longestDistinctSubarrayJump(const vector<int>& nums) {
    int n = nums.size();
    unordered_map<int, int> last_seen;
    int start = 0, max_len = 0;

    for (int end = 0; end < n; end++) {
        if (last_seen.count(nums[end])) {
            start = max(start, last_seen[nums[end]] + 1);
        }
        last_seen[nums[end]] = end;
        max_len = max(max_len, end - start + 1);
    }
    return max_len;
}
```

### Approach 2: Incremental Sliding Window with Frequency Map ($\mathcal{O}(N)$ Time, $\mathcal{O}(\min(N, U))$ Space - Intuitive Two Pointers)
```cpp
int longestDistinctSubarrayIncremental(const vector<int>& nums) {
    int n = nums.size();
    unordered_map<int, int> freq;
    int start = 0, max_len = 0;

    for (int end = 0; end < n; end++) {
        freq[nums[end]]++;
        while (freq[nums[end]] > 1) {
            freq[nums[start]]--;
            if (freq[nums[start]] == 0) freq.erase(nums[start]);
            start++;
        }
        max_len = max(max_len, end - start + 1);
    }
    return max_len;
}
```

### Approach 3: Direct Array Jump-to-Index ($\mathcal{O}(N)$ Deterministic Time, $\mathcal{O}(\max V)$ Space - Fastest Execution)
```cpp
int longestDistinctSubarrayDirectArray(const vector<int>& nums, int max_val) {
    int n = nums.size();
    vector<int> last_seen(max_val + 1, -1);
    int start = 0, max_len = 0;

    for (int end = 0; end < n; end++) {
        if (last_seen[nums[end]] >= start) {
            start = last_seen[nums[end]] + 1;
        }
        last_seen[nums[end]] = end;
        max_len = max(max_len, end - start + 1);
    }
    return max_len;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Loop Steps | Streaming Friendly? | Best Use Case |
|---|---|---|---|---|---|
| **Jump-to-Index (Hash Map)** | $\mathcal{O}(N)$ avg | $\mathcal{O}(\min(N, U))$ | Exactly $N$ | ✅ Yes | **FAANG Standard**: Large/sparse integer values |
| **Direct Array Jump** | $\mathcal{O}(N)$ worst-case | $\mathcal{O}(\max V)$ | Exactly $N$ | ✅ Yes | Strings (ASCII 256) or bounded integers ($\le 10^6$) |
| **Incremental Frequency Map**| $\mathcal{O}(N)$ avg | $\mathcal{O}(\min(N, U))$ | At most $2N$ | ✅ Yes | When extending to at most $K$ duplicates |
| **Brute Force (Set Check)** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N)$ | $\frac{N(N+1)}{2}$ | ❌ No | Baseline unit testing |

---

## Pitfalls & Code Bugs to Avoid
1. **Omitting `max(start, ...)` on Jump**:
   - Writing `start = last_seen[nums[end]] + 1` causes `start` to move backwards when encountering duplicate elements whose previous occurrences lie before the current `start`.
2. **Off-by-One Window Calculation**:
   - The length of inclusive window `[start, end]` is `end - start + 1`. Using `end - start` gives an incorrect result off by 1.
3. **Failing to Update `last_seen`**:
   - Always update `last_seen[nums[end]] = end` on every iteration, regardless of whether the element was seen previously.
4. **Default Map Value Pitfalls**:
   - Checking `if (last_seen[nums[end]])` creates a default key `0`, which confuses index `0` with "not seen". Use `last_seen.count(nums[end])` or initialize array with `-1`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass. Each element is processed once in $\mathcal{O}(1)$ average hash map time (or $\mathcal{O}(1)$ deterministic direct array time).
- **Space Complexity**: $\mathcal{O}(\min(N, U))$ Auxiliary Space, where $U$ is the number of distinct values in `nums` stored in the `last_seen` hash map.
