# Message Decoding (Decode Ways)

## Problem Summary & Core Pattern
- **Problem**: Given a numeric string $S$ consisting of digits, count the total number of valid ways to decode it into alphabetical letters ('1' $\to$ 'A', '2' $\to$ 'B', ..., '26' $\to$ 'Z') modulo $10^9+7$.
- **Core Pattern**: **1D Linear Dynamic Programming / Fibonacci Transition**. At index $i$:
  - Single digit choice: valid if $S[i] \neq '0'$.
  - Two digit choice: valid if substring $S[i \dots i+1]$ forms a number between $10$ and $26$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Promo Code Stream Parser)**: "An Uber dispatch system receives an encrypted numeric stream representing promotional reward codes. Each code maps digits $1 \dots 26$ to internal reward tiers. Calculate the total number of distinct valid promo code combinations the stream can represent."
- 🏢 **Meta (Chat Encoded Stream Decoder)**: "Meta Messenger receives compressed numeric payload strings over low-bandwidth channels. Each numeric token $1 \dots 26$ decodes to an emoji token. Determine how many valid emoji sequence interpretations exist for a given payload."
- 🔍 **Google (Protobuf Numeric ID Parsing)**: "A Google Cloud telemetry parser receives serialized numerical string IDs. The decoder converts sub-chunks of length 1 or 2 into character flags ($1 \to 'A', \dots, 26 \to 'Z'$). Compute the total count of valid decoded message streams."
- 📦 **Amazon (Warehouse SKU Numeric Disambiguation)**: "Amazon automated scanners read damaged barcode sequences containing numeric digits. Identify the number of valid item SKU letter combinations the barcode could correspond to."

---

## Key Edge Cases to Speak Out Loud
- **Leading Zero (`"0"` or `"06"`)**: A leading `'0'` cannot be decoded on its own or as a start of a pair; total ways = `0`.
- **Valid Trailing Zero (`"10"` or `"20"`)**: `'0'` must be bound with preceding `'1'` or `'2'` (1 way).
- **Invalid Zero (`"30"`, `"70"`, `"00"`)**: Cannot pair `'0'` with `'3'` or `'0'`; total ways = `0`.
- **Boundaries $26$ vs $27$ (`"26"` vs `"27"`)**: `"26"` yields 2 ways (`"Z"` or `"BF"`), whereas `"27"` yields 1 way (`"BG"` because 27 $> 26$).
- **Single Character String (`"7"`)**: Returns `1` if non-zero, `0` if `'0'`.

---

## Follow-up Questions (Round 2)
1. **Decode Ways II with Wildcards (LeetCode 639)**: "What if the message contains `'*'` which can represent any digit from $1$ to $9$?"
   - *Answer*: Extend DP transition logic to multiply counts based on wildcard matching possibilities ($1 \dots 9$ for single wildcard, $11 \dots 19, 21 \dots 26$ for double wildcards). $\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space.
2. **Reconstruct All Decoded Strings**: "What if interviewer asks to return *all actual string combinations* instead of just the count?"
   - *Answer*: Use Backtracking / DFS path tracking ($\mathcal{O}(2^N)$ time and space in worst case).
3. **Space Optimization**: "Can you optimize auxiliary space to $\mathcal{O}(1)$?"
   - *Answer*: Replace the DP table with two variables (`prev1` and `prev2`) tracking $dp[i-1]$ and $dp[i-2]$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does this problem resemble Fibonacci sequence transitions?**
  - *A*: Because at each step we can take either 1 step (1 digit) or 2 steps (2 digits). The recurrence relation $dp[i] = dp[i-1] + dp[i-2]$ is identical to Fibonacci, subject to valid digit constraints.
- **Q: How does Top-Down Memoization compare to Bottom-Up Tabulation for this problem?**
  - *A*: Top-down recursion has recursion stack depth $\mathcal{O}(N)$. Bottom-up tabulation runs in 1 iterative loop and can run in $\mathcal{O}(1)$ space using 2 variables.
- **Q: Why is modulo arithmetic necessary?**
  - *A*: The number of valid decode ways grows exponentially (up to $2^{N/2}$). Applying `% MOD` ($10^9+7$) prevents 64-bit integer overflow.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Space-Optimized Iterative DP ($\mathcal{O}(1)$ Space - Production Optimal)
```cpp
int numDecodingsOptimized(string s) {
    int n = s.length();
    if (n == 0 || s[0] == '0') return 0;
    
    long long prev2 = 1, prev1 = 1;
    for (int i = 1; i < n; i++) {
        long long curr = 0;
        int single_digit = s[i] - '0';
        int double_digit = (s[i - 1] - '0') * 10 + single_digit;
        
        if (single_digit >= 1) curr = (curr + prev1) % MOD;
        if (double_digit >= 10 && double_digit <= 26) curr = (curr + prev2) % MOD;
        
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

### Approach 2: Bottom-Up Tabulation DP ($\mathcal{O}(N)$ Space)
```cpp
int numDecodingsTabulation(string s) {
    int n = s.length();
    if (n == 0 || s[0] == '0') return 0;
    
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    dp[1] = 1;
    
    for (int i = 2; i <= n; i++) {
        if (s[i - 1] != '0') dp[i] = (dp[i] + dp[i - 1]) % MOD;
        int two_digit = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (two_digit >= 10 && two_digit <= 26) dp[i] = (dp[i] + dp[i - 2]) % MOD;
    }
    return dp[n];
}
```

### Approach 3: Top-Down Memoization (Current Solution)
```cpp
int helper(int lvl, string &S, int N, vector<int> &dp) {
    if (lvl >= N) return 1;
    if (dp[lvl] != -1) return dp[lvl];
    
    int res = 0;
    if (S[lvl] != '0') {
        res = (res + helper(lvl + 1, S, N, dp)) % MOD;
    }
    if (lvl + 1 < N) {
        if (S[lvl] == '1' || (S[lvl] == '2' && S[lvl + 1] <= '6')) {
            res = (res + helper(lvl + 2, S, N, dp)) % MOD;
        }
    }
    return dp[lvl] = res;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Stack Risk | Best Use Case |
|---|---|---|---|---|
| **Space-Optimized Iterative** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | None | Optimal FAANG solution |
| **Bottom-Up Tabulation** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | None | Easy state table inspection |
| **Top-Down Memoization** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Depth $N$ | Recursive subproblem formulation |

---

## Pitfalls & Code Bugs to Avoid
1. **Allowing Single Digit `'0'`**: Treating `'0'` as a valid single digit (mapping it to 'A' or null), which corrupts decoding paths.
2. **Missing Out-of-Bounds Check for 2-Digit Pairs**: Attempting to read `S[lvl+1]` when `lvl+1 >= N`.
3. **Invalid 2-Digit Bounds**: Allowing numbers like `05` or `27` to count as valid 2-digit encodings (must be $10 \le \text{val} \le 26$).
4. **Missing Modulo Arithmetic**: Adding $dp$ states without `% MOD`, causing overflow for large $N$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single linear pass scanning the string of length $N$.
- **Space Complexity**: $\mathcal{O}(N)$ auxiliary space for DP table / memoization array + recursion call stack (can be optimized to $\mathcal{O}(1)$ space using 2 variables).
