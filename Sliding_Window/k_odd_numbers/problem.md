# Maximum Subarray Sum with At Most K Odd Numbers and Sum At Most D

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of $N$ integers and two integers $K$ and $D$, find a non-empty contiguous subarray `nums[l...r]` such that:
  1. The number of odd integers in `nums[l...r]` is at most $K$.
  2. The subarray sum $\sum_{i=l}^r nums[i] \le D$.
  3. The subarray sum is maximized among all valid subarrays.
  4. If no such subarray exists, output `"IMPOSSIBLE"`.
- **Core Pattern**: **Two Pointers (Sliding Window for Odd Count) + Prefix Sums & Multiset Lower Bound (for Sum Constraint)**.
  - **Odd-Count Constraint**: Handled via Two Pointers. As $r$ expands, maintain the count of odd numbers. While $odd\_count > K$, increment $start$ and remove $\text{prefix}[start]$ from the multiset.
  - **Sum Constraint**: For a fixed right endpoint $r$, any valid left endpoint $l \in [start, r]$ yields subarray sum $S = \text{prefix}[r + 1] - \text{prefix}[l]$.
    $$S \le D \iff \text{prefix}[l] \ge \text{prefix}[r + 1] - D$$
  - **Optimization**: To maximize $S = \text{prefix}[r + 1] - \text{prefix}[l]$, we need the **minimum** $\text{prefix}[l]$ such that $\text{prefix}[l] \ge \text{prefix}[r + 1] - D$.
  - Query `ms.lower_bound(prefix[r + 1] - D)` in $\mathcal{O}(\log N)$ using a balanced binary search tree (`std::multiset`).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Max Revenue Shift under Congestion and Toll Caps)**: "Uber Fleet Dispatch wants to identify a continuous driver shift that maximizes total gross fare revenue while obeying two operational constraints: (1) at most $K$ high-congestion risk trips (odd tags), and (2) total municipal toll surcharges do not exceed maximum allowance $D$. If no valid shift meets these constraints, return 'IMPOSSIBLE'."
- 🏢 **Meta (Max Watchtime Reel Session with Ad and Bandwidth Limits)**: "Instagram Feed ranking optimizes a user's continuous reel viewing session to maximize total watch time. The session must contain at most $K$ unskippable sponsored ads (odd-tagged items), and cumulative video bandwidth consumption must not exceed quota $D$ MB."
- 🔍 **Google (Max Batch Throughput with Untrusted Nodes & Memory Limit)**: "Google Cloud Dataflow optimizes batching consecutive pipeline tasks to maximize compute throughput. The batch must contain at most $K$ untrusted legacy tasks (odd tags) and total memory footprint must not exceed quota $D$ GB."
- 📦 **Amazon (Max Weight Conveyor Parcel Run with Fragile & Weight Caps)**: "Amazon Robotics conveyor selects a contiguous run of parcels to maximize loaded package count/value subject to: (1) at most $K$ fragile odd-coded parcels, and (2) total payload weight $\le D$ kg."

---

## Key Edge Cases to Speak Out Loud
- **Negative Numbers Odd Parity**: In C++, `-3 % 2 == -1`. Using `nums[i] % 2 == 1` fails for negative odd numbers. Use `abs(nums[i]) % 2 == 1` or `(nums[i] & 1)`.
- **All Subarrays Exceed $D$**: If every candidate subarray has sum $> D$, `ms.lower_bound()` returns `ms.end()`. Must output `"IMPOSSIBLE"`.
- **$K = 0$**: Only purely even number subarrays can be formed. Two pointers contract whenever any odd number enters the window.
- **`std::multiset::erase(val)` Bug**: Calling `ms.erase(val)` deletes ALL copies of `val`. You must delete exactly one copy using `ms.erase(ms.find(val))`.
- **`std::lower_bound` vs `ms.lower_bound`**: Calling `std::lower_bound(ms.begin(), ms.end(), val)` takes $\mathcal{O}(N)$ on trees. Always call the member function `ms.lower_bound(val)` for $\mathcal{O}(\log N)$ time.
- **Prefix Sum Offset $l = 0$**: Subarray `nums[0...r]` has sum $\text{prefix}[r + 1] - \text{prefix}[0]$. Inserting $\text{prefix}[r]$ at step $r$ ensures $\text{prefix}[0] = 0$ is available when $r = 0$.

---

## Follow-up Questions (Round 2)
1. **Can we optimize to $\mathcal{O}(N)$ if all array elements are strictly positive ($nums[i] > 0$)?**
   - *Answer*: Yes! When all $nums[i] > 0$, $\text{prefix}[l]$ is strictly monotonically increasing. The condition $\text{prefix}[l] \ge \text{prefix}[r + 1] - D$ can be queried using a second sliding window pointer for $l$ in $\mathcal{O}(N)$ without `std::multiset`.
2. **What if the odd-count constraint is removed (Max Subarray Sum $\le D$ - LeetCode 363 / CSES)?**
   - *Answer*: Remove the two-pointer odd-count shrinkage. Maintain all prefix sums in a `std::set` and query `lower_bound(prefix[r + 1] - D)` at each step in $\mathcal{O}(N \log N)$ time.
3. **How do you extend this to a 2D Matrix (Max Submatrix Sum $\le D$ with at most $K$ odd cells)?**
   - *Answer*: Fix top and bottom row boundaries $r_1, r_2$ in $\mathcal{O}(R^2)$. Compress column sums and column odd counts into 1D arrays, then apply this 1D algorithm across the columns in $\mathcal{O}(R^2 \cdot C \log C)$.
4. **How do you return the actual subarray $[L, R]$ indices?**
   - *Answer*: Store pairs `(prefix[l], l)` in the multiset so that the lower bound query returns both the minimal prefix sum and the corresponding left index $l$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why can't we use pure Two Pointers for both the odd count AND the sum constraint?**
  - *A*: The array can contain negative numbers or arbitrary values where the subarray sum is non-monotonic with respect to window boundaries. However, the *count of odd numbers* is strictly monotonic. Thus, Two Pointers maintains the valid range of left endpoints $[start, r]$ for odd numbers, while a balanced BST (`std::multiset`) queries the optimal $\text{prefix}[l]$ for the sum constraint.
- **Q: Why do we query `lower_bound(prefix[r + 1] - D)` instead of `upper_bound`?**
  - *A*: We need $\text{prefix}[r + 1] - \text{prefix}[l] \le D \implies \text{prefix}[l] \ge \text{prefix}[r + 1] - D$. To maximize $S = \text{prefix}[r + 1] - \text{prefix}[l]$, we want the **smallest valid** $\text{prefix}[l]$. The smallest element $\ge \text{limit}$ is precisely what `lower_bound(limit)` returns.
- **Q: What happens if `ms.erase(prefix[start])` is called directly by value?**
  - *A*: In C++ STL, `multiset::erase(const Key& key)` removes **all elements** with that key. If multiple valid left endpoints share the same prefix sum, all of them would be deleted prematurely. Calling `ms.erase(ms.find(prefix[start]))` removes only the single targeted instance.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Two Pointers + Multiset ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Optimal FAANG Standard)
```cpp
void solveKOddNumbers(const vector<long long>& nums, int k, long long d) {
    int n = nums.size();
    vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++) prefix[i] = prefix[i - 1] + nums[i - 1];

    multiset<long long> ms;
    int start = 0, odd_count = 0;
    long long max_sum = LLONG_MIN;
    bool found = false;

    for (int r = 0; r < n; r++) {
        if (abs(nums[r]) % 2 == 1) odd_count++;
        ms.insert(prefix[r]);

        while (odd_count > k) {
            auto it = ms.find(prefix[start]);
            if (it != ms.end()) ms.erase(it);
            if (abs(nums[start]) % 2 == 1) odd_count--;
            start++;
        }

        long long limit = prefix[r + 1] - d;
        auto it = ms.lower_bound(limit);
        if (it != ms.end()) {
            long long cand = prefix[r + 1] - *it;
            if (!found || cand > max_sum) {
                max_sum = cand;
                found = true;
            }
        }
    }
    if (!found) cout << "IMPOSSIBLE\n";
    else cout << max_sum << "\n";
}
```

### Approach 2: Pure Two Pointers ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Valid ONLY when $nums[i] \ge 0$)
```cpp
// Valid only if nums[i] >= 0 where prefix sum is monotonic
long long solvePositiveOnly(const vector<long long>& nums, int k, long long d) {
    int n = nums.size();
    int l_odd = 0, l_sum = 0, odd_count = 0;
    long long curr_sum = 0, max_sum = LLONG_MIN;
    bool found = false;

    for (int r = 0; r < n; r++) {
        if (nums[r] % 2) odd_count++;
        curr_sum += nums[r];

        while (odd_count > k) {
            if (nums[l_odd] % 2) odd_count--;
            curr_sum -= nums[l_odd++];
        }
        while (curr_sum > d && l_sum <= r) {
            curr_sum -= nums[l_sum++];
        }
        if (curr_sum <= d && l_sum <= r) {
            max_sum = max(max_sum, curr_sum);
            found = true;
        }
    }
    return found ? max_sum : -1;
}
```

### Approach 3: Brute Force All Subarrays ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(1)$ Space)
```cpp
long long solveBruteForce(const vector<long long>& nums, int k, long long d) {
    int n = nums.size();
    long long max_sum = LLONG_MIN;
    bool found = false;

    for (int i = 0; i < n; i++) {
        int odds = 0;
        long long sum = 0;
        for (int j = i; j < n; j++) {
            if (abs(nums[j]) % 2 == 1) odds++;
            if (odds > k) break;
            sum += nums[j];
            if (sum <= d) {
                if (!found || sum > max_sum) {
                    max_sum = sum;
                    found = true;
                }
            }
        }
    }
    return found ? max_sum : -1;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Negative Numbers? | Complexity / Practical Speed | Best Use Case |
|---|---|---|---|---|---|
| **Two Pointers + Multiset** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ✅ **Yes** | Standard STL tree operations | **FAANG Standard Interview Solution** |
| **Pure Two Pointers** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ❌ No ($nums[i] \ge 0$ only) | Extremely Fast | When elements are strictly positive |
| **PBDS / Segment Tree** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ✅ Yes | Complex implementation | Competitive programming speedups |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | ✅ Yes | Slow on $N > 2000$ | Baseline unit testing |

---

## Pitfalls & Code Bugs to Avoid
1. **Multiset Erase by Value Bug**:
   - `ms.erase(prefix[start])` deletes all copies of that prefix value. Always use `ms.erase(ms.find(prefix[start]))`.
2. **Calling `std::lower_bound` on Multiset**:
   - `std::lower_bound(ms.begin(), ms.end(), val)` takes $\mathcal{O}(N)$ because multiset iterators are bidirectional, not random access. Always invoke member method `ms.lower_bound(val)`.
3. **Negative Odd Parity Check Bug**:
   - `-3 % 2` produces `-1` in C++. Use `abs(x) % 2 == 1` or `x & 1`.
4. **Missing "IMPOSSIBLE" Output**:
   - When no subarray satisfies both constraints, print `"IMPOSSIBLE"`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log N)$ total.
  - Prefix sum precomputation takes $\mathcal{O}(N)$.
  - Each element's prefix is inserted into the multiset once ($\mathcal{O}(\log N)$) and erased at most once ($\mathcal{O}(\log N)$).
  - Each step queries `ms.lower_bound()` taking $\mathcal{O}(\log N)$.
- **Space Complexity**: $\mathcal{O}(N)$ Auxiliary Space for storing prefix sums and the multiset of candidate left boundaries.
