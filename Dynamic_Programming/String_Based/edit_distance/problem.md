# Edit Distance (Levenshtein Distance)

## Problem Summary & Core Pattern
- **Problem**: Given two strings $s_1$ and $s_2$ of lengths $N$ and $M$, find the minimum number of single-character operations (**Insert**, **Delete**, or **Replace**) required to convert $s_1$ into $s_2$.
- **Core Pattern**: **2D Grid Dynamic Programming (Prefix Alignment / 3-Branch Decision Tree)**.
  - State: Let $dp[i][j]$ represent the minimum edit distance between prefix $s_1[0 \dots i-1]$ and prefix $s_2[0 \dots j-1]$.
  - **Recurrence**:
    $$dp[i][j] = \begin{cases} dp[i-1][j-1], & \text{if } s_1[i-1] == s_2[j-1] \\ 1 + \min\begin{cases} dp[i-1][j-1] & \text{(Replace } s_1[i-1] \to s_2[j-1]\text{)} \\ dp[i-1][j] & \text{(Delete } s_1[i-1]\text{)} \\ dp[i][j-1] & \text{(Insert } s_2[j-1]\text{)} \end{cases}, & \text{if } s_1[i-1] \ne s_2[j-1] \end{cases}$$
  - **Base Cases**: $dp[i][0] = i$ (deleting all $i$ characters) and $dp[0][j] = j$ (inserting all $j$ characters).
  - **Result**: $dp[N][M]$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Fuzzy Destination Geocoding & Typo-Tolerant Search)**: "When a passenger inputs 'Times Sqware' into the Uber app search bar, the geocoding service must match the input against known point-of-interest tokens ('Times Square'). To rank search suggestions within sub-millisecond latencies and autocorrect keyboard slip-ups, compute the minimum edit distance between the rider query and landmark catalog titles."
- 🏢 **Meta (User Handle Mentions & Did-You-Mean Autocomplete)**: "In Instagram comments and WhatsApp messages, users frequently mistype friend handles (e.g., `@john_doe` vs `@jhon_doe`). Meta's autocomplete engine evaluates the Levenshtein distance between typed keystrokes and mutual connections from the user's social graph to suggest intended profiles within a threshold of $K \le 2$ edits."
- 🔍 **Google (Search Query Spell Correction / 'Did You Mean?')**: "Google Web Search processes billions of queries containing typographical errors. The spell correction engine identifies candidate vocabulary words within minimum edit distance of the query, scoring candidates against language model unigram/bigram frequencies."
- 📦 **Amazon (Warehouse OCR Package Tracking & Damaged SKU Resolution)**: "Amazon fulfillment centers use optical character recognition (OCR) cameras on conveyor belts to read shipping labels. Label smudging frequently drops characters or confuses letters (e.g., '8' read as 'B'). The ingestion service maps corrupted OCR strings to valid catalog SKUs using minimum edit distance."

---

## Key Edge Cases to Speak Out Loud
- **One or Both Strings Empty**: If $s_1 = \text{""}$, cost is $M$ (insertions). If $s_2 = \text{""}$, cost is $N$ (deletions). If both are empty, cost is $0$.
- **Identical Strings ($s_1 == s_2$)**: Zero edits required ($dp[N][M] = 0$).
- **Completely Disjoint Strings of Same Length**: E.g., `"abc"` to `"xyz"` $\implies$ exactly $3$ replacements (cheaper than 3 deletes + 3 inserts).
- **One String is Subsequence of the Other**: E.g., `"cat"` to `"scatter"` requires exactly $4$ insertions ($7 - 3 = 4$).
- **Permutations / Adjacent Swaps**: `"ab"` to `"ba"` requires $2$ edits (replace + replace, or delete + insert) under standard Levenshtein distance (contrast with Damerau-Levenshtein which counts transposition as 1 edit).

---

## Follow-up Questions (Round 2)
1. **Can we optimize auxiliary space from $\mathcal{O}(N \times M)$ to $\mathcal{O}(\min(N, M))$?**
   - *Answer*: Yes. Computing row $i$ requires only the previous row $i-1$ (top and top-left diagonal) and the current row $i$ (left). We can maintain two 1D rows (`prev` and `curr`), or a single 1D array of size $M+1$ using a temporary scalar `prev` to cache $dp[i-1][j-1]$, lowering auxiliary space to $\mathcal{O}(\min(N, M))$.
2. **Can you print the exact sequence of edit operations (Diff / Alignment Traceback)?**
   - *Answer*: Trace back from $(N, M)$ to $(0, 0)$:
     - If $s_1[i-1] == s_2[j-1]$: no-op, move to $(i-1, j-1)$.
     - Else if $dp[i][j] == dp[i-1][j-1] + 1$: record `REPLACE(s1[i-1] -> s2[j-1])`, move to $(i-1, j-1)$.
     - Else if $dp[i][j] == dp[i-1][j] + 1$: record `DELETE(s1[i-1])`, move to $(i-1, j)$.
     - Else: record `INSERT(s2[j-1])`, move to $(i, j-1)$.
3. **What if operations have non-uniform weights ($Cost_{ins}, Cost_{del}, Cost_{rep}$)?**
   - *Answer*: The formula adapts directly to $\min(dp[i-1][j-1] + Cost_{rep}, dp[i-1][j] + Cost_{del}, dp[i][j-1] + Cost_{ins})$. Note that if $Cost_{rep} > Cost_{del} + Cost_{ins}$, replacement is dominated and never used.
4. **What if we only care if distance is $\le K$ (e.g., $K \le 2$ for typo search)?**
   - *Answer*: **Ukkonen's Banded Algorithm**: compute only cells within a diagonal band $|i - j| \le K$. Cells outside the band exceed distance $K$. This reduces time complexity from $\mathcal{O}(N \times M)$ to $\mathcal{O}(K \cdot \min(N, M))$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does $dp[i-1][j]$ correspond to a DELETION from $s_1$?**
  - *A*: $dp[i-1][j]$ represents the cost to convert $s_1[0 \dots i-2]$ into $s_2[0 \dots j-1]$. If we delete character $s_1[i-1]$, we reduce the problem to transforming $s_1[0 \dots i-2]$ to $s_2[0 \dots j-1]$ at an additional cost of 1 deletion.
- **Q: Why does $dp[i][j-1]$ correspond to an INSERTION into $s_1$?**
  - *A*: We assume we have already transformed $s_1[0 \dots i-1]$ into $s_2[0 \dots j-2]$ in $dp[i][j-1]$ steps. To produce $s_2[0 \dots j-1]$, we insert character $s_2[j-1]$ into $s_1$ at an additional cost of 1 insertion.
- **Q: Why can't we solve Edit Distance with a greedy algorithm?**
  - *A*: A local character match early on might force expensive deletions or insertions downstream. The decisions to delete, insert, or replace have global ripple effects across all subsequent alignment choices, breaking the greedy choice property.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D Dynamic Programming ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space - Canonical Standard)
```cpp
int minDistance2D(string s1, string s2) {
    int n = s1.length(), m = s2.length();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else dp[i][j] = 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
        }
    }
    return dp[n][m];
}
```

### Approach 2: 1D Space-Optimized DP ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(\min(N, M))$ Space - Production Standard)
```cpp
int minDistance1D(string s1, string s2) {
    int n = s1.length(), m = s2.length();
    if (n < m) { swap(s1, s2); swap(n, m); }
    vector<int> dp(m + 1);
    for (int j = 0; j <= m; j++) dp[j] = j;

    for (int i = 1; i <= n; i++) {
        int prev = dp[0]; // holds dp[i-1][j-1]
        dp[0] = i;
        for (int j = 1; j <= m; j++) {
            int temp = dp[j];
            if (s1[i - 1] == s2[j - 1]) dp[j] = prev;
            else dp[j] = 1 + min({prev, dp[j], dp[j - 1]});
            prev = temp;
        }
    }
    return dp[m];
}
```

### Approach 3: Ukkonen's Banded DP ($\mathcal{O}(K \cdot \min(N, M))$ Time, $\mathcal{O}(K)$ Space - Best for Threshold $K \le 3$)
```cpp
// Evaluates only the diagonal strip |i - j| <= K.
// Any path leaving the diagonal band accumulates > K edits and is pruned.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Diff Traceback? | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **2D DP Table** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | ✅ Yes (Full path) | Low | **Standard FAANG Coding Interview** |
| **1D Space-Optimized DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(\min(N, M))$ | ❌ Length only | Medium | **High-throughput microservices** |
| **Ukkonen's Banded DP** | $\mathcal{O}(K \cdot \min(N, M))$ | $\mathcal{O}(K)$ | ✅ Within band | High | Typo checking with small threshold $K$ |
| **Trie + DP Search** | $\mathcal{O}(|\text{Trie}| \times M)$ | $\mathcal{O}(|\text{Trie}|)$ | ✅ Multi-target | High | Dictionary autocomplete & spellcheck |

---

## Pitfalls & Code Bugs to Avoid
1. **0-Based vs 1-Based Offset Off-by-One**:
   - The DP table is $(N+1) \times (M+1)$. When evaluating cell $(i, j)$, the characters compared are $s_1[i-1]$ and $s_2[j-1]$. Using $s_1[i]$ causes out-of-bounds errors or missed characters.
2. **Missing Base Case Initialization**:
   - Initializing $dp[i][0] = 0$ instead of $dp[i][0] = i$. Converting string of length $i$ to empty string requires $i$ deletions.
3. **Overwriting Diagonal State in 1D Space Optimization**:
   - In 1D DP, updating `dp[j]` overwrites the value needed as $dp[i-1][j-1]$ for the next column $j+1$. Always preserve the pre-update value in a `prev` variable.
4. **Adding 1 to Matching Characters**:
   - If $s_1[i-1] == s_2[j-1]$, cost is $0$ ($dp[i][j] = dp[i-1][j-1]$). Never add $+1$ on character equality.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$
  - Suffix combinations are evaluated in nested loops traversing $N \times M$ cells with $\mathcal{O}(1)$ transitions.
- **Space Complexity**: $\mathcal{O}(N \times M)$ Auxiliary Space
  - Storing the $(N+1) \times (M+1)$ DP table (compressible to $\mathcal{O}(\min(N, M))$ using 1D array).
