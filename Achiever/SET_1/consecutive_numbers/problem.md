# Consecutive Numbers (Divide Array in Sets of K Consecutive Numbers)

## Problem Summary & Core Pattern
- **Problem**: Given an array of $N$ integers and an integer $K$, determine whether it is possible to partition all elements into subsets such that each subset contains exactly $K$ consecutive integers.
- **Core Pattern**: **Greedy Frequency Counting (Ordered Map / Sorted Keys Sweep)**.
  - **Invariant**: The smallest remaining element $x$ in the collection has no available preceding integer ($x-1$ is either not present or already consumed). Thus, $x$ cannot be placed in the middle or end of any group; it **must** serve as the starting element of a group $[x, x+1, \dots, x+K-1]$.
  - **Batch Deduction**: For the minimum available element $x$ with count $C = \text{freq}[x]$, greedily check that every number in $[x, x+1, \dots, x+K-1]$ exists with frequency $\ge C$. Deduct $C$ from each of their counts simultaneously.
  - If all elements are exhausted cleanly, return `true` ("Yes"); otherwise, if any required successor is missing or has insufficient frequency, return `false` ("No").

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Loyalty Consecutive Milestone Tier Bundling)**: "Uber driver partners unlock multi-tier loyalty bonuses by achieving sequences of consecutive trip completion milestones (e.g. tier levels $t, t+1, \dots, t+K-1$). Given a raw array of unbatched tier certificates achieved across all drivers, verify if all achievements can be cleanly bundled into full sets of $K$ consecutive tier rewards."
- 🏢 **Meta (Creator Consecutive Active-Day Streak Batching)**: "Meta's creator platform issues bonus payouts for every streak of $K$ consecutive active posting days. Given an unsorted array of active day timestamps across multiple creators, verify whether all days can be partitioned into complete $K$-day consecutive streaks without orphan days."
- 🔍 **Google (Contiguous Virtual Memory Page Frame Partitioning)**: "Google Cloud Borg orchestrator receives a list of allocated physical memory frame indices. Determine whether the allocated frames can be segmented into discrete blocks of $K$ contiguous page addresses for hugepage mapping."
- 📦 **Amazon (Sequential Serial Number Multi-Pack Assembly)**: "Amazon Fulfillment packages electronic units with sequential serial numbers into multi-packs of size $K$. Given an array of returned item serial numbers, determine if they can be assembled into valid $K$-unit sequential multi-packs without leftover single items."

---

## Key Edge Cases to Speak Out Loud
- **Divisibility Check ($N \% K \neq 0$)**: If total elements $N$ is not divisible by $K$, forming equal groups of size $K$ is impossible $\to$ return `false` immediately in $\mathcal{O}(1)$.
- **$K = 1$**: Every element trivially forms its own group of size 1 $\to$ always return `true`.
- **$K > N$**: Cannot form even a single group $\to$ returns `false`.
- **Heavy Duplicates**: e.g., `[1, 1, 2, 2, 3, 3], K = 3` $\to$ forms two groups `[1, 2, 3]` and `[1, 2, 3]`. Batch deducting `freq[x]` handles duplicate counts efficiently in one operation.
- **Gaps Between Consecutive Numbers**: e.g., `[1, 2, 4, 5, 6], K = 3` $\to$ `3` is missing; when trying to build `[1, 2, 3]`, lookup for `3` fails $\to$ returns `false`.
- **Negative Values**: Consecutive logic extends seamlessly over negative values (e.g., `[-3, -2, -1], K = 3`).

---

## Follow-up Questions (Round 2)
1. **Can we achieve $\mathcal{O}(N)$ average time complexity instead of $\mathcal{O}(N \log N)$?**
   - *Answer*: Yes. Store frequencies in an `unordered_map`. Find the start of each consecutive sequence (an element $x$ is a chain start if $x-1$ is not in the map or has already been depleted). For each start, iterate forward $K$ steps and deduct counts. This visits each element a constant number of times in $\mathcal{O}(N)$ average time.
2. **What if we need to return the actual partitioned groups $[[1,2,3], [2,3,4], \dots]$?**
   - *Answer*: During each batch deduction of count $C$ starting at $x$, push the array $[x, x+1, \dots, x+K-1]$ into the output list $C$ times.
3. **What if groups can have variable lengths of at least 3 (e.g., LeetCode 659: Split Array into Consecutive Subsequences)?**
   - *Answer*: When group sizes are variable ($\ge 3$), maintain a frequency map and a map of active sequence tails `tail[x]` (number of valid sequences ending at $x$). For each element $x$, greedily append to an existing sequence ending at $x-1$ if possible (`tail[x-1] > 0`); otherwise, attempt to open a new sequence of length 3 by checking $x+1$ and $x+2$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is the greedy choice on the minimum available element guaranteed to be correct?**
  - *A*: The global minimum element $x$ has no preceding element ($x-1$) remaining in the pool. Therefore, $x$ cannot be placed as the second, third, or $k$-th element of any group. Its only possible role is as the start of a group $[x, x+1, \dots, x+K-1]$. Because this choice is forced and unique, it never sacrifices any alternative valid configuration.
- **Q: What is the time complexity difference between `std::map` vs. `unordered_map` with sorted keys?**
  - *A*: `std::map` has $\mathcal{O}(N \log U)$ time and tree pointer overhead. An `unordered_map` with sorted unique keys takes $\mathcal{O}(U \log U)$ to sort $U$ unique elements, and each lookup/update takes $\mathcal{O}(1)$ average time, resulting in faster runtime in practice.
- **Q: Why is batch deduction ($C = \text{freq}[x]$) better than decrementing by 1 in a loop?**
  - *A*: If the array contains $10^5$ copies of numbers `1, 2, 3` with $K=3$, 1-by-1 deduction performs $3 \times 10^5$ map lookups and erase operations. Batch deduction performs only 3 lookups and 3 erasures in $\mathcal{O}(1)$ operations per unique key.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Hash Map with Sorted Unique Keys ($\mathcal{O}(N + U \log U)$ Time, $\mathcal{O}(U)$ Space - Optimal)
```cpp
bool isPossibleDivideSortedKeys(const vector<int>& nums, int k) {
    int n = nums.size();
    if (n % k != 0) return false;
    if (k == 1) return true;

    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;

    vector<int> unique_keys;
    unique_keys.reserve(freq.size());
    for (auto& [val, _] : freq) unique_keys.push_back(val);
    sort(unique_keys.begin(), unique_keys.end());

    for (int x : unique_keys) {
        int count = freq[x];
        if (count == 0) continue;

        for (int j = x; j < x + k; j++) {
            if (freq[j] < count) return false;
            freq[j] -= count;
        }
    }
    return true;
}
```

### Approach 2: Ordered Map (`std::map`) Simulation ($\mathcal{O}(N \log U)$ Time, $\mathcal{O}(U)$ Space)
```cpp
bool isPossibleDivideMap(const vector<int>& nums, int k) {
    if (nums.size() % k != 0) return false;
    map<int, int> freq;
    for (int x : nums) freq[x]++;

    while (!freq.empty()) {
        int start = freq.begin()->first;
        int count = freq.begin()->second;

        for (int j = start; j < start + k; j++) {
            auto it = freq.find(j);
            if (it == freq.end() || it->second < count) return false;
            it->second -= count;
            if (it->second == 0) freq.erase(it);
        }
    }
    return true;
}
```

### Approach 3: Chain Start Traversal with `unordered_map` ($\mathcal{O}(N)$ Average Time, $\mathcal{O}(N)$ Space)
```cpp
bool isPossibleDivideLinear(const vector<int>& nums, int k) {
    if (nums.size() % k != 0) return false;
    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;

    for (int x : nums) {
        // Find chain start: x is a start if x-1 is not present
        if (freq[x] > 0 && freq.find(x - 1) == freq.end()) {
            while (freq[x] > 0) {
                int count = freq[x];
                for (int j = x; j < x + k; j++) {
                    if (freq[j] < count) return false;
                    freq[j] -= count;
                }
            }
        }
    }
    return true;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Cache Locality | Best Use Case |
|---|---|---|---|---|
| **Hash Map + Sorted Keys** | $\mathcal{O}(N + U \log U)$ | $\mathcal{O}(U)$ | High (sequential vector scan) | **FAANG Standard**: Fast, predictable |
| **Ordered Map (`std::map`)** | $\mathcal{O}(N \log U)$ | $\mathcal{O}(U)$ | Low (tree node pointers) | Concise, minimal code |
| **Chain-Start `unordered_map`** | $\mathcal{O}(N)$ avg | $\mathcal{O}(N)$ | Medium | Maximum theoretical asymptotic speed |
| **Sorting Full Array** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(1)$ aux | High | In-place / memory constrained |

---

## Pitfalls & Code Bugs to Avoid
1. **Omitting the $N \% K \neq 0$ Check**: Causes unnecessary map allocations and iterations for inputs that can never be partitioned.
2. **Slow 1-by-1 Decrement**: Deducting frequency by `1` rather than the full batch count `freq[curr_min]` causes timeout on inputs with high duplicate counts.
3. **Iterator Invalidation on `map.erase`**: Erasing map elements while iterating without using the returned iterator or finding elements by key.
4. **Integer Overflow on $j = \text{start} + K$**: If `start` is close to `INT_MAX`, `start + K` can overflow signed 32-bit `int`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log U)$ where $N$ is the number of elements and $U \le N$ is the number of unique elements (or $\mathcal{O}(N + U \log U)$ using hash map + sorted keys).
- **Space Complexity**: $\mathcal{O}(U)$ Auxiliary Space to store unique element frequencies in the map.
