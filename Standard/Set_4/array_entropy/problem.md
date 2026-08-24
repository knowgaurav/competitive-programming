# Array Entropy (Minimize Heights / Smallest Range II)

## Problem Summary & Core Pattern
- **Problem**: Given an array of $N$ integers `nums` and an integer $K$, modify each element by either adding $K$ ($nums[i] + K$) or subtracting $K$ ($nums[i] - K$). Find the minimum possible difference between the maximum and minimum values in the modified array.
- **Core Pattern**: **Sorting + Greedy Pivot / Two-Pointers Linear Scan (Smallest Range II)**.
  - Sort `nums` in ascending order: $nums[0] \le nums[1] \le \dots \le nums[N-1]$.
  - To contract the overall spread, smaller numbers on the left should increase ($+K$) and larger numbers on the right should decrease ($-K$).
  - Any optimal solution splits the sorted array at some pivot index $i$ where all $nums[0 \dots i]$ get $+K$ and all $nums[i+1 \dots N-1]$ get $-K$.
  - For each candidate pivot $i \in [0, N-2]$:
    $$\text{current\_max} = \max(nums[i] + K, nums[N-1] - K)$$
    $$\text{current\_min} = \min(nums[0] + K, nums[i+1] - K)$$
    $$\text{range} = \text{current\_max} - \text{current\_min}$$
  - The answer is $\min(\text{initial span}, \min_{i}(\text{range}))$, initialized with $nums[N-1] - nums[0]$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Earnings / Dispatch Variance Smoothing)**: "Uber drivers in a zone have variable hourly revenues. To minimize earnings inequality, the dispatch system can apply an incentive adjustment to each driver by either adding $K$ or deducting $K$ credits. Find the minimum possible disparity between the highest-earning and lowest-earning driver."
- 🏢 **Meta (Server Cluster Workload Balancing)**: "Meta's data center cluster monitors CPU queue lengths across $N$ servers. A load balancer can adjust each server's assigned batch size by $\pm K$. Determine the configuration that minimizes server load skew ($\max(\text{load}) - \min(\text{load})$)."
- 🔍 **Google (Distributed Network Latency Spread Minimization)**: "Google Cloud CDN measures regional node ping latencies. An edge routing update adjusts each node's route buffer latency by adding or subtracting $K$ ms. Find the minimum achievable latency range across all edge nodes."
- 📦 **Amazon (Warehouse Package Conveyor Weight Harmonization)**: "Amazon fulfillment centers sort packages into conveyor bins. An automated ballast weight adjuster adds or removes $K$ grams from each container. Compute the minimum weight differential between the heaviest and lightest containers."

---

## Key Edge Cases to Speak Out Loud
- **Single Element Array ($N = 1$)**: Modifying the only element yields difference `0`.
- **$K = 0$**: No modification changes values $\to$ answer is simply $nums[N-1] - nums[0]$.
- **All Elements Shifted in Same Direction ($+K$ or $-K$)**: Baseline span is $nums[N-1] - nums[0]$.
- **Large $K$ Relative to Array Spread ($2K > nums[N-1] - nums[0]$)**: Reversing relative order may increase spread; the baseline $nums[N-1] - nums[0]$ safely guards against expansion.
- **Identical Elements**: e.g., `nums = [5, 5, 5, 5]`, $K = 2 \to$ answer is `0` (or `4` if forced to split; best is `0` by all $+K$).

---

## Follow-up Questions (Round 2)
1. **Minimize Heights II (Strict Non-negative constraint $nums'[i] \ge 0$)**:
   - *Answer*: When subtracting $K$, if $nums[i+1] - K < 0$, that choice is invalid; skip that partition (`if (nums[i+1] - K < 0) continue;`).
2. **Continuous Adjustment Interval $[-K, +K]$ (Smallest Range I)**:
   - *Answer*: If we can add any real/integer $x \in [-K, +K]$, we can pull the maximum down by $K$ and push the minimum up by $K$. The answer is $\max(0LL, nums[N-1] - nums[0] - 2K)$.
3. **Minimize Variance / Standard Deviation instead of Range**:
   - *Answer*: Formulate as a 0-1 Knapsack / Subset Sum DP over the binary choice $+K$ vs $-K$ to minimize $\sum (x_i \pm K - \mu)^2$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is it always optimal for all $+K$ operations to precede all $-K$ operations in sorted order?**
  - *A*: If we ever added $+K$ to a larger element $b$ and subtracted $-K$ from a smaller element $a$ (where $a \le b$), the modified distance becomes $(b + K) - (a - K) = (b - a) + 2K$, which strictly widens the range. Hence, all $+K$ must apply to a prefix and all $-K$ to a suffix.
- **Q: Why are only 4 candidate values checked for max and min at each pivot $i$?**
  - *A*: Within the $+K$ prefix, the maximum is $nums[i] + K$ and the minimum is $nums[0] + K$. Within the $-K$ suffix, the maximum is $nums[N-1] - K$ and the minimum is $nums[i+1] - K$. By monotonicity, no intermediate element can exceed these extremes.
- **Q: What happens when $N = 2$?**
  - *A*: With `nums = [a, b]` ($a \le b$), we check shifting both $+K$ (diff $b - a$), both $-K$ (diff $b - a$), or $a+K, b-K$ (diff $|(b-K) - (a+K)| = |b - a - 2K|$). The algorithm cleanly evaluates both.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sorting + Single-Pass Linear Pivot Scan ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(1)$ Space - Optimal)
```cpp
int smallestRangeII(vector<int>& nums, int k) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    int res = nums[n - 1] - nums[0];

    for (int i = 0; i < n - 1; i++) {
        int high = max(nums[i] + k, nums[n - 1] - k);
        int low = min(nums[0] + k, nums[i + 1] - k);
        res = min(res, high - low);
    }
    return res;
}
```

### Approach 2: Binary Search on Range ($\mathcal{O}(N \log(\text{range}))$ Time)
```cpp
// Check if a range W is achievable by verifying if intervals [nums[i]-K, nums[i]-K+W] overlap.
// More complex with no asymptotic improvement over O(N log N).
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Simplicity | Best Use Case |
|---|---|---|---|---|
| **Sorting + Linear Scan** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(1)$ | High (~15 lines) | **FAANG Standard**: Cleanest, mathematically elegant |
| **Binary Search on Answer** | $\mathcal{O}(N \log(\text{range}))$ | $\mathcal{O}(1)$ | Medium | When elements are already sorted |
| **Brute Force Subsets** | $\mathcal{O}(2^N)$ | $\mathcal{O}(1)$ | Trivial | $N \le 15$ testing only |

---

## Pitfalls & Code Bugs to Avoid
1. **Skipping Initial Sort**: Running pivot logic without sorting produces invalid boundary extremes.
2. **Missing Initial Answer Baseline**: Forgetting `res = nums[N-1] - nums[0]` causes errors when all-up or all-down shifts are strictly optimal.
3. **Out-of-Bounds on $i+1$**: For $i = N-1$, accessing $nums[i+1]$ causes buffer overflow. Loop strictly up to $N - 2$.
4. **Integer Overflow on Large Values**: For large numbers, $(nums[i] + K)$ can exceed 32-bit signed integers $\to$ use 64-bit `long long`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log N)$ dominated by sorting; the linear scan over all split pivots takes $\mathcal{O}(N)$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space beyond input array storage.
