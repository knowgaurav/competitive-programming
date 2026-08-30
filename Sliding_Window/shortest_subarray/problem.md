# Shortest Subarray with All Unique Elements (Smallest Window Containing All Distinct Elements)

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of length $N$, find the minimum length of a contiguous subarray that contains all the distinct elements present in the entire array at least once.
- **Core Pattern**: **Variable-Size Sliding Window (Two Pointers) with Dynamic Contraction**.
  - Let $U$ be the total count of distinct elements in the entire array ($U = \text{set}(nums).\text{size}()$).
  - Maintain a frequency map `freq` of elements inside window `[start, end]`.
  - For each `end`:
    1. **Expand**: Increment `freq[nums[end]]`.
    2. **Contract while Valid**: While `freq.size() == U`:
       - Update `min_len = min(min_len, end - start + 1)`.
       - Evict `nums[start]`: decrement `freq[nums[start]]`. If count reaches $0$, erase `nums[start]` from `freq`. Advance `start++`.
  - Output `min_len`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver City-Wide Zone Certification Streak)**: "To earn a premier airport dispatcher badge, an Uber driver must complete a continuous sequence of rides that touches every distinct operational zone in the metro area at least once. Find the minimum number of consecutive trips needed to achieve full zone certification."
- 🏢 **Meta (Feed Complete Topic Category Exploration Window)**: "Meta Feed analytics evaluates user content discovery. Given a chronological timeline of viewed reel topic tags, find the shortest continuous viewing session that exposes the user to every unique topic present in the overall feed session."
- 🔍 **Google (Test Pipeline Full Feature Coverage Subsegment)**: "Google Cloud CI/CD pipeline runs automated test steps, each tagged with a feature module ID. Find the shortest continuous execution window of tests that achieves 100% test coverage across all unique feature modules."
- 📦 **Amazon (Warehouse Multi-Department Picking Batch)**: "Amazon Fulfillment robot picker must assemble a batch covering all unique product departments present on a continuous inventory conveyor belt. Determine the minimum length of the conveyor segment that contains at least one item from every available product department."

---

## Key Edge Cases to Speak Out Loud
- **$N = 1$**: Exactly 1 element ($U = 1$); answer is $1$.
- **All Elements Identical (`[5, 5, 5, 5]`)**: Total unique elements $U = 1$; minimum subarray length is $1$.
- **All Elements Distinct (`[1, 2, 3, 4, 5]`)**: $U = N$; the only valid subarray is the entire array itself, answer is $N$.
- **Unique Elements Clustered at Boundaries (`[1, 2, 3, 2, 1]`)**: $U = 3$; minimum window is length 3 (`[1, 2, 3]` or `[3, 2, 1]`).
- **Large Values ($nums[i] \in [-10^9, 10^9]$)**: Handled safely with `unordered_map` or coordinate compression.

---

## Follow-up Questions (Round 2)
1. **How do you return the ACTUAL subarray elements or the indices $[L, R]$ instead of just the length?**
   - *Answer*: Maintain `best_start = 0, best_len = N`. Inside the while-loop, whenever `end - start + 1 < best_len`, update `best_len = end - start + 1` and `best_start = start`. Return `nums[best_start ... best_start + best_len - 1]`.
2. **What if the target elements to match come from a separate query array/string $T$ rather than the array itself (LeetCode 76: Minimum Window Substring)?**
   - *Answer*: Maintain `required_freq` map for $T$ and a `formed` counter tracking how many unique characters in $T$ meet their target frequencies within the sliding window.
3. **What if we want to count the total NUMBER of subarrays that contain all unique elements?**
   - *Answer*: Once `freq.size() == U`, any subarray ending at `end` and starting at index $s \le start$ contains all unique elements. Add `start + 1` to `total_subarrays` for each valid `end`.
4. **Can we achieve $\mathcal{O}(N)$ deterministic time without hash map dynamic allocations?**
   - *Answer*: Coordinate compress values to $[0, U - 1]$, then use a flat vector `vector<int> freq(U, 0)` with a `matched_count` integer variable.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does the Two-Pointer sliding window guarantee $\mathcal{O}(N)$ amortized time?**
  - *A*: **Amortized Aggregate Analysis**. The `end` pointer advances $N$ times from $0$ to $N - 1$. The `start` pointer only moves forward and never retreats, advancing at most $N$ times across the entire algorithm. Each element is inserted into `freq` once and erased at most once. Total operations are bounded by $2N \implies \mathcal{O}(N)$.
- **Q: Why is `freq.erase()` necessary when an element's frequency drops to 0?**
  - *A*: `freq.size()` returns the number of distinct keys in the hash map. If an element's count reaches 0 but remains stored, `freq.size()` continues to count it as present, preventing the while loop from properly terminating.
- **Q: What is the difference between this problem and Longest Subarray with Distinct Elements?**
  - *A*: In Longest Distinct Subarray, we want **no duplicates** ($\text{freq} \le 1$), so we shrink when a duplicate appears. In Shortest Subarray with All Elements, we want **all unique elements present** ($\text{distinct} == U$), so we shrink while the window remains valid to find the minimum length.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sliding Window + Hash Map ($\mathcal{O}(N)$ Time, $\mathcal{O}(U)$ Space - Optimal FAANG Standard)
```cpp
int shortestSubarrayAllUnique(const vector<int>& nums) {
    int n = nums.size();
    unordered_set<int> unique_set(nums.begin(), nums.end());
    int total_unique = unique_set.size();

    unordered_map<int, int> freq;
    int start = 0, min_len = n;

    for (int end = 0; end < n; end++) {
        freq[nums[end]]++;

        while (start <= end && (int)freq.size() == total_unique) {
            min_len = min(min_len, end - start + 1);
            if (--freq[nums[start]] == 0) {
                freq.erase(nums[start]);
            }
            start++;
        }
    }
    return min_len;
}
```

### Approach 2: Coordinate Compression + Direct Vector ($\mathcal{O}(N \log U)$ Time, $\mathcal{O}(U)$ Space - Cache Friendly)
```cpp
int shortestSubarrayCompressed(const vector<int>& nums) {
    int n = nums.size();
    vector<int> vals = nums;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int u = vals.size();

    auto get_id = [&](int x) {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    };

    vector<int> freq(u, 0);
    int matched = 0, start = 0, min_len = n;

    for (int end = 0; end < n; end++) {
        int id = get_id(nums[end]);
        if (freq[id]++ == 0) matched++;

        while (matched == u) {
            min_len = min(min_len, end - start + 1);
            int start_id = get_id(nums[start]);
            if (--freq[start_id] == 0) matched--;
            start++;
        }
    }
    return min_len;
}
```

### Approach 3: Binary Search on Window Length + Sliding Window Check ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(U)$ Space)
```cpp
// Check if any window of fixed size 'len' contains all 'u' unique elements
bool isValid(const vector<int>& nums, int len, int u) {
    unordered_map<int, int> freq;
    for (int i = 0; i < len; i++) freq[nums[i]]++;
    if ((int)freq.size() == u) return true;

    for (int i = len; i < (int)nums.size(); i++) {
        freq[nums[i]]++;
        if (--freq[nums[i - len]] == 0) freq.erase(nums[i - len]);
        if ((int)freq.size() == u) return true;
    }
    return false;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Deterministic? | Cache Friendliness | Best Use Case |
|---|---|---|---|---|---|
| **Sliding Window + Hash Map** | $\mathcal{O}(N)$ avg | $\mathcal{O}(U)$ | No (Hash collisions) | Medium | **FAANG Standard Interview Solution** |
| **Coordinate Compression + Array** | $\mathcal{O}(N \log U)$ | $\mathcal{O}(U)$ | Yes | Very High (Sequential array) | Maximum performance / Large $N$ |
| **Binary Search on Length** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(U)$ | No | Medium | When parallelizing over test checks |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(U)$ | Yes | High | Small inputs ($N \le 1000$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Forgetting to Erase Key on Zero Count**:
   - Decrementing `freq[nums[start]]` to 0 without erasing leaves the key in the map, so `freq.size()` never drops below `total_unique`, looping infinitely.
2. **Initial Value of `min_len`**:
   - Initialize `min_len = N` (or `INT_MAX`), never $0$ or a small integer.
3. **Updating Answer Outside the While Loop**:
   - `min_len = min(min_len, end - start + 1)` must be computed **inside** the while loop on each valid contraction step to find the minimal valid window.
4. **Off-by-One in Window Length**:
   - Length of inclusive window `[start, end]` is `end - start + 1`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ total. Computing total unique elements takes $\mathcal{O}(N \log U)$ or $\mathcal{O}(N)$ time. The two-pointer sliding window traverses the array in $\mathcal{O}(N)$ time with amortized $\mathcal{O}(1)$ map operations per step.
- **Space Complexity**: $\mathcal{O}(U)$ Auxiliary Space, where $U \le N$ is the number of unique elements in `nums`.
