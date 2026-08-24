# Maximum Product Subarray

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `nums`, find a contiguous non-empty subarray within the array that produces the largest product, and return that maximum product.
- **Core Pattern**: **Dynamic Programming / Kadane's Multiplicative Variation (Min-Max State Tracking)**.
  - Unlike additive Kadane's algorithm, multiplying two negative numbers yields a positive product.
  - A very small negative number multiplied by another negative number can instantly become the maximum positive product.
  - Maintain both running maximum product (`curr_max`) and running minimum product (`curr_min`) ending at index $i$:
    $$curr\_max = \max(\{nums[i], prev\_max \cdot nums[i], prev\_min \cdot nums[i]\})$$
    $$curr\_min = \min(\{nums[i], prev\_max \cdot nums[i], prev\_min \cdot nums[i]\})$$
    $$res = \max(res, curr\_max)$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Trip Surge Multiplier Interval Optimization)**: "Uber drivers encounter consecutive ride segments where each stage applies dynamic surge multipliers or discount penalty factors (e.g., $1.5\times, -0.8\times, 2.0\times$ represented as factor changes). Find the contiguous sequence of trip segments that yields the maximum cumulative surge product amplification."
- 🏢 **Meta (Feed Post Engagement Virality Cascade)**: "Meta's ranking engine evaluates the compounding amplification factor of content across consecutive reshare hops, where some hops invert or dampen engagement signals. Find the contiguous chain of hops yielding the highest combined virality multiplier."
- 🔍 **Google (Distributed Pipeline Throughput Multipliers)**: "Google Cloud Dataflow measures processing speedup and slowdown multipliers across sequential pipeline stages. Identify the contiguous sequence of stages that produces the maximum compounding throughput factor."
- 📦 **Amazon (Supply Chain Inventory Compound Growth Windows)**: "Amazon Supply Chain tracks compounding seasonal demand growth/contraction factors across consecutive promotional days. Compute the maximum compounding factor achievable from any contiguous window of promotional periods."

---

## Key Edge Cases to Speak Out Loud
- **Single Element Array (`N = 1`)**: e.g., `nums = [-3]` $\to$ Output must be `-3`, not `0` or `1`.
- **Zeroes in Array (`0`)**: A zero resets the running product chain. The optimal subarray either ends before `0`, starts after `0`, or evaluates to `0` if all individual elements are negative.
- **All Negative Numbers**:
  - Even number of negatives: Product of all non-zero elements is positive.
  - Odd number of negatives: e.g., `[-2, -3, -4]` $\to$ Maximum product is `12` (`[-3, -4]`).
- **Alternating Signs**: e.g., `[2, -5, 3, -2, -1]` $\to$ Negative minimum products must be preserved to flip into positive maximums upon encountering the next negative number.
- **Integer Overflow**: Continuous multiplications can exceed 32-bit signed integers $\to$ Use `long long` (64-bit) during computation.

---

## Follow-up Questions (Round 2)
1. **How do you return the actual subarray indices $[L, R]$ instead of just the product value?**
   - *Answer*: Track start indices for both `curr_max` and `curr_min`. When `nums[i]` starts a new chain alone, set start index to $i$. When multiplying by a negative number and swapping states, swap their respective tracking start indices. Record $(best\_L, best\_R)$ whenever `res` is updated.
2. **What if the array is circular (the subarray can wrap around the boundary)?**
   - *Answer*: If there are no zeros, the circular max product is either the standard maximum subarray product or the total array product divided by the minimum subarray product (with sign adjustments). With zeros, split at zero boundaries and evaluate prefix/suffix combinations.
3. **How do you handle floating-point numbers or stream inputs with potential numerical instability?**
   - *Answer*: For strictly positive numbers, transform product to sum using logarithms ($\log \prod x_i = \sum \log x_i$) and run standard Kadane's. For mixed signs, track the parity of negative numbers separately while accumulating log absolute values.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does standard additive Kadane's algorithm fail here?**
  - *A*: Multiplication is non-monotonic with negative values. A global/local minimum product (e.g., $-100$) becomes a large maximum ($+200$) when multiplied by a negative number (e.g., $-2$). Tracking only `curr_max` loses this potential.
- **Q: How does the Prefix & Suffix Two-Pass approach work?**
  - *A*: In an array with no zeros, an even number of negatives means the entire array product is maximum. An odd number of negatives means the maximum subarray is formed by excluding either the prefix before the first negative or the suffix after the last negative. Zeros reset the product to 1. Scanning left-to-right (prefix) and right-to-left (suffix) evaluates all candidate subarrays in $\mathcal{O}(N)$ time.
- **Q: What is the purpose of caching `temp_min` before computing `curr_min` and `curr_max`?**
  - *A*: If `curr_min` is updated first, `curr_max` would use the newly updated `curr_min` rather than the previous state $curr\_min_{i-1}$, corrupting the state transition. Alternatively, swap `curr_max` and `curr_min` when $nums[i] < 0$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Kadane's DP with Min/Max Tracking ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal)
```cpp
long long maxProduct(const vector<long long>& nums) {
    long long curr_min = 1, curr_max = 1, res = LLONG_MIN;
    for (long long x : nums) {
        long long temp_min = curr_min;
        curr_min = min({x, curr_max * x, curr_min * x});
        curr_max = max({x, curr_max * x, temp_min * x});
        res = max(res, curr_max);
    }
    return res;
}
```

### Approach 2: Prefix & Suffix Product Scan ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
long long maxProductPrefixSuffix(const vector<long long>& nums) {
    int n = nums.size();
    long long prefix = 1, suffix = 1, res = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        prefix = (prefix == 0 ? 1 : prefix) * nums[i];
        suffix = (suffix == 0 ? 1 : suffix) * nums[n - 1 - i];
        res = max({res, prefix, suffix});
    }
    return res;
}
```

### Approach 3: State-Swap Kadane's Variant
```cpp
long long maxProductSwap(vector<long long> nums) {
    long long curr_max = nums[0], curr_min = nums[0], res = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        if (nums[i] < 0) swap(curr_max, curr_min);
        curr_max = max(nums[i], curr_max * nums[i]);
        curr_min = min(nums[i], curr_min * nums[i]);
        res = max(res, curr_max);
    }
    return res;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | State Logic Complexity | Best Use Case |
|---|---|---|---|---|
| **Kadane's Min/Max Tracking** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Low (tracks min & max) | **FAANG Standard**: Intuitive, single-pass |
| **Prefix & Suffix Scan** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Very Low (symmetric passes) | Quickest to write, elegant zero handling |
| **State-Swap DP** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Low (swaps on negative) | Clear physical intuition on sign flips |
| **Brute Force Subarrays** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Trivial | Small $N \le 100$ verification only |

---

## Pitfalls & Code Bugs to Avoid
1. **Premature State Overwrite**: Updating `curr_min` before `curr_max` without a temporary variable or swap creates corrupted calculations using $curr\_min_i$ instead of $curr\_min_{i-1}$.
2. **Incorrect Result Initialization**: Initializing `res = 0` or `res = 1` fails on arrays with all negative numbers like `[-4]`. Always initialize `res = LLONG_MIN` or `nums[0]`.
3. **Ignoring Zero Reset in Prefix/Suffix**: In prefix/suffix scans, forgetting to reset `prefix = 1` or `suffix = 1` when reaching a `0` causes all subsequent elements in that direction to evaluate to `0`.
4. **Integer Overflow on 32-bit Types**: Products of numbers grow exponentially; standard 32-bit `int` easily overflows on inputs with large values. Use 64-bit `long long`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ — Single pass iterating through $N$ elements once.
- **Space Complexity**: $\mathcal{O}(1)$ — Only a constant number of scalar variables (`curr_min`, `curr_max`, `res`, `temp_min`) are stored.
