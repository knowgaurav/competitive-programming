# Arithmetic Slices (Slices 1)

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `a` of size `n`, return the number of contiguous arithmetic subarrays (slices) of length at least 3. A contiguous subarray is arithmetic if the difference between any two consecutive elements is identical throughout the subarray.
- **Core Pattern**: **Dynamic Programming / Constant-Space Running Streak Accumulation**.
  - For any element at index $i \ge 2$, if $a[i] - a[i-1] == a[i-1] - a[i-2]$, appending $a[i]$ extends all arithmetic slices ending at $i-1$ by one element, plus forms one new 3-element base slice $[a[i-2], a[i-1], a[i]]$.
  - State Transition:
    $$dp[i] = dp[i-1] + 1 \quad \text{if } a[i] - a[i-1] == a[i-1] - a[i-2]$$
    $$dp[i] = 0 \quad \text{otherwise}$$
  - $\text{Total Slices} = \sum_{i=2}^{n-1} dp[i]$.
  - Since $dp[i]$ only depends on $dp[i-1]$, space can be optimized to $\mathcal{O}(1)$ using a single running counter.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Steady Vehicle Acceleration & Cruise Detection)**: "Uber's telematics and GPS engine records vehicle speeds sampled at regular timestamp intervals. To detect smooth, steady-acceleration trip phases (where speed changes at a constant rate with zero jerk), count all contiguous time windows of at least 3 timestamp samples where acceleration remains constant."
- 🏢 **Meta (Linear User Engagement Growth Spurt Detection)**: "Meta's creator analytics tracks daily viewer counts. Identify periods of steady linear engagement growth or decay by calculating the number of continuous intervals lasting 3 or more days where the daily delta in views is identical."
- 🔍 **Google (Constant Delta Telemetry Metric Windows)**: "Google Cloud monitoring tracks network packet latencies across consecutive hops. To diagnose linear queue build-ups or steady clock drift, compute the number of contiguous telemetry sample segments of size $\ge 3$ having uniform latency step differences."
- 📦 **Amazon (Automated Warehouse Conveyor Sorter Acceleration)**: "Amazon Robotics tracks conveyor belt sensor readings over consecutive check-points. Identify all contiguous sub-tracks of length at least 3 sensors that maintain a constant speed differential to verify mechanical calibration."

---

## Key Edge Cases to Speak Out Loud
- **Small Arrays ($N < 3$)**: Slices require a minimum length of 3. If $n < 3$, return `0` immediately.
- **No Arithmetic Slices**: e.g., `[1, 2, 4, 8, 16]` (geometric progression, differences `[1, 2, 4, 8]`) $\to$ return `0`.
- **All Elements Identical (Zero Difference)**: e.g., `[5, 5, 5, 5, 5]` $\to$ Common difference is `0`. All contiguous subarrays of size $\ge 3$ are valid: length 5 array has $1 + 2 + 3 = 6$ slices.
- **Decreasing / Negative Differences**: e.g., `[9, 7, 5, 3, 1]` ($\Delta = -2$) or `[-5, -3, -1, 1]` ($\Delta = +2$) $\to$ Differences with negative signs must be handled correctly without absolute value truncation.
- **Difference Integer Overflow**: If elements span $[-10^9, 10^9]$, computing $a[i] - a[i-1]$ can exceed 32-bit signed integer limits. Cast to 64-bit `long long` when evaluating differences.

---

## Follow-up Questions (Round 2)
1. **How do you solve Arithmetic Slices II - Subsequence (where elements do not need to be contiguous)?**
   - *Answer*: Contiguous uses $\mathcal{O}(N)$ DP / two pointers, whereas the subsequence variant requires an array of hash maps `vector<unordered_map<long long, int>> dp(n)`. For each pair $(j, i)$ with $j < i$, difference $d = a[i] - a[j]$, $count = dp[j][d]$, $dp[i][d] += count + 1$, adding $count$ to total (since valid subsequences require length $\ge 3$). Runs in $\mathcal{O}(N^2)$ time and $\mathcal{O}(N^2)$ space.
2. **Can this be solved on an unbounded streaming data input in $\mathcal{O}(1)$ memory?**
   - *Answer*: Yes. Maintain the last two seen elements, the current common difference, and the running streak count `curr_streak`. As each new element arrives, if it matches the difference, increment `curr_streak` and add it to `total_slices`; otherwise reset `curr_streak = 0`. Process each element in $\mathcal{O}(1)$ time with $\mathcal{O}(1)$ auxiliary memory.
3. **How do you return the actual slice start and end index pairs $[L, R]$ or find the longest single arithmetic slice?**
   - *Answer*: Find contiguous maximal arithmetic segments $[L, R]$ of length $k = R - L + 1 \ge 3$. The longest slice is the segment with maximum $k$. To generate all index pairs, for every maximal segment $[L, R]$, iterate all $(i, j)$ with $L \le i \le j \le R$ and $j - i + 1 \ge 3$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does $dp[i] = dp[i-1] + 1$ hold when $a[i] - a[i-1] == a[i-1] - a[i-2]$?**
  - *A*: If there are $k$ arithmetic slices ending at index $i-1$, appending $a[i]$ extends all $k$ slices to end at $i$. In addition, the 3 elements $[a[i-2], a[i-1], a[i]]$ form exactly 1 new minimal arithmetic slice of length 3. Thus, exactly $k + 1$ arithmetic slices end at index $i$.
- **Q: How does the DP sum relate to the combinatorial formula $\frac{(L - 2)(L - 1)}{2}$?**
  - *A*: A contiguous arithmetic block of length $L \ge 3$ contains $\sum_{k=1}^{L-2} k = \frac{(L-2)(L-1)}{2}$ arithmetic slices. The DP approach simply calculates this triangle number incrementally ($1 + 2 + \dots + (L-2)$) as each matching element extends the streak.
- **Q: What is the optimal space complexity and how do we achieve it?**
  - *A*: $\mathcal{O}(1)$ space. Notice $dp[i]$ only ever refers to $dp[i-1]$. We can replace the array with a single scalar integer variable `curr_count`, resetting to `0` whenever a difference mismatch occurs.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Space-Optimized Running Streak ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal)
```cpp
long long findArithmeticSeqOptimized(const int a[], int n) {
    if (n < 3) return 0;
    long long total = 0;
    int curr_count = 0;

    for (int i = 2; i < n; i++) {
        if ((long long)a[i] - a[i - 1] == (long long)a[i - 1] - a[i - 2]) {
            curr_count++;
            total += curr_count;
        } else {
            curr_count = 0;
        }
    }
    return total;
}
```

### Approach 2: Two-Pointer / Maximal Window Decomposition ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
long long findArithmeticSeqTwoPointers(const int a[], int n) {
    if (n < 3) return 0;
    long long total = 0;
    int i = 0;

    while (i < n - 2) {
        long long diff = (long long)a[i + 1] - a[i];
        int j = i + 1;
        while (j < n - 1 && (long long)a[j + 1] - a[j] == diff) {
            j++;
        }
        long long len = j - i + 1;
        if (len >= 3) {
            total += (len - 1) * (len - 2) / 2;
        }
        i = j;
    }
    return total;
}
```

### Approach 3: DP Table / Array Accumulation ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
long long findArithmeticSeqDP(const int a[], int n) {
    if (n < 3) return 0;
    vector<int> dp(n, 0);
    for (int i = 2; i < n; i++) {
        if ((long long)a[i] - a[i - 1] == (long long)a[i - 1] - a[i - 2]) {
            dp[i] = dp[i - 1] + 1;
        }
    }
    return accumulate(dp.begin(), dp.end(), 0LL);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | State Logic Complexity | Best Use Case |
|---|---|---|---|---|
| **Space-Optimized DP (Running Streak)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Very Low (1 scalar tracker) | **FAANG Standard**: Cleanest single pass |
| **Two-Pointer / Combinatorics** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Low (find maximal intervals) | Best when intervals/longest slice needed |
| **DP Array Accumulation** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Low (explicit array tracking) | Clear educational step before space reduction |
| **Brute Force (All Subarrays)** | $\mathcal{O}(N^3)$ or $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Trivial | Small $N \le 100$ sanity testing |

---

## Pitfalls & Code Bugs to Avoid
1. **Loop Starting Index & Boundary Checks**: Starting loop at $i = 0$ or $i = 1$ when indexing $i-2$ leads to out-of-bounds array access / undefined behavior. Always start at $i = 2$ and check $n < 3$.
2. **Missing Streak Reset on Mismatch**: Forgetting `curr = 0` (or `dp[i] = 0`) when differences don't match causes old arithmetic streaks to incorrectly leak into disconnected segments.
3. **Fixed-Size DP Buffer Overflows**: Static allocation like `int dp[100010]` risks buffer overrun if $N > 100,000$. Use dynamic allocation or space-optimized $\mathcal{O}(1)$ scalar variables.
4. **Integer Overflow in Differences**: Computing differences of values near `INT_MAX` and `INT_MIN` directly in 32-bit `int` causes signed integer overflow. Cast to `long long`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ — Single pass through the array of length $N$ performing constant $\mathcal{O}(1)$ arithmetic checks per element.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space — Requires only scalar running counters (`curr_count`, `total`).
