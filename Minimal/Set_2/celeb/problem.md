# The Celebrity Problem

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times N$ binary matrix `knows` where `knows[i][j] = 1` indicates person $i$ knows person $j$, identify the celebrity at the party. A celebrity is defined as a person who is known by all $N-1$ other people ($\text{in-degree} = N-1$) and knows nobody ($\text{out-degree} = 0$). Return 1-based index of the celebrity, or `-1` if no celebrity exists.
- **Core Pattern**: **Two-Pointer / Stack Elimination ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)**.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Central Master Dispatch Node)**: "In an Uber microservices network of $N$ nodes, a master dispatch node receives health check heartbeats from all $N-1$ peer nodes ($\text{in-degree} = N-1$) but sends zero outgoing health checks ($\text{out-degree} = 0$). Identify the master dispatch node using at most $3N$ connectivity checks."
- 🏢 **Meta (Influencer Graph / Pure Sink Account)**: "On a social network sub-graph of $N$ users, a 'Pure Celebrity' account is followed by every single user in the community but follows zero accounts back. Identify the celebrity account efficiently using minimal follow-status queries."
- 🔍 **Google (Distributed Sink / Universal Data Consumer)**: "In a distributed streaming DAG cluster, find the universal sink process that receives streams from all other nodes while producing zero egress calls to any peer node in $\mathcal{O}(N)$ queries."
- 📦 **Amazon (Central Fulfillment Distribution Hub)**: "In Amazon's fulfillment network, the central distribution hub receives inventory shipments from every regional warehouse but exports zero shipments back to regional nodes. Find the central hub index."

---

## Key Edge Cases to Speak Out Loud
- **No Celebrity Exists**: Everyone knows at least one person ($\text{out-degree} > 0$) or the candidate is not known by everyone ($\text{in-degree} < N-1$). Return `-1`.
- **At Most One Celebrity Proved**: If two celebrities $A$ and $B$ existed, $A$ must know $B$ (celebrity is known by all), contradicting that $A$ knows nobody. Thus, at most 1 celebrity can exist.
- **Self-Loops (`knows[i][i]`)**: Ignore diagonal entries $i = j$. A person knowing themselves does not count toward external out-degree.
- **Single Person (`N = 1`)**: Single person knows 0 other people and is known by 0 other people $\implies$ vacuously a celebrity.
- **All 0s or All 1s Matrix**:
  - All 0s (nobody knows anyone) $\implies$ $\text{in-degree} = 0$, no celebrity.
  - All 1s (everyone knows everyone) $\implies$ $\text{out-degree} = N-1$, no celebrity.

---

## Follow-up Questions (Round 2)
1. **Minimize Query Calls**: "What if calling `knows(A, B)` involves expensive RPC calls and we want to strictly minimize query count?"
   - *Answer*: Two-pointer elimination uses exactly $N-1$ queries in Phase 1 to find the candidate and at most $2N-2$ queries in Phase 2 for verification $\implies$ at most $3N - 3$ queries total.
2. **Divide and Conquer**: "Can this be solved using Divide and Conquer?"
   - *Answer*: Yes. Divide $N$ people into 2 halves of size $N/2$. Find potential candidates $C_1$ and $C_2$ from each half recursively. Compare $C_1$ and $C_2$ using `knows(C_1, C_2)` to eliminate one in $\mathcal{O}(1)$, yielding an $\mathcal{O}(N)$ recurrence $T(N) = 2T(N/2) + \mathcal{O}(1)$.
3. **Noisy / Probabilistic Queries**: "What if `knows(A, B)` returns a noisy probability instead of deterministic 0/1?"
   - *Answer*: Formulate as a directed graph PageRank or maximum in-degree selection with a confidence threshold verification pass.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why can there be at most ONE celebrity in a party of $N$ people?**
  - *A*: Proof by contradiction: Suppose there are two distinct celebrities $A$ and $B$. Celebrity $A$ must be known by everyone, so $B$ must know $A$. But celebrity $B$ knows nobody! Contradiction.
- **Q: How does the two-pointer elimination logic guarantee we don't discard the true celebrity?**
  - *A*: If `knows(A, B) == 1`, $A$ knows $B$, so $A$ cannot be a celebrity ($\text{out-degree} > 0$). $A$ is safely eliminated. If `knows(A, B) == 0`, $A$ does not know $B$, so $B$ cannot be a celebrity (a celebrity must be known by everyone). $B$ is safely eliminated. Exactly 1 non-celebrity is eliminated per comparison step.
- **Q: Why is Phase 2 verification mandatory?**
  - *A*: Phase 1 only guarantees that *if* a celebrity exists, it must be the remaining candidate `C`. If no celebrity exists in the input matrix (e.g. all zeros or disjoint graph), Phase 1 still returns a candidate, so Phase 2 is required to confirm `C` actually satisfies $\text{in-degree} = N-1$ and $\text{out-degree} = 0$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Two-Pointer Elimination ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal)
```cpp
int findCelebrityOptimal(vector<vector<int>>& a) {
    int n = a.size();
    int l = 0, r = n - 1;
    while (l < r) {
        if (a[l][r] == 1) l++;
        else r--;
    }
    int cand = l;
    for (int i = 0; i < n; i++) {
        if (i != cand && (a[cand][i] == 1 || a[i][cand] == 0)) return -1;
    }
    return cand + 1;
}
```

### Approach 2: Stack Elimination ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
int findCelebrityStack(vector<vector<int>>& a) {
    int n = a.size();
    stack<int> st;
    for (int i = 0; i < n; i++) st.push(i);
    while (st.size() > 1) {
        int A = st.top(); st.pop();
        int B = st.top(); st.pop();
        if (a[A][B] == 1) st.push(B);
        else st.push(A);
    }
    int cand = st.top();
    for (int i = 0; i < n; i++) {
        if (i != cand && (a[cand][i] == 1 || a[i][cand] == 0)) return -1;
    }
    return cand + 1;
}
```

### Approach 3: Matrix Scanning (In-Degree & Out-Degree Arrays)
```cpp
int findCelebrityMatrix(vector<vector<int>>& a) {
    int n = a.size();
    vector<int> inDegree(n, 0), outDegree(n, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && a[i][j]) {
                inDegree[j]++;
                outDegree[i]++;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == n - 1 && outDegree[i] == 0) return i + 1;
    }
    return -1;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Query Count | Best Use Case |
|---|---|---|---|---|
| **Two-Pointer Elimination** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\le 3N - 3$ | Optimal FAANG solution |
| **Stack Elimination** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | $\le 3N - 3$ | Intuitive stack demonstration |
| **Matrix Scanning** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N)$ | $N^2$ | Small inputs / pre-computed matrices |

---

## Pitfalls & Code Bugs to Avoid
1. **Skipping Verification Phase**: Assuming the candidate remaining after Phase 1 is automatically a celebrity without checking `in-degree` and `out-degree`.
2. **Including Self-Loops (`i == j`)**: Incrementing out-degree or in-degree for self-comparisons `a[i][i]`.
3. **Index Off-by-One**: Returning 0-based vs 1-based indexing as required by problem specifications.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ using Two-Pointer Elimination ($N-1$ comparisons to eliminate $+ 2N-2$ comparisons to verify).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
