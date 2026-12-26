# Proxy Investigation (Is Subsequence)

## Problem Summary & Core Pattern
- **Problem**: Given an entry log array $A$ of length $N$ and an attendance token sequence $B$ of length $M$, determine if $B$ can be formed by deleting zero or more elements from $A$ without changing the relative order (i.e., whether $B$ is a valid subsequence of $A$).
- **Core Pattern**: **Two Pointers (Greedy Matching)**.
  - Maintain pointer `i` on sequence $A$ and pointer `j` on sequence $B$.
  - **Greedy Invariant**: Matching the earliest occurrence of `B[j]` in $A$ leaves the largest remaining suffix of $A$ to match the rest of $B$ (`B[j+1 ... M-1]`).
  - At each step:
    - If `A[i] == B[j]`, advance both `i++` and `j++`.
    - Else, advance `i++`.
  - Termination: If `j == M`, return `YES`; otherwise if `i` reaches $N$ before `j` reaches $M$, return `NO`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Route Checkpoint / Toll Waypoint Audit)**: "Uber GPS telemetry logs vehicle waypoint coordinates into sequence $A$. An automated toll plaza system generates a required compliance route checkpoint sequence $B$. Verify whether the vehicle followed the mandated waypoint order by checking if checkpoint sequence $B$ is an in-order subsequence of raw GPS logs $A$."
- 🏢 **Meta (User Funnel Conversion Path Validation)**: "Meta Analytics logs user UI events (clicks, scrolls, views) into an event stream $A$. Product managers define an intended checkout conversion funnel sequence $B$ (View Item $\to$ Add to Cart $\to$ Initiate Checkout $\to$ Purchase). Check whether the user successfully completed the entire conversion funnel in order."
- 🔍 **Google (Search Query Fuzzy Match / Auto-complete Stream)**: "Google Search Suggest determines whether a user's abbreviation keystrokes $B$ (e.g., `gml`) match a full candidate query $A$ (e.g., `gmail`) by verifying that keystroke sequence $B$ appears as an ordered subsequence within $A$."
- 📦 **Amazon (Supply Chain Barcode Sequence Verification)**: "Amazon Fulfillment conveyor sensors record item scans $A$ along a fulfillment transport network. Customs compliance mandates that high-priority shipments traverse designated inspection hubs $B$ in order. Verify shipment sequence compliance."

---

## Key Edge Cases to Speak Out Loud
- **$M > N$**: Sequence $B$ is longer than sequence $A$; $B$ can never be a subsequence of $A$, return `NO` immediately.
- **$M = 0$ (Empty Target Sequence)**: An empty sequence is trivially a subsequence of any array $A$; return `YES`.
- **$N = 0, M > 0$**: Non-empty $B$ cannot be formed from an empty array $A$; return `NO`.
- **$B$ Identical to $A$**: $M = N$ with matching values; $j$ reaches $M$ at the final index, return `YES`.
- **No Common Elements**: $j$ remains $0$; when `i` reaches $N$, return `NO`.
- **Loop Termination Guard (`j < M`)**: Ensure the loop condition checks `i < N && j < M`. Omitting `j < M` leads to out-of-bounds reads on `B[j]` once $j = M$.

---

## Follow-up Questions (Round 2)
1. **What if there are $Q = 10^5$ query sequences $B_k$ against one large static array $A$ ($N = 10^5, M_k \le 100$) (LeetCode 792: Matching Subsequences)?**
   - *Answer*: Running Two Pointers for each query is $\mathcal{O}(Q \cdot N)$, which will TLE. Instead, precompute an inverted index / position hash map for $A$: `unordered_map<int, vector<int>> pos`. For each element in $B_k$, use `upper_bound` binary search to find the next available index in $A$ strictly greater than the previous matched index. Query time drops from $\mathcal{O}(N)$ to $\mathcal{O}(M_k \log N)$.
2. **Can we achieve $\mathcal{O}(M)$ strictly linear query time without binary search for repeated queries?**
   - *Answer*: Precompute a **Next-Occurrence Table / DP Automaton** `next_pos[i][val]`: storing the first index $\ge i$ where `val` appears in $A$. Query time becomes strictly $\mathcal{O}(M)$ array lookups with $\mathcal{O}(N \cdot |\Sigma|)$ precomputed memory.
3. **What if elements in $A$ are streamed in real time without being stored in memory?**
   - *Answer*: Two pointers is naturally an online streaming algorithm. Maintain pointer `j` in memory; as each element of $A$ arrives, check `if (incoming == B[j]) j++`. Stop and report success the moment $j == M$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does the Greedy strategy (matching the first occurrence) guarantee global optimality?**
  - *A*: **Greedy-Choice Property**. Suppose `B[j]` appears at indices $i_1$ and $i_2$ in $A$ with $i_1 < i_2$. Any subsequence of $B[j+1 \dots M-1]$ that can be matched in the suffix $A[i_2 + 1 \dots N-1]$ can also be matched in the strictly larger suffix $A[i_1 + 1 \dots N-1]$. Choosing the earliest match $i_1$ maximizes remaining matching opportunities and can never eliminate a valid match.
- **Q: What is the difference between Subarray, Subsequence, and Subset?**
  - *A*:
    - **Subarray**: Contiguous block of elements maintaining original order ($\mathcal{O}(N^2)$ total).
    - **Subsequence**: Non-contiguous elements maintaining original relative order ($\mathcal{O}(2^N)$ total).
    - **Subset**: Any selection of elements; relative order does not matter ($\mathcal{O}(2^N)$ total).
- **Q: Why is Dynamic Programming (e.g. Longest Common Subsequence) sub-optimal for this problem?**
  - *A*: While LCS DP can verify whether $\text{LCS}(A, B) == M$, DP takes $\mathcal{O}(N \cdot M)$ time and $\mathcal{O}(N \cdot M)$ space. Because subsequence matching has the greedy-choice property without overlapping branch choices, Two Pointers solves it in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Two Pointers Greedy ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Single Query Optimal)
```cpp
bool isSubsequenceTwoPointers(const vector<int>& A, const vector<int>& B) {
    int n = A.size(), m = B.size();
    if (m > n) return false;
    int i = 0, j = 0;

    while (i < n && j < m) {
        if (A[i] == B[j]) {
            j++;
        }
        i++;
    }
    return j == m;
}
```

### Approach 2: Inverted Index + Binary Search ($\mathcal{O}(N + Q \cdot M \log N)$ Time, $\mathcal{O}(N)$ Space - Multi-Query Optimal)
```cpp
// Best when checking Q queries of B against static sequence A
struct SubsequenceQueryEngine {
    unordered_map<int, vector<int>> pos;

    SubsequenceQueryEngine(const vector<int>& A) {
        for (int i = 0; i < (int)A.size(); i++) {
            pos[A[i]].push_back(i);
        }
    }

    bool query(const vector<int>& B) {
        int prev_idx = -1;
        for (int val : B) {
            if (!pos.count(val)) return false;
            const auto& indices = pos[val];
            auto it = upper_bound(indices.begin(), indices.end(), prev_idx);
            if (it == indices.end()) return false;
            prev_idx = *it;
        }
        return true;
    }
};
```

### Approach 3: Next-Occurrence State Table ($\mathcal{O}(N \cdot |\Sigma| + Q \cdot M)$ Time, $\mathcal{O}(N \cdot |\Sigma|)$ Space)
```cpp
// Best for massive queries when alphabet size |Sigma| is small (e.g., 26 lowercase letters)
vector<vector<int>> buildNextTable(const string& s) {
    int n = s.size();
    vector<vector<int>> nxt(n + 1, vector<int>(26, -1));
    for (int i = n - 1; i >= 0; i--) {
        for (int c = 0; c < 26; c++) nxt[i][c] = nxt[i + 1][c];
        nxt[i][s[i] - 'a'] = i;
    }
    return nxt;
}
```

### Trade-off Comparison Matrix
| Approach | Preprocessing Time | Query Time | Auxiliary Space | Best Use Case |
|---|---|---|---|---|
| **Two Pointers Greedy** | None ($\mathcal{O}(1)$) | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | **FAANG Standard**: Single query verification |
| **Inverted Index + Binary Search** | $\mathcal{O}(N)$ | $\mathcal{O}(M \log N)$ | $\mathcal{O}(N)$ | Multiple queries ($Q \ge 10^3$) with large/sparse values |
| **Next-Occurrence Table** | $\mathcal{O}(N \cdot \|\Sigma\|)$ | $\mathcal{O}(M)$ | $\mathcal{O}(N \cdot \|\Sigma\|)$ | High-throughput query streams ($Q \ge 10^5$) with small alphabet |
| **LCS Dynamic Programming** | None | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N \cdot M)$ | When minimum edit distance or longest partial match is required |

---

## Pitfalls & Code Bugs to Avoid
1. **Out-of-Bounds Indexing on `B[j]`**:
   - Using `while(i < N)` without checking `j < M` causes `nums_b[j]` to read out of bounds when `j == M`. Always guard with `while (i < N && j < M)`.
2. **Missing $M > N$ Guard**:
   - If $M > N$, $B$ cannot possibly be a subsequence of $A$. Early exit saves unnecessary iterations.
3. **Overcomplicating with DP**:
   - Writing an $\mathcal{O}(N \cdot M)$ DP table in an interview demonstrates a failure to recognize the greedy-choice property.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single linear pass. The pointer `i` scans through $A$ at most once, and `j` scans through $B$ at most once. Early terminates if $j = M$.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space. Requires only two scalar pointer variables (`i` and `j`).
