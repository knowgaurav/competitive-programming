# Interleaved Strings

## Problem Summary & Core Pattern
- **Problem**: Given three strings $X$, $Y$, and $Z$, determine whether $Z$ is formed by an interleaving of $X$ and $Y$. An interleaving means $Z$ can be obtained by weaving characters of $X$ and $Y$ together such that the relative original order of characters from both strings is strictly maintained, and $|Z| = |X| + |Y|$.
- **Core Pattern**: **2D Dynamic Programming / Grid Reachability / 1D Space-Optimized DP**.
  - **State Definition**: Let $dp[i][j]$ be `true` if prefix $X[0 \dots i-1]$ and prefix $Y[0 \dots j-1]$ can interleave to form prefix $Z[0 \dots i+j-1]$.
  - **Base Case**: $dp[0][0] = \text{true}$ (empty prefixes match empty prefix of $Z$).
  - **State Transitions**:
    $$dp[i][j] = (dp[i-1][j] \land X[i-1] == Z[i+j-1]) \lor (dp[i][j-1] \land Y[j-1] == Z[i+j-1])$$
  - **Space Optimization**: Since $dp[i][j]$ depends only on the current row and previous row, space can be reduced from $\mathcal{O}(N \times M)$ to $\mathcal{O}(\min(N, M))$ using a 1D vector.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Concurrent In-Vehicle & App Telemetry Stream Merging)**: "Uber's trip pipeline receives two parallel event logs from a driver's mobile app ($X$) and an in-vehicle IoT telematics sensor ($Y$) during a ride. Given a centralized backend ingested log stream $Z$, verify whether $Z$ is a valid timestamp-preserving interleaving of both sources without out-of-order event drops."
- 🏢 **Meta (Unified Feed & Direct Notification Push Tray)**: "Meta's notification infrastructure merges social feed activity notifications ($X$) and direct messenger alerts ($Y$) into a single user notification tray ($Z$). Determine if a displayed tray respects the causal dispatch order of both independent channels."
- 🔍 **Google (Distributed Commit Log Execution Audit)**: "Google Cloud Spanner executes parallel transaction sub-threads producing mutation streams $X$ and $Y$. Given an audit log $Z$ recorded by a replica database, verify whether $Z$ could have resulted from a valid concurrent thread execution under sequential consistency."
- 📦 **Amazon (Dual Conveyor Chute Merge Verification)**: "Amazon Fulfillment feeds packages from two separate feeder conveyor belts ($X$ and $Y$) into a single sorting chute ($Z$). Given scanned barcode sequences, confirm whether the output chute sequence is a valid collision-free merge of both feeder lines."

---

## Key Edge Cases to Speak Out Loud
- **Length Mismatch ($|X| + |Y| \neq |Z|$)**: If $|Z| \neq |X| + |Y|$, return `false` immediately in $\mathcal{O}(1)$ time.
- **Empty Strings**:
  - Both $X = ""$ and $Y = ""$: If $Z = ""$, return `true`; otherwise `false`.
  - One empty string (e.g., $X = ""$): Interleaving reduces to direct equality check $Y == Z$.
- **Duplicate / Ambiguous Matching Characters**: e.g., $X = \text{"aab"}, Y = \text{"aac"}, Z = \text{"aacaab"}$. At index 0, $Z[0] = \text{'a'}$, which matches both $X[0]$ and $Y[0]$. A greedy approach fails because choosing one arbitrarily may lead to a dead end. Both choices must be explored via DP/backtracking.
- **Single Character Strings**: e.g., $X = \text{"a"}, Y = \text{"b"}, Z = \text{"ab"}$ or $Z = \text{"ba"}$ (both `true`), $Z = \text{"aa"}$ (`false`).
- **All Identical Characters**: e.g., $X = \text{"aaa"}, Y = \text{"aaa"}, Z = \text{"aaaaaa"}$ $\to$ Every path is valid; DP runs in $\mathcal{O}(N \times M)$ without redundant repeated recomputations.

---

## Follow-up Questions (Round 2)
1. **Can you optimize the space complexity to $\mathcal{O}(\min(N, M))$?**
   - *Answer*: Yes. By using a 1D DP vector of size $\min(N, M) + 1$, where `dp[j]` represents reachability for the current row and column $j$. Ensure the smaller string is mapped to columns to minimize space:
     $$dp[j] = (dp[j] \land X[i-1] == Z[i+j-1]) \lor (dp[j-1] \land Y[j-1] == Z[i+j-1])$$
2. **What if we need to interleave $K$ strings ($X_1, X_2, \dots, X_K$) into $Z$?**
   - *Answer*: Generalizes to a $K$-dimensional DP state $dp[i_1, i_2, \dots, i_K]$. Time complexity becomes $\mathcal{O}\left(K \cdot \prod_{r=1}^K |X_r|\right)$ and space $\mathcal{O}\left(\prod_{r=1}^K |X_r|\right)$. When $K$ is arbitrary, this is known as the Multi-String Shuffle problem and is NP-complete.
3. **Can this be modeled as a Graph Shortest Path / BFS problem?**
   - *Answer*: Yes. Treat the $(N+1) \times (M+1)$ coordinate grid as a directed acyclic graph (DAG) where moving right represents consuming from $Y$, and moving down represents consuming from $X$. Run BFS from $(0, 0)$ with a `visited` matrix to find whether $(N, M)$ is reachable.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does a Greedy Two-Pointer algorithm fail?**
  - *A*: When $X[i] == Y[j] == Z[i+j]$, greedy matching cannot know which branch leads to a valid complete interleaving without looking ahead. For example, $X = \text{"aab"}, Y = \text{"aac"}, Z = \text{"aacaab"}$. Consuming $X$ first fails, but consuming $Y$ first succeeds. DP or backtracking with memoization is required.
- **Q: How does the 1D DP array maintain correct dependency order during in-place updates?**
  - *A*: When computing the cell at column $j$ for row $i$: the existing `dp[j]` holds the value from the previous row $i-1$ (top neighbor $dp[i-1][j]$), while `dp[j-1]` has already been updated for current row $i$ (left neighbor $dp[i][j-1]$). Hence, updating $j$ from $0$ to $M$ correctly uses both required states.
- **Q: Is there any stack overflow danger with Top-Down Recursion?**
  - *A*: The recursion depth is bounded by $|X| + |Y| \le 2000$. Standard call stacks accommodate up to $\sim 10^5$ frames, so stack overflow will not occur. However, iterative 1D DP is preferred in production for better cache locality and predictable memory footprints.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 1D DP Space-Optimized ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(\min(N, M))$ Space - Optimal)
```cpp
bool isInterleave1D(string X, string Y, string Z) {
    int n = X.size(), m = Y.size();
    if (n + m != (int)Z.size()) return false;
    if (n < m) { swap(X, Y); swap(n, m); } // ensure m is the smaller dimension

    vector<bool> dp(m + 1, false);
    dp[0] = true;

    // Base case: prefix of Y matching prefix of Z
    for (int j = 1; j <= m; j++) {
        dp[j] = dp[j - 1] && (Y[j - 1] == Z[j - 1]);
    }

    for (int i = 1; i <= n; i++) {
        dp[0] = dp[0] && (X[i - 1] == Z[i - 1]);
        for (int j = 1; j <= m; j++) {
            dp[j] = (dp[j] && X[i - 1] == Z[i + j - 1]) ||
                    (dp[j - 1] && Y[j - 1] == Z[i + j - 1]);
        }
    }
    return dp[m];
}
```

### Approach 2: Top-Down Recursion with Memoization ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space)
```cpp
int memo[1005][1005];

bool check(const string& X, const string& Y, const string& Z, int i, int j) {
    if (i == (int)X.size() && j == (int)Y.size()) return true;
    if (memo[i][j] != -1) return memo[i][j];

    bool res = false;
    if (i < (int)X.size() && X[i] == Z[i + j]) {
        res |= check(X, Y, Z, i + 1, j);
    }
    if (!res && j < (int)Y.size() && Y[j] == Z[i + j]) {
        res |= check(X, Y, Z, i, j + 1);
    }
    return memo[i][j] = res;
}
```

### Approach 3: BFS Grid Traversal ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space)
```cpp
bool isInterleaveBFS(string X, string Y, string Z) {
    int n = X.size(), m = Y.size();
    if (n + m != (int)Z.size()) return false;

    queue<pair<int, int>> q;
    vector<vector<bool>> visited(n + 1, vector<bool>(m + 1, false));
    q.push({0, 0});
    visited[0][0] = true;

    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();

        if (i == n && j == m) return true;

        if (i < n && X[i] == Z[i + j] && !visited[i + 1][j]) {
            visited[i + 1][j] = true;
            q.push({i + 1, j});
        }
        if (j < m && Y[j] == Z[i + j] && !visited[i][j + 1]) {
            visited[i][j + 1] = true;
            q.push({i, j + 1});
        }
    }
    return false;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Key Advantage | Best Use Case |
|---|---|---|---|---|
| **1D Space-Optimized DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(\min(N, M))$ | Minimum memory footprint, optimal cache performance | **FAANG Standard**: Production & interviews |
| **Top-Down Memoization** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | Evaluates only reachable states (prunes early) | Natural recursive thinking, quick coding |
| **BFS Grid Traversal** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | Easy to adapt for shortest path / edit reconstruction | Visualizing grid navigation |
| **Greedy Two Pointers** | $\mathcal{O}(N + M)$ | $\mathcal{O}(1)$ | Fails correctness on branching | **Invalid approach** (fails edge cases) |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Global Length Check**: Forgetting `if (|X| + |Y| != |Z|) return false;` results in false positives when $Z$ is a partial prefix or causes out-of-bound string indexing.
2. **Off-by-One in $Z$ Indexing**: In 1-indexed DP matrices, the corresponding character in $Z$ is $Z[i + j - 1]$, NOT $Z[i + j]$.
3. **Dirty DP Memoization Across Test Cases**: Using a global memo table without `memset` reset between test cases propagates stale states.
4. **Greedy Traps**: Attempting to solve without branching when $X[i] == Y[j] == Z[i+j]$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$ where $N = |X|$ and $M = |Y|$ — Every cell $(i, j)$ is visited at most once, and each transition takes $\mathcal{O}(1)$ time.
- **Space Complexity**: $\mathcal{O}(\min(N, M))$ Auxiliary Space with 1D DP optimization ($\mathcal{O}(N \times M)$ with 2D DP table or recursion stack).
