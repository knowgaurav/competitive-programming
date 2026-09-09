# Longest Common Substring

## Problem Summary & Core Pattern
- **Problem**: Given two strings $s_1$ and $s_2$ of lengths $N$ and $M$ respectively, find the length of the longest contiguous substring that appears in both strings.
- **Core Pattern**: **2D Suffix-Match Dynamic Programming / Diagonal Contiguity Extension**.
  - State: Let $dp[i][j]$ represent the length of the longest common contiguous suffix of prefixes $s_1[0 \dots i-1]$ and $s_2[0 \dots j-1]$.
  - **Recurrence**:
    $$dp[i][j] = \begin{cases} 1 + dp[i-1][j-1], & \text{if } s_1[i-1] == s_2[j-1] \\ 0, & \text{if } s_1[i-1] \ne s_2[j-1] \end{cases}$$
  - **Base Case**: $dp[i][0] = 0$ and $dp[0][j] = 0$ for all $i, j$ (empty prefixes have 0 common substring length).
  - **Result**: Global maximum across the entire table: $\max_{1 \le i \le N, 1 \le j \le M} dp[i][j]$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (GPS Route Overlap & Shared Highway Corridor Matching)**: "Two Uber drivers are on active trips. Their turn-by-turn route trajectories are encoded into ordered sequence strings of road segment IDs $s_1$ and $s_2$. To coordinate high-occupancy toll (HOT) lane vehicle convoys and shared toll discounts, the dispatch engine needs to detect the longest contiguous sequence of shared road segments between both trips. Find the length of this longest shared corridor."
- 🏢 **Meta (Feed Plagiarism Detection & Spam Fingerprinting)**: "In Meta's automated content integrity pipeline, botnets duplicate scam posts into Facebook Groups or Instagram comments with minor leading/trailing noise. Posts are tokenized into character sequences $s_1$ and $s_2$. Find the length of the longest verbatim phrase (contiguous common substring) shared between a flagged post and a database of banned templates."
- 🔍 **Google (Bioinformatics Genetic Sequence Alignment & Conserved Motifs)**: "Google DeepMind genomics researchers compare DNA base-pair sequences $s_1$ and $s_2$ from two biological samples. An unmutated functional genetic marker appears as an unbroken, contiguous nucleotide sequence in both genomes. Compute the length of the longest identical conserved motif present in both genomes."
- 📦 **Amazon (Warehouse Barcode Scan Reconciliation)**: "In an Amazon sortation center, two different high-speed optical barcode scanners capture tracking serials $s_1$ and $s_2$ on damaged labels. Due to lighting artifacts, scanners produce different surrounding prefixes and suffixes. Find the length of the longest contiguous tracking string shared by both scanner reads to reconcile the package identity."

---

## Key Edge Cases to Speak Out Loud
- **Completely Disjoint Strings ($s_1$ and $s_2$ share zero characters)**: E.g., `"abc"` and `"xyz"` $\implies$ result is $0$.
- **Identical Strings ($s_1 == s_2$)**: Entire string is identical $\implies$ result is $N$.
- **One String is a Pure Substring of the Other**: E.g., $s_1 = \text{"code"}$, $s_2 = \text{"leetcode"} \implies$ result is $4$.
- **Multiple Disjoint Common Substrings**: E.g., `"abcde"` and `"abxde"` have two common substrings of length 2 (`"ab"` and `"de"`); algorithm must correctly track the maximum length.
- **Single Character Strings**: Matches yield $1$, mismatches yield $0$.

---

## Follow-up Questions (Round 2)
1. **Can you print/reconstruct the actual longest common substring, not just its length?**
   - *Answer*: Yes. Maintain two variables during iteration: `max_len` and `end_pos` (the index $i$ in $s_1$ where the maximum was encountered). The longest common substring is extracted directly in $\mathcal{O}(L)$ time via `s1.substr(end_pos - max_len, max_len)` without any backtrack traversal.
2. **Can we optimize auxiliary space from $\mathcal{O}(N \times M)$ to $\mathcal{O}(\min(N, M))$?**
   - *Answer*: Yes. Notice $dp[i][j]$ depends strictly on $dp[i-1][j-1]$ (the diagonal neighbor from the previous row). We can compress to a single 1D array of size $M+1$ traversed in **reverse** ($j = M$ down to $1$) to avoid overwriting diagonal values, using $\mathcal{O}(M)$ auxiliary space.
3. **Can we solve this in linear or near-linear time ($\mathcal{O}(N + M)$)?**
   - *Answer*:
     - **Binary Search on Length + Rabin-Karp Rolling Hash**: Since existence of common substrings is monotonic with respect to length, binary search length $K \in [1, \min(N, M)]$ and check rolling hash window matches in $\mathcal{O}((N + M) \log(\min(N, M)))$ time.
     - **Suffix Automaton (SAM) / Generalized Suffix Tree**: Build a Suffix Automaton on $s_1$ in $\mathcal{O}(N)$ time, then feed $s_2$ through it in $\mathcal{O}(M)$ time, achieving an optimal $\mathcal{O}(N + M)$ total time.
4. **What if we have $K > 2$ strings and need the longest common substring among all of them?**
   - *Answer*: Build a Generalized Suffix Tree on the concatenated strings separated by unique terminators, then find the deepest internal node whose subtree contains leaf markers from all $K$ strings in $\mathcal{O}(\sum |s_i|)$ time.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: How does Longest Common Substring differ from Longest Common Subsequence (LCS)?**
  - *A*: Subsequence allows skipping non-matching characters ($dp[i][j] = \max(dp[i-1][j], dp[i][j-1])$ on mismatch), and the answer is always at $dp[N][M]$. Substring requires strict contiguity; a mismatch immediately breaks the chain ($dp[i][j] = 0$). The answer is the global maximum over all cells $\max_{i, j} dp[i][j]$.
- **Q: Why must the 1D rolling array be traversed in reverse ($j = M$ down to $1$)?**
  - *A*: If traversed forward ($j = 1 \dots M$), when computing $dp[j]$, the value at $dp[j-1]$ has already been updated for the *current* row $i$ rather than holding the diagonal value from row $i-1$. Traversing in reverse ensures $dp[j-1]$ still holds the state from the previous row.
- **Q: Why allocate $(N+1) \times (M+1)$ instead of $N \times M$?**
  - *A*: Sizing with $+1$ allows row 0 and column 0 to act as clean sentinels representing empty strings (initialized to 0). This completely eliminates edge-boundary `if (i == 0 || j == 0)` checks inside the inner loop, boosting CPU cache and branch-prediction performance.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D Dynamic Programming ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space - Standard Interview Solution)
```cpp
int longestCommonSubstring2D(string& s1, string& s2) {
    int n = s1.length(), m = s2.length(), res = 0;
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                res = max(res, dp[i][j]);
            }
        }
    }
    return res;
}
```

### Approach 2: 1D Space-Optimized DP ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(M)$ Space - Production Standard)
```cpp
int longestCommonSubstring1D(string& s1, string& s2) {
    int n = s1.length(), m = s2.length(), res = 0;
    vector<int> dp(m + 1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = m; j >= 1; j--) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[j] = 1 + dp[j - 1];
                res = max(res, dp[j]);
            } else {
                dp[j] = 0; // Essential reset on mismatch!
            }
        }
    }
    return res;
}
```

### Approach 3: Binary Search + Rabin-Karp Rolling Hash ($\mathcal{O}((N + M) \log(\min(N, M)))$ Time, $\mathcal{O}(N)$ Space)
```cpp
// 1. Binary search candidate length L in [1, min(N, M)].
// 2. Hash all substrings of length L in s1 with double polynomial rolling hash; store in hash set.
// 3. Slide length-L window across s2; return true if hash exists in set.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Complexity | Optimal For |
|---|---|---|---|---|
| **2D Dynamic Programming** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | Low | **Standard FAANG Coding Interviews** |
| **1D Space-Optimized DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(\min(N, M))$ | Low | **Memory-constrained production systems** |
| **Binary Search + Rolling Hash** | $\mathcal{O}((N + M) \log(\min(N, M)))$ | $\mathcal{O}(N)$ | Medium | Large strings ($N, M \le 10^5$) |
| **Suffix Automaton (SAM)** | $\mathcal{O}(N + M)$ | $\mathcal{O}(N)$ | High | Competitive programming / Massive datasets |

---

## Pitfalls & Code Bugs to Avoid
1. **Returning `dp[N][M]` Instead of `res`**:
   - In Longest Common Subsequence, the answer is $dp[N][M]$. In Longest Common Substring, the longest match can end anywhere; returning $dp[N][M]$ only tests whether the suffix of both strings matches.
2. **Forgetting to Reset `dp[j] = 0` on Mismatch in 1D DP**:
   - In 1D DP, if $s_1[i-1] \ne s_2[j-1]$, you must explicitly assign `dp[j] = 0`. Failing to do so carries over values from row $i-1$.
3. **Off-by-One in String Character Indexing**:
   - $dp[i][j]$ corresponds to characters $s_1[i-1]$ and $s_2[j-1]$. Using $s_1[i]$ or $s_2[j]$ triggers 0-based boundary index errors.
4. **Single-Hash Collisions in Rabin-Karp**:
   - In follow-up binary search solutions, single hashing with modulo $10^9+7$ can yield hash collisions on strings of length $10^5$. Always employ double hashing.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$
  - Suffix combinations are evaluated in nested loops traversing $N \times M$ cells with $\mathcal{O}(1)$ updates.
- **Space Complexity**: $\mathcal{O}(N \times M)$ Auxiliary Space
  - Storing the $(N+1) \times (M+1)$ DP table (compressible to $\mathcal{O}(\min(N, M))$ using a 1D reverse-traversal rolling array).
