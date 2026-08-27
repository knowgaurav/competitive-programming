# Playing with Binary Array (Subarrays with Ratio of 0s to 1s Equal to X:Y)

## Problem Summary & Core Pattern
- **Problem**: Given a binary array `nums` of length $N$ (containing only $0$s and $1$s) and two positive integers $X$ and $Y$, count the total number of non-empty contiguous subarrays where the ratio of the count of $0$s to the count of $1$s is exactly $X : Y$ (i.e., $\text{count}(0) \times Y = \text{count}(1) \times X$).
- **Core Pattern**: **Weighted Transformation + Prefix Sum with Frequency Hash Map**.
  - **Transformation Invariant**: Replace each $0$ with $+Y$ and each $1$ with $-X$.
  - In any subarray from index $L$ to $R$ with $c_0$ zeros and $c_1$ ones:
    $$\Delta \text{sum} = c_0 \cdot (+Y) + c_1 \cdot (-X) = c_0 Y - c_1 X$$
  - The ratio $\frac{c_0}{c_1} = \frac{X}{Y}$ holds if and only if $\Delta \text{sum} = 0$.
  - Using prefix sums: $\text{prefix}[R] - \text{prefix}[L - 1] = 0 \iff \text{prefix}[R] = \text{prefix}[L - 1]$.
  - Maintain a hash map of prefix sum frequencies with base case `freq[0] = 1`. For each prefix sum seen, add `freq[running_sum]` to the answer.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Cancellation to Completion Ratio Window Audits)**: "Uber Driver Operations monitors completed trips (`1`) vs driver-initiated cancellations (`0`). Operations team triggers bonus multiplier windows whenever a driver's trip log segment achieves a strict target ratio of cancellations to completions equal to $X : Y$. Given a binary trip log of length $N$, find how many continuous trip windows meet this exact ratio."
- 🏢 **Meta (Feed Ad-to-Organic Post Ratio Balancing)**: "Meta's Feed algorithm injects organic posts (`0`) and sponsored ads (`1`). Quality audits require finding subsegments of feed views where the proportion of organic posts to sponsored ads precisely matches a regulatory ratio $X : Y$. Compute the total number of compliant feed intervals."
- 🔍 **Google (RPC Cache Hit vs Miss Ratio Tracking)**: "Google SRE telemetry records a stream of binary cache outcomes (`1` for cache hits, `0` for cache misses). Find the number of contiguous request time windows that maintain an exact hit-to-miss ratio $Y : X$ for load balancer capacity planning."
- 📦 **Amazon (Prime vs Standard Delivery Batching)**: "Amazon Logistics sorts packages on a conveyor belt into Standard (`0`) and Prime Express (`1`). A robotic batching station packages contiguous conveyor runs whenever the ratio of Standard to Prime packages equals $X : Y$. Count how many valid package batches can be formed."

---

## Key Edge Cases to Speak Out Loud
- **Base Case Initialization (`freq[0] = 1`)**: Must seed prefix sum 0 before processing the first element; otherwise, valid subarrays starting at index $0$ ($L = 0$) will not be counted.
- **All 0s or All 1s**: If the array consists purely of 0s or purely of 1s, non-zero positive ratios $X : Y$ can never be satisfied (result $= 0$).
- **$X = Y = 1$ (Equal 0s and 1s - LeetCode 525)**: $0 \to +1$ and $1 \to -1$. Reduces to standard zero-sum subarray counting.
- **Large Result Overflow ($N = 10^5$)**: If every subarray satisfies the condition, maximum count is $\frac{N(N+1)}{2} \approx 5 \times 10^9$, requiring `long long` for `res`.
- **Simplifying with $\gcd(X, Y)$**: If $X = 4, Y = 6$, dividing both by $\gcd(4, 6) = 2 \implies X = 2, Y = 3$ prevents unnecessary value expansion in prefix sums.

---

## Follow-up Questions (Round 2)
1. **What if we want the LONGEST subarray with ratio $X : Y$ instead of the count?**
   - *Answer*: Instead of storing frequencies in the map, store the *first seen index* `first_index[prefix_sum]`. When `prefix_sum` is seen again at index $i$, subarray length is $i - \text{first\_index}[\text{prefix\_sum}]$. Maximize this over all $i$.
2. **Can we achieve $\mathcal{O}(N)$ deterministic time without hash collisions / hash overhead?**
   - *Answer*: If $N \cdot (X + Y)$ is within memory limits ($\le 10^7$), allocate a direct-indexed offset vector `vector<int> freq(N * X + N * Y + 1, 0)` with offset $N \cdot X$, avoiding all hash map overhead.
3. **What if the array has 3 distinct categories with ratio $X : Y : Z$?**
   - *Answer*: Maintain two simultaneous balances: $b_1 = c_0 Y - c_1 X$ and $b_2 = c_0 Z - c_2 X$. Use a pair `(b1, b2)` as the hash map key. A subarray is valid if both balances repeat.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does mapping $0 \to +Y$ and $1 \to -X$ guarantee the ratio $X:Y$ rather than $Y:X$?**
  - *A*: If a subarray has $c_0$ zeros and $c_1$ ones, the subarray sum is $c_0(+Y) + c_1(-X) = c_0 Y - c_1 X$. Setting this to $0$ gives $c_0 Y = c_1 X \implies \frac{c_0}{c_1} = \frac{X}{Y}$.
- **Q: Why is standard Two Pointers / Sliding Window not applicable here?**
  - *A*: The ratio condition is non-monotonic. Extending the window with more elements can cause the running ratio to cross $X:Y$ multiple times in any direction, making shrink/expand decisions ambiguous.
- **Q: How does $\gcd(X, Y)$ reduction help in practice?**
  - *A*: Large inputs like $X = 10^8, Y = 10^8$ could cause intermediate prefix sum overflow if multiplied directly. Reducing by $\gcd(X, Y)$ normalizes to $X = 1, Y = 1$, keeping prefix values small and within standard range.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Prefix Sum + Hash Map ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space - Optimal)
```cpp
long long countSubarraysWithRatioHashMap(const vector<int>& nums, int X, int Y) {
    int g = std::gcd(X, Y);
    X /= g; Y /= g;

    unordered_map<long long, int> freq;
    freq[0] = 1;
    long long running_sum = 0, total = 0;

    for (int num : nums) {
        running_sum += (num == 0 ? +Y : -X);
        if (freq.count(running_sum)) {
            total += freq[running_sum];
        }
        freq[running_sum]++;
    }
    return total;
}
```

### Approach 2: Direct-Indexed Offset Vector ($\mathcal{O}(N)$ Deterministic Time, $\mathcal{O}(N(X+Y))$ Space - Cache Friendly)
```cpp
long long countSubarraysWithRatioDirectArray(const vector<int>& nums, int X, int Y) {
    int n = nums.size();
    int g = std::gcd(X, Y);
    X /= g; Y /= g;

    int offset = n * X;
    vector<int> freq(n * X + n * Y + 1, 0);
    freq[offset] = 1;

    long long running_sum = 0, total = 0;
    for (int num : nums) {
        running_sum += (num == 0 ? +Y : -X);
        int idx = offset + running_sum;
        total += freq[idx];
        freq[idx]++;
    }
    return total;
}
```

### Approach 3: Brute Force Counting ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(1)$ Space - Baseline)
```cpp
long long countSubarraysWithRatioBruteForce(const vector<int>& nums, int X, int Y) {
    int n = nums.size();
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long c0 = 0, c1 = 0;
        for (int j = i; j < n; j++) {
            if (nums[j] == 0) c0++;
            else c1++;
            if (c0 * Y == c1 * X) total++;
        }
    }
    return total;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Deterministic? | Best Use Case |
|---|---|---|---|---|
| **Prefix Sum + Hash Map** | $\mathcal{O}(N)$ avg | $\mathcal{O}(N)$ | No (Hash collisions) | **FAANG Standard**: General large $X, Y$ |
| **Direct Offset Vector** | $\mathcal{O}(N)$ worst-case | $\mathcal{O}(N(X+Y))$ | Yes | Small $X, Y$, maximum execution speed |
| **Brute Force Counting** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Yes | Small inputs ($N \le 1000$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing `freq[0] = 1`**: Forgetting to record initial prefix sum `0` ignores all valid subarrays that start at index $0$.
2. **Inverted Ratio Weighting**: Setting $0 \to +X$ and $1 \to -Y$ looks for ratio $Y:X$ instead of $X:Y$.
3. **32-Bit Integer Overflow**: Subarray count can exceed $2^{31} - 1$; both `running_sum` and `res` must be 64-bit integers.
4. **Division by Zero on Direct Ratio Check**: Checking `c0 / c1 == X / Y` causes runtime division by zero when $c_1 = 0$. Cross-multiplication `c0 * Y == c1 * X` is always safe.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single linear pass through the array with $\mathcal{O}(1)$ average hash map lookups.
- **Space Complexity**: $\mathcal{O}(N)$ Auxiliary Space to store unique prefix sum frequencies.
