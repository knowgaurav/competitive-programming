# Longest Even Length Balanced Substring (Equal Sum of Left and Right Halves)

## Problem Summary & Core Pattern
- **Problem**: Given a digit string $S$ of length $N$, find the length of the longest even-length substring $S[i \dots j]$ ($j - i + 1 = 2k$) such that the sum of digits in the left half $S[i \dots i + k - 1]$ equals the sum of digits in the right half $S[i + k \dots j]$.
- **Core Pattern**: **Expand Around Center / 1D Prefix Sum Range Query**.
  - **Even Partition Center**: For an even-length substring, the dividing midpoint lies between adjacent characters $(i, i + 1)$ for $i \in [0, N - 2]$.
  - **$\mathcal{O}(1)$ Space Center Expansion**: Expand outward from each center $(i, i + 1)$ with two pointers $l \leftarrow l - 1$ and $r \leftarrow r + 1$, maintaining `left_sum` and `right_sum` incrementally.
  - **1D Prefix Sum**: Alternatively, precompute `pref[k] = sum(S[0...k-1])`. The left and right sums for any even window $[i, j]$ can be evaluated in $\mathcal{O}(1)$ without allocating an $\mathcal{O}(N^2)$ matrix.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Shift Half-Time Fare Symmetry)**: "Uber Driver analytics analyzes continuous shift intervals where trip earnings are logged hour by hour. A shift duration $2K$ is considered 'balanced' if the total earnings in the first $K$ hours match the earnings in the second $K$ hours. Find the maximum duration of such a balanced shift."
- 🏢 **Meta (Feed Engagement Symmetrical Window Detection)**: "Meta's Feed algorithm checks for bursts of symmetric user activity where the cumulative interaction score in the first half of a time window matches the second half. Determine the longest balanced engagement window."
- 🔍 **Google (Network Traffic Load Bilateral Symmetry)**: "Google Cloud Network Telemetry monitors packet load densities along sequential route hops. Find the longest even-length sequence of hops where the first half of hops carries the same cumulative byte weight as the second half."
- 📦 **Amazon (Warehouse Conveyor Weight Balancing)**: "Amazon Robotics conveyor belt carries item parcels with labeled weight values. Two robotic arms sort packages simultaneously from the left and right halves of a window. Find the longest contiguous parcel segment of even length where both halves have identical total weight."

---

## Key Edge Cases to Speak Out Loud
- **Length $< 2$ or No Valid Substring**: E.g., `"1234"` $\to$ no even substring with equal sum halves exists $\to$ return `0`.
- **All Identical Digits (e.g., `"555555"`)**: Any even-length substring is balanced. Maximum length is $N$ if $N$ is even, or $N - 1$ if $N$ is odd.
- **Zeros Present (e.g., `"00"`, `"1001"`)**: Zeros contribute 0 to the sum. `"00"` is a valid balanced substring of length 2.
- **Large $N$ Stack Overflow Prevention**: Declaring `int prefix[N][N]` on the stack causes immediate stack overflow crashes for $N \ge 1000$ (requires $\approx 8\text{ MB}$ stack memory). Use 1D Prefix Sum (`vector<int> pref(N + 1)`) or $\mathcal{O}(1)$ space Center Expansion.
- **Odd Length Input Strings**: The maximum possible answer for odd $N$ is at most $N - 1$.

---

## Follow-up Questions (Round 2)
1. **Can we achieve $\mathcal{O}(1)$ auxiliary space without any prefix arrays?**
   - *Answer*: Yes, use **Expand Around Center**. For every pair of adjacent indices $(i, i + 1)$, initialize `left_sum = 0, right_sum = 0`, and expand $l$ leftward and $r$ rightward step by step. This uses $\mathcal{O}(1)$ extra memory.
2. **Can we optimize to terminate early when searching for the longest substring?**
   - *Answer*: Check even lengths in descending order: for $\text{len} = (N / 2) \times 2$ down to 2, check all starting positions $i$. The first valid substring found is guaranteed to be maximal, allowing immediate return.
3. **What if the string contains negative weights or general integers?**
   - *Answer*: The 1D prefix sum approach works identically for any sequence of numbers (negative, zero, or positive), as sum equality `pref[mid] - pref[i] == pref[j + 1] - pref[mid]` is purely arithmetic.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does Expand Around Center for sum equality NOT break early on a sum mismatch?**
  - *A*: In Palindrome expansion, a character mismatch permanently breaks palindromic symmetry. In sum equality, adding more digits to the left and right can rebalance the sums later (e.g., in `"1538"`, `"5"` $\neq$ `"3"`, but `"15"` has sum 6 and `"38"` has sum 11; if further extended, sums can balance). Hence, expansion must continue to boundaries.
- **Q: Why is 1D Prefix Sum $\mathcal{O}(N)$ preferred over 2D Matrix $\mathcal{O}(N^2)$?**
  - *A*: Any subarray sum can be computed as $\text{pref}[R + 1] - \text{pref}[L]$ in $\mathcal{O}(1)$ using a 1D array of size $N + 1$. A 2D matrix wastes $\mathcal{O}(N^2)$ memory to store redundant subsegment sums.
- **Q: How does Descending Length Iteration improve average runtime?**
  - *A*: If the longest balanced substring is close to $N$, descending search finds it in the first few iterations and returns immediately, achieving $\mathcal{O}(N)$ best-case time instead of always doing full $\mathcal{O}(N^2)$ work.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Expand Around Center ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(1)$ Auxiliary Space - Optimal Space)
```cpp
int findLengthExpandAroundCenter(const string& s) {
    int n = s.length();
    int max_len = 0;

    for (int i = 0; i < n - 1; i++) {
        int l = i, r = i + 1;
        int left_sum = 0, right_sum = 0;

        while (l >= 0 && r < n) {
            left_sum += (s[l] - '0');
            right_sum += (s[r] - '0');

            if (left_sum == right_sum) {
                max_len = max(max_len, r - l + 1);
            }
            l--;
            r++;
        }
    }
    return max_len;
}
```

### Approach 2: 1D Prefix Sum with Descending Length Search ($\mathcal{O}(N^2)$ Worst, $\mathcal{O}(1)$ Best Time, $\mathcal{O}(N)$ Space)
```cpp
int findLengthPrefixSumDescending(const string& s) {
    int n = s.length();
    vector<int> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + (s[i] - '0');
    }

    // Check even lengths from largest possible down to 2
    for (int len = (n / 2) * 2; len >= 2; len -= 2) {
        int k = len / 2;
        for (int i = 0; i <= n - len; i++) {
            int left_sum = pref[i + k] - pref[i];
            int right_sum = pref[i + 2 * k] - pref[i + k];
            if (left_sum == right_sum) {
                return len; // First match is guaranteed maximum
            }
        }
    }
    return 0;
}
```

### Approach 3: 2D Matrix DP / Precomputation ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(N^2)$ Space - Memory Heavy)
```cpp
int findLength2DMatrix(const string& s) {
    int n = s.length();
    vector<vector<int>> sum(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) {
        int curr = 0;
        for (int j = i; j < n; j++) {
            curr += (s[j] - '0');
            sum[i][j] = curr;
        }
    }

    int max_len = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j += 2) {
            int mid = (i + j) / 2;
            if (sum[i][mid] == sum[mid + 1][j]) {
                max_len = max(max_len, j - i + 1);
            }
        }
    }
    return max_len;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Early Exit? | Best Use Case |
|---|---|---|---|---|
| **Expand Around Center** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | No | **FAANG Standard**: Zero extra memory |
| **1D Prefix Sum (Descending)** | $\mathcal{O}(N^2)$ worst / $\mathcal{O}(N)$ best | $\mathcal{O}(N)$ | **Yes** | Best practical runtime |
| **2D Matrix Precomputation** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N^2)$ | No | Small $N$ only; high memory overhead |

---

## Pitfalls & Code Bugs to Avoid
1. **Stack Overflow on `int prefix[N][N]`**: Allocating $N \times N$ VLA on the stack overflows the stack for $N \ge 1000$. Use $\mathcal{O}(1)$ center expansion or 1D vector.
2. **Early Break on Sum Mismatch**: Breaking the expansion loop when `left_sum != right_sum` produces wrong answers because sums can rebalance as outer digits are added.
3. **Midpoint Off-by-One**: For window $[i, j]$ of even length $\text{len} = j - i + 1$, midpoint separator is $i + \text{len} / 2$, meaning left half is $[i, i + \text{len}/2 - 1]$ and right half is $[i + \text{len}/2, j]$.
4. **Checking Odd Window Lengths**: Only check windows with even length ($j - i + 1 \pmod 2 == 0$).

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2)$ total time ($N - 1$ centers, expanding up to $N / 2$ steps each; or $\mathcal{O}(1)$ range sum checks over $\mathcal{O}(N^2)$ pairs).
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space using Expand Around Center ($\mathcal{O}(N)$ Auxiliary Space using 1D Prefix Sum).
