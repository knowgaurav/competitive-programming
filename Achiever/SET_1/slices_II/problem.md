# Arithmetic Slices II - Subsequence (Slices II)

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `a` of length `n`, return the total count of all **arithmetic subsequences** of length at least 3. An arithmetic subsequence has identical differences between consecutive elements, but elements do not need to be contiguous in the original array.
- **Core Pattern**: **2D Dynamic Programming with Hash Maps ($dp[i][\text{diff}]$)**.
  - Let $dp[i][d]$ be the number of arithmetic subsequences of length $\ge 2$ ending at index $i$ with common difference $d$.
  - For every pair of indices $(j, i)$ with $0 \le j < i$:
    - Compute difference $d = (long\ long)a[i] - a[j]$.
    - Let $count = dp[j][d]$ (the count of arithmetic sequences of length $\ge 2$ ending at $j$ with difference $d$).
    - Appending $a[i]$ to each of these sequences creates $count$ valid arithmetic subsequences of length $\ge 3$ ending at $i$. Thus:
      $$\text{res} = (\text{res} + count) \pmod{MOD}$$
    - The pair $(a[j], a[i])$ forms 1 new arithmetic subsequence of length 2 ending at $i$. Thus:
      $$dp[i][d] = (dp[i][d] + count + 1) \pmod{MOD}$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Historical Rider Trip Sequence Fare Progression)**: "Uber analyzed historical trip records for corporate accounts across non-consecutive days. Find all subsets of at least 3 historical trips ordered chronologically where ride fare adjustments or surge amounts follow an exact constant arithmetic progression."
- 🏢 **Meta (Creator Milestone Progression Sequences)**: "Meta's creator monetization team wants to identify creators experiencing consistent step-wise milestone jumps (e.g., +500 views per milestone). Count all chronological subsequences of at least 3 video releases that exhibit an identical view count increase."
- 🔍 **Google (Distributed Log Latency Trend Subsequences)**: "Google Cloud monitoring inspects an event log stream of timestamps/latencies. Identify the total count of non-contiguous event sequences (size $\ge 3$) that follow an exact periodic time delay interval $\Delta t$ to detect scheduled periodic bot requests."
- 📦 **Amazon (Supply Chain Inventory Tier Progression)**: "Amazon Fulfillment tracks inventory replenishment batches over time. Count the number of chronological order subsequences of 3 or more replenishment events where batch quantities increase by an identical uniform delta."

---

## Key Edge Cases to Speak Out Loud
- **Small Arrays ($N < 3$)**: Subsequences require at least 3 elements. Return `0` immediately when $N < 3$.
- **Integer Overflow on Difference ($a[i] - a[j]$)**: If elements span $[-2^{31}, 2^{31}-1]$, subtracting $a[i] - a[j]$ can overflow a 32-bit signed integer (e.g., $10^9 - (-10^9) = 2 \times 10^9$). Difference keys in hash maps must be 64-bit `long long`.
- **All Elements Equal (Zero Difference)**: e.g. `[7, 7, 7, 7, 7]`. Every subset of size $k \ge 3$ is arithmetic with difference $d = 0$. Total answer is $2^n - 1 - n - \frac{n(n-1)}{2}$. For $n=5$, result is $32 - 1 - 5 - 10 = 16$.
- **No Valid Subsequences**: Strictly non-arithmetic inputs (e.g., geometric sequences `[1, 2, 4, 8, 16]`) $\to$ returns `0`.
- **Duplicate Array Values**: Elements with identical values create multiple distinct valid index-subsequences. The DP naturally accounts for index-based distinctness.

---

## Follow-up Questions (Round 2)
1. **How do you find the Longest Arithmetic Subsequence (LeetCode 1027)?**
   - *Answer*: Instead of counting combinations, maintain max length: $dp[i][d] = \max(dp[i][d], dp[j][d] + 1)$ with base length 1. Return the global maximum across all $(i, d)$.
2. **Can we optimize lookup times if element values are bounded within $[-500, 500]$?**
   - *Answer*: Yes. Replace `unordered_map` with a 2D static array `int dp[N][1001]` indexed with offset $+500$. This eliminates hashing overhead, bucket pointer traversals, and CPU cache misses.
3. **How does this compare algorithmically to Arithmetic Slices I (Contiguous)?**
   - *Answer*: Contiguous subsegments only look at adjacent elements $a[i] - a[i-1] == a[i-1] - a[i-2]$, solvable in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space. Subsequences allow arbitrary element skipping, requiring all pairs $(j, i)$ to be evaluated in $\mathcal{O}(N^2)$ time with $\mathcal{O}(N^2)$ DP state space.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does $dp[i][d]$ track subsequences of length $\ge 2$ instead of only $\ge 3$?**
  - *A*: A length-3 sequence $(a[k], a[j], a[i])$ is constructed by extending the length-2 sequence $(a[k], a[j])$. Storing length $\ge 2$ in DP allows any future element $a[i]$ to immediately convert those into valid length $\ge 3$ subsequences and contribute to the total count.
- **Q: Why do we add $dp[j][d]$ to `res` before adding $1$ to $dp[i][d]$?**
  - *A*: $dp[j][d]$ contains sequences of length $\ge 2$. Appending $a[i]$ produces sequences of length $\ge 3$, which meet the problem requirement and are added to `res`. The $+1$ is the pair $(a[j], a[i])$ of length 2, which is stored in $dp[i][d]$ for future extension but is NOT counted in `res` yet.
- **Q: Why is `long long` essential for the hash map difference key?**
  - *A*: In C++, $a[i] - a[j]$ can exceed `INT_MAX` ($2^{31}-1$) or fall below `INT_MIN` ($-2^{31}$), triggering signed integer overflow and undefined behavior.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D DP with Hash Maps ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(N^2)$ Space - Standard Optimal)
```cpp
long long findArithmeticSeqMap(const int a[], int n) {
    if (n < 3) return 0;
    vector<unordered_map<long long, int>> dp(n);
    long long res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            long long diff = (long long)a[i] - a[j];
            int count = 0;
            auto it = dp[j].find(diff);
            if (it != dp[j].end()) count = it->second;
            res = (res + count) % MOD;
            dp[i][diff] = (dp[i][diff] + count + 1) % MOD;
        }
    }
    return res;
}
```

### Approach 2: Bounded Range DP with 2D Array ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(N \cdot \text{Range})$ Space)
```cpp
// When differences are bounded within [-MAX_DIFF, MAX_DIFF]
long long findArithmeticSeqArray(const int a[], int n, int max_diff) {
    if (n < 3) return 0;
    int range = 2 * max_diff + 1;
    vector<vector<int>> dp(n, vector<int>(range, 0));
    long long res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int diff = a[i] - a[j] + max_diff;
            int count = dp[j][diff];
            res = (res + count) % MOD;
            dp[i][diff] = (dp[i][diff] + count + 1) % MOD;
        }
    }
    return res;
}
```

### Approach 3: Brute Force Backtracking ($\mathcal{O}(2^N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
// Generates all 2^N subsequences and tests arithmetic property
// Feasible only for N <= 20
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Key Advantage | Best Use Case |
|---|---|---|---|---|
| **DP + Hash Maps** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N^2)$ | Handles arbitrary large integers without coordinate compression | **FAANG Standard**: General optimal solution |
| **DP + 2D Array Offset** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N \cdot R)$ | Maximum cache locality, zero hashing overhead | Small value ranges / competitive programming |
| **Brute Force Backtracking** | $\mathcal{O}(2^N)$ | $\mathcal{O}(N)$ | Trivial to implement | Sanity checks on small tests ($N \le 20$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Signed 32-bit Integer Overflow on Difference**: Calculating `int diff = a[i] - a[j]` without casting to `long long` causes silent overflow on extreme negative/positive inputs.
2. **Prematurely Adding Length-2 Pairs to Total Count**: Adding $count + 1$ directly to `res` instead of only $count$ counts length-2 pairs $(a[j], a[i])$ as valid arithmetic subsequences.
3. **Modulus Omission on Accumulation**: Forgetting `% MOD` during repeated additions can overflow intermediate integer variables.
4. **Iterating $j > i$**: The subsequence order must strictly preserve original array order $0 \le j < i$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2)$ — Double nested loop over all pairs $(j, i)$ where $0 \le j < i < N$, each performing $\mathcal{O}(1)$ average hash map lookup and insertion.
- **Space Complexity**: $\mathcal{O}(N^2)$ Auxiliary Space — Array of $N$ hash maps, storing at most $\mathcal{O}(N)$ differences per index.
