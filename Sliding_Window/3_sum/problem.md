# 3Sum Closest / Minimum Absolute Difference to Target K

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `nums` of length $N$ and a target value $K$, find a triplet $(nums[i], nums[j], nums[k])$ with distinct indices $i < j < k$ such that the absolute difference $|nums[i] + nums[j] + nums[k] - K|$ is minimized. Return this minimum absolute difference.
- **Core Pattern**: **Sort + Two Pointers (Fixed Pivot with Inward Shrinking)**.
  - Sort the array in $\mathcal{O}(N \log N)$ to establish monotonic ordering.
  - Iterate index $i$ from $0$ to $N - 3$ to fix the first element $nums[i]$.
  - Set two pointers: $low = i + 1$ and $high = N - 1$.
  - While $low < high$:
    1. Compute $curr\_sum = nums[i] + nums[low] + nums[high]$.
    2. Update $min\_diff = \min(min\_diff, |curr\_sum - K|)$.
    3. If $curr\_sum == K$, early exit with $0$ (impossible to get a smaller absolute difference).
    4. If $curr\_sum > K$, decrement $high--$ to reduce the sum.
    5. If $curr\_sum < K$, increment $low++$ to increase the sum.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (3-Way Shared Carpool Fare Target Matching)**: "Uber Pool combines up to 3 passenger requests into a single shared vehicle route. Given an array of individual rider fare bids, select a triplet of riders whose total combined fare is as close as possible to the target trip route cost $K$ to minimize company subsidy or overcharge."
- 🏢 **Meta (Tri-Modal Ad Campaign Budget Optimization)**: "Meta Ads engine allocates ad spend across three distinct marketing creatives (Video, Story, Reel). Given candidate cost estimates across formats, find a combination of 3 creatives whose aggregate budget has the minimum absolute deviation from an advertiser's target budget $K$."
- 🔍 **Google (3-Service Micro-Cluster Latency Budget Calibration)**: "Google Distributed RPC orchestrator selects 3 microservice nodes to handle a distributed pipeline. Given node latency profiles, select a 3-node configuration whose total latency sum is closest to the SLA target deadline $K$."
- 📦 **Amazon (3-Item Fulfillment Box Packing Target)**: "Amazon Robotics selects 3 items to pack into a standardized shipping carton of target payload weight $K$. Find a triplet of items from the inventory conveyor whose combined weight minimizes the absolute difference from $K$ to prevent carton rupture or wasted space."

---

## Key Edge Cases to Speak Out Loud
- **$N = 3$**: Exactly one triplet available; the output is simply $|nums[0] + nums[1] + nums[2] - K|$.
- **Exact Match Found ($\text{diff} = 0$)**: An absolute difference cannot be less than 0. Early termination when $curr\_sum == K$ saves significant runtime.
- **Duplicate Elements**: If consecutive elements are identical ($nums[i] == nums[i-1]$), skipping duplicate pivot values prunes redundant pointer passes.
- **Negative Numbers and Large Target $K$**: Signed arithmetic and comparisons ($curr\_sum > K$) work identically with negative numbers when the array is sorted.
- **64-Bit Integer Overflow**: Subarray sums and difference $|curr\_sum - K|$ can exceed 32-bit signed limits if values are around $10^9$. Both $min\_diff$ and sums must use `long long`.

---

## Follow-up Questions (Round 2)
1. **How do you return the ACTUAL closest sum instead of the absolute difference (LeetCode 16: 3Sum Closest)?**
   - *Answer*: Track `closest_sum`. Inside the while loop, if $|curr\_sum - K| < |closest\_sum - K|$, update `closest_sum = curr_sum`.
2. **What if we want to find all UNIQUE triplets that sum to EXACTLY $K$ (LeetCode 15: 3Sum)?**
   - *Answer*: When $curr\_sum == K$, store `{nums[i], nums[low], nums[high]}` and skip all adjacent duplicates:
     `while (low < high && nums[low] == nums[low + 1]) low++;`
     `while (low < high && nums[high] == nums[high - 1]) high--;`
     `low++; high--;`
3. **How do you generalize this to $4$-Sum (LeetCode 18) or general $k$-Sum?**
   - *Answer*: Use recursion to fix $(k - 2)$ elements in nested loops, reducing $k$-Sum to 2-Sum at the base case, solved with Two Pointers in $\mathcal{O}(N)$. Overall time complexity is $\mathcal{O}(N^{k-1})$.
4. **Can we solve 3Sum Closest in truly subquadratic time ($o(N^2)$)?**
   - *Answer*: 3Sum is a classic **3SUM-hard** problem. No truly subquadratic algorithm ($\mathcal{O}(N^{2-\epsilon})$) is known in general real RAM models.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why is Sorting the array $(\mathcal{O}(N \log N))$ acceptable when we need the fastest solution?**
  - *A*: The two-pointer search takes $\mathcal{O}(N^2)$ time ($N$ outer iterations $\times \mathcal{O}(N)$ inward pointer sweep). Because $\mathcal{O}(N \log N) \ll \mathcal{O}(N^2)$, sorting is asymptotically dominated and adds negligible overhead while giving the monotonic property required for $\mathcal{O}(1)$-space two-pointer contraction.
- **Q: How does Two Pointers compare with a Hash Map / Hash Set approach for 3Sum?**
  - *A*: Both take $\mathcal{O}(N^2)$ time, but the Hash Map approach requires $\mathcal{O}(N)$ auxiliary space, suffers from hash collision overhead, and makes duplicate triplet deduplication complex. Two Pointers requires $\mathcal{O}(1)$ auxiliary space and handles duplicates trivially.
- **Q: Why does moving `low++` or `high--` maintain correctness without missing potential solutions?**
  - *A*: Because the array is sorted, for a fixed $nums[i]$:
    - If $nums[i] + nums[low] + nums[high] > K$, pairing $nums[high]$ with any index $> low$ would produce an even larger sum, further away from $K$. Thus $high$ can be safely decremented.
    - If $nums[i] + nums[low] + nums[high] < K$, pairing $nums[low]$ with any index $< high$ would produce an even smaller sum. Thus $low$ can be safely incremented.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sort + Two Pointers ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(1)$ Space - Optimal FAANG Standard)
```cpp
long long threeSumClosestDiff(vector<long long>& nums, long long target) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    long long min_diff = LLONG_MAX;

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        int low = i + 1, high = n - 1;

        while (low < high) {
            long long sum = nums[i] + nums[low] + nums[high];
            long long diff = abs(sum - target);
            min_diff = min(min_diff, diff);

            if (sum == target) return 0;
            else if (sum > target) high--;
            else low++;
        }
    }
    return min_diff;
}
```

### Approach 2: Sort + Binary Search for 3rd Element ($\mathcal{O}(N^2 \log N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
long long threeSumBinarySearch(vector<long long>& nums, long long target) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    long long min_diff = LLONG_MAX;

    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            long long needed = target - (nums[i] + nums[j]);
            auto it = lower_bound(nums.begin() + j + 1, nums.end(), needed);
            if (it != nums.end()) {
                min_diff = min(min_diff, abs(nums[i] + nums[j] + *it - target));
            }
            if (it != nums.begin() + j + 1) {
                min_diff = min(min_diff, abs(nums[i] + nums[j] + *(it - 1) - target));
            }
        }
    }
    return min_diff;
}
```

### Approach 3: Brute Force 3-Loop Search ($\mathcal{O}(N^3)$ Time, $\mathcal{O}(1)$ Space - Baseline)
```cpp
long long threeSumBruteForce(const vector<long long>& nums, long long target) {
    int n = nums.size();
    long long min_diff = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                min_diff = min(min_diff, abs(nums[i] + nums[j] + nums[k] - target));
            }
        }
    }
    return min_diff;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Deterministic? | Duplicate Pruning | Best Use Case |
|---|---|---|---|---|---|
| **Sort + Two Pointers** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Yes | Trivial ($nums[i] == nums[i-1]$) | **FAANG Standard Interview Solution** |
| **Sort + Binary Search**| $\mathcal{O}(N^2 \log N)$ | $\mathcal{O}(1)$ | Yes | Moderate | If fixing 2 elements in parallel |
| **Hash Table Complement**| $\mathcal{O}(N^2)$ | $\mathcal{O}(N)$ | No (Hash collisions) | Complex | Exact target lookup without sorting |
| **Brute Force** | $\mathcal{O}(N^3)$ | $\mathcal{O}(1)$ | Yes | Hard | Sanity test on $N \le 100$ |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Early Exit when Difference is 0**:
   - Once $|curr\_sum - K| == 0$, no smaller difference is possible. Returning immediately avoids executing subsequent iterations.
2. **Integer Overflow on Sum and Difference**:
   - If numbers are up to $10^9$, three-element sums can reach $3 \times 10^9$ and difference can exceed $2^{31} - 1$. Always use `long long`.
3. **Outer Loop Boundary**:
   - The fixed index must satisfy $i < N - 2$ so that at least two elements remain for $low$ and $high$.
4. **Incorrect Pointer Adjustments**:
   - Increasing $low$ when $curr\_sum > K$ or decreasing $high$ when $curr\_sum < K$ moves the sum further from $K$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2)$ total. Sorting takes $\mathcal{O}(N \log N)$. The outer loop runs $N - 2$ times, and the inner two-pointer scan takes $\mathcal{O}(N)$ time.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space (ignoring $\mathcal{O}(\log N)$ internal recursive stack space used by `std::sort`).
