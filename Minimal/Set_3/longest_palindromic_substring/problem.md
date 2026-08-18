# Longest Palindromic Substring

## Problem Summary & Pattern
- **Problem**: Given a string $S$, find and return the longest contiguous substring in $S$ that reads the same forwards and backwards (a palindrome).
- **Core Pattern**: **Expand Around Center** ($O(N^2)$ Time, $O(1)$ Auxiliary Space) / **Manacher's Algorithm** ($O(N)$ Time, $O(N)$ Space).

---

## FAANG & Uber Interviewer Phrasings
- 🚗 **Uber**: *Trip Route Symmetry Detection* — Detect the longest palindromic sequence of landmark check-ins in a driver's route log to identify symmetric loop journeys.
- 🏢 **Meta**: *Symmetric User Post Extraction* — Extract the longest mirrored character sequence in user posts or bios for text analytics and anomaly detection.
- 🔍 **Google**: *DNA Sequence Substring Mirror Search* — Find the longest contiguous palindromic genomic sequence in a genome string of length $N$. Optimize from $O(N^2)$ to $O(N)$ using Manacher's Algorithm.
- 📦 **Amazon**: *ASIN Search Query Palindrome Matching* — Extract symmetric token patterns in product search queries to normalize barcode / alphanumeric product identifiers.

---

## Critical Edge Cases (To State Out Loud in Interview)
- **All Identical Characters**: `S = "aaaaa"` $\implies$ returns entire string `"aaaaa"`.
- **Even vs. Odd Length Palindromes**: `"abba"` (even center between `b` and `b`) vs `"racecar"` (odd center at `e`).
- **No Multi-Character Palindrome**: `S = "abcdef"` $\implies$ returns single character (e.g. `"a"`).
- **Single Character String ($N = 1$)**: `S = "a"` $\implies$ `"a"`.
- **Multiple Palindromes of Equal Maximum Length**: e.g., `S = "abacaba"` or `S = "bananas"`. Standard implementations return the first occurrence.

---

## Follow-up Questions (Round 2 Escalations)
1. **Optimal $O(N)$ Linear Time Complexity**: Can you find the longest palindromic substring in strictly $O(N)$ time?
   - *Solution*: **Manacher's Algorithm** preprocesses string with dummy boundary characters `#`, maintaining a palindrome radius array `P[i]` and tracking the rightmost boundary `R` and its center `C`.
2. **Count All Palindromic Substrings (LeetCode 647)**: How to count the *total number* of palindromic substrings rather than returning the longest one?
   - *Solution*: Use the same Expand Around Center approach, but increment `count++` every time `S[low] == S[high]` succeeds.
3. **Longest Palindromic Subsequence vs. Substring**: What if the characters do not need to be contiguous?
   - *Solution*: 2D Dynamic Programming ($O(N^2)$ time & space) using Longest Common Subsequence (LCS) of string $S$ and its reverse $S^R$.

---

## Common Cross-Questions & Probing Q&A

### Q: Why test both `j = 0` and `j = 1` in the Expand Around Center loop?
- **Reasoning**: Palindromes can have odd or even lengths.
  - `j = 0` initializes `low = i, high = i` to expand around a single character center (odd-length palindromes like `"aba"`).
  - `j = 1` initializes `low = i, high = i + 1` to expand around a pair of adjacent characters (even-length palindromes like `"abba"`).

### Q: Why is Expand Around Center preferred over 2D Dynamic Programming in interviews?
- Both Expand Around Center and 2D DP take $O(N^2)$ worst-case time.
- **DP Table Overhead**: 2D DP requires an $N \times N$ boolean matrix `dp[i][j]`, consuming $O(N^2)$ memory space.
- **Expand Around Center**: Uses only $O(1)$ auxiliary space and skips inner checks as soon as `S[low] != S[high]` fails, running much faster in practice.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Expand Around Center (Implemented)
```cpp
string longestPalindrome(string S) {
    int N = S.length(), max_len = 0, start_idx = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= 1; j++) { // j=0 (odd), j=1 (even)
            int low = i, high = i + j;
            while (low >= 0 && high < N && S[low] == S[high]) {
                int len = high - low + 1;
                if (len > max_len) {
                    max_len = len;
                    start_idx = low;
                }
                low--; high++;
            }
        }
    }
    return S.substr(start_idx, max_len);
}
```

### Approach 2: 2D Dynamic Programming ($O(N^2)$ Space)
```cpp
string longestPalindromeDP(string S) {
    int n = S.length();
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int max_len = 1, start = 0;

    for (int i = 0; i < n; i++) dp[i][i] = true;

    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            if (S[i] == S[j]) {
                if (j - i == 1 || dp[i + 1][j - 1]) {
                    dp[i][j] = true;
                    if (j - i + 1 > max_len) {
                        max_len = j - i + 1;
                        start = i;
                    }
                }
            }
        }
    }
    return S.substr(start, max_len);
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Expand Around Center** | $O(N^2)$ | $O(1)$ | Low | Optimal space for coding interviews ($N \le 10^3$) |
| **2D Dynamic Programming** | $O(N^2)$ | $O(N^2)$ | Moderate | Useful when range palindrome queries are needed |
| **Manacher's Algorithm** | $O(N)$ | $O(N)$ | High | Competitive programming / large inputs ($N \ge 10^5$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Calling `.substr()` inside the Expansion Loop**: Generating substrings inside the inner `while` loop adds an $O(N)$ overhead per expansion, degrading overall time complexity to $O(N^3)$. Maintain integer indices `start_idx` and `max_len` instead.
2. **Missing Even-Length Palindromes**: Only checking `low = i - 1, high = i + 1` (odd length) and omitting `low = i, high = i + 1` (even length).
3. **Out-of-Bounds Indexing**: Forgetting `low >= 0 && high < N` guards in the `while` loop.

---

## Time & Space Complexity
- **Time Complexity**: $O(N^2)$
  - There are $2N - 1$ possible palindrome centers.
  - Expanding from each center takes up to $O(N)$ character comparisons.
- **Auxiliary Space Complexity**: $O(1)$
  - Uses only scalar integer variables (`low`, `high`, `max_len`, `start_idx`).
