# Student Happiness (Bitmask DP / Maximum Weight Matching)

## Problem Summary & Core Pattern
- **Problem**: There are $M$ students and $N$ awards/ranks ($N \le 10$). A 2D grid `happy[M][N]` specifies the happiness value `happy[i][j]` student $i$ receives if assigned rank $j$. Each student can receive at most one rank (or none), and each rank can be assigned to at most one student. Find the maximum possible total happiness achievable across all students.
- **Core Pattern**: **Bitmask Dynamic Programming (State Compression Assignment DP)**.
  - **State Representation**: Because $N \le 10$, the set of already assigned ranks fits into a 10-bit integer mask `status` ($0 \le \text{status} < 2^{10} = 1024$).
  - **DP State**: `dp(st, status)` = Maximum happiness obtainable considering students from index `st` to $M-1$, given that the ranks set in bitmask `status` have already been awarded.
  - **State Transitions**:
    1. **Skip Student**: Assign no rank to student `st` $\to \text{helper}(st + 1, status)$.
    2. **Assign Rank $i$**: For each $0 \le i < N$, if the $i$-th rank is free (`!(status & (1 << i))`), assign it to student `st` $\to \text{happy}[st][i] + \text{helper}(st + 1, status \mid (1 \ll i))$.
  - **Base Case**: When all students are processed ($st \ge M$), return $0$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Incentive Tier Allocation)**: "Uber dispatch has $M$ active fleet drivers during peak hours and $N$ exclusive regional priority incentive tiers ($N \le 10$, e.g., Airport Express, Downtown VIP, Stadium Surge). Driver $i$ generates platform utility $\text{happy}[i][j]$ when granted tier $j$. Each tier can be held by at most one driver, and a driver can claim at most one tier. Maximize total platform incentive utility."
- 🏢 **Meta (High-Priority Content Policy Specialist Assignment)**: "Meta's Trust & Safety division manages $M$ integrity reviewers and $N$ critical policy focus roles ($N \le 10$, e.g., election integrity, CSAM triage, real-time threat response). Specialist $i$'s performance rating in role $j$ is $\text{score}[i][j]$. Determine the optimal one-to-one assignment maximizing collective moderation accuracy."
- 🔍 **Google (Borg Cluster Accelerator Slot Scheduling)**: "Google Borg scheduler manages $M$ incoming batch workloads and $N$ specialized hardware coprocessor slots ($N \le 10$, e.g., TPUv5 pods, H100 partitions). Workload $i$ scheduled on accelerator $j$ yields throughput $\text{gain}[i][j]$. Each slot can host at most one workload, and workloads can run unaccelerated (0 gain). Maximize total cluster compute throughput."
- 📦 **Amazon (Automated Fulfillment Center Robotic Station Matching)**: "An Amazon sortation hub assigns $M$ cross-dock associates to $N$ specialized robotic sorting lanes ($N \le 10$). Associate $i$ operating lane $j$ delivers throughput $\text{rate}[i][j]$. Each lane requires at most one associate, and associates cannot work multiple lanes. Compute the maximum package throughput."

---

## Key Edge Cases to Speak Out Loud
- **More Students than Ranks ($M > N$)**: At most $N$ students can receive a rank; $M - N$ students must receive nothing. The skip option ($\text{helper}(st + 1, status)$) handles this seamlessly.
- **More Ranks than Students ($M < N$)**: At most $M$ ranks can be assigned. Recursion terminates at $st == M$ before all bits in the mask are filled.
- **Negative or Zero Happiness Values**: If happiness entries can be negative, assigning a rank might decrease total score. The option to skip student $st$ guarantees we never assign an award that yields negative net utility.
- **$N = 0$ or $M = 0$**: No students or no ranks available $\to$ total happiness is `0`.
- **Full Mask Early Exit (`status == (1 << N) - 1`)**: Once all $N$ ranks are assigned, remaining students can only get 0 additional happiness. We can prune the search immediately.

---

## Follow-up Questions (Round 2)
1. **What if both $M$ and $N$ are large (e.g., $N, M \le 500$)?**
   - *Answer*: Bitmask DP is exponential in $N$ ($\mathcal{O}(M \cdot 2^N)$) and will TLE. Because this is the Maximum Weight Bipartite Matching problem, we reframe it as **Min-Cost Max-Flow (MCMF)** with negative weights inverted or use the **Hungarian Algorithm (Kuhn-Munkres)** to solve it in $\mathcal{O}(M^2 N)$ polynomial time.
2. **Can we optimize space from $\mathcal{O}(M \cdot 2^N)$ down to $\mathcal{O}(2^N)$?**
   - *Answer*: Yes. Using bottom-up DP, the state at student `st` only depends on the results from student `st + 1`. We can maintain a 1D DP table of size $2^N$, updating states iteratively from $st = M-1$ down to $0$. Space becomes $\mathcal{O}(2^N)$.
3. **What if each rank can be assigned to up to $K$ distinct students?**
   - *Answer*: We can expand the bitmask to a base-$(K+1)$ ternary/radix representation (or duplicate each rank $K$ times into virtual single-capacity ranks if $N \cdot K \le 12$). For larger $K$, we transition directly to Min-Cost Max-Flow where rank nodes have supply capacity $K$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why place the bitmask on ranks ($N$) instead of students ($M$)?**
  - *A*: $N$ is small ($N \le 10$, so $2^N \le 1024$), while $M$ can be up to $10^4$. A bitmask on $M$ would require $2^M$ states, causing immediate Memory Limit Exceeded (MLE) and Time Limit Exceeded (TLE). Masking the smaller set keeps the state space compact.
- **Q: Why can't we solve this greedily by picking the highest happiness values first?**
  - *A*: Greedy fails due to conflicting choices. For example, student 1 might have happiness 10 for rank 0 and 9 for rank 1. Student 2 might have happiness 100 for rank 0 and 0 for rank 1. A greedy pick gives rank 0 to student 1 (total $10 + 0 = 10$), whereas the optimal assignment gives rank 1 to student 1 and rank 0 to student 2 (total $9 + 100 = 109$).
- **Q: What is the benefit of passing `status | (1 << i)` by value over modifying and backtracking `status ^= (1 << i)`?**
  - *A*: Passing `status | (1 << i)` directly in the recursive call is pure, immutable, and thread-safe. Backtracking in-place with `^=` risks state corruption if exceptions or early returns occur, and provides no performance advantage when integers are passed by value.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-Down DP with Bitmask Memoization (Current Solution)
```cpp
int helper(int st, int status, int M, int N, const vector<vector<int>>& happy, vector<vector<int>>& dp) {
    if (st >= M || status == (1 << N) - 1) return 0;
    if (dp[st][status] != -1) return dp[st][status];

    int best = helper(st + 1, status, M, N, happy, dp); // skip student

    for (int i = 0; i < N; i++) {
        if (!(status & (1 << i))) {
            best = max(best, happy[st][i] + helper(st + 1, status | (1 << i), M, N, happy, dp));
        }
    }

    return dp[st][status] = best;
}
```

### Approach 2: Bottom-Up Space-Optimized 1D Bitmask DP ($\mathcal{O}(2^N)$ Space)
```cpp
int maxHappinessBottomUp(int M, int N, const vector<vector<int>>& happy) {
    int totalMasks = 1 << N;
    vector<int> dp(totalMasks, 0);

    for (int st = M - 1; st >= 0; st--) {
        vector<int> next_dp = dp; // student st can be skipped
        for (int mask = 0; mask < totalMasks; mask++) {
            for (int i = 0; i < N; i++) {
                if (!(mask & (1 << i))) {
                    next_dp[mask] = max(next_dp[mask], happy[st][i] + dp[mask | (1 << i)]);
                }
            }
        }
        dp = move(next_dp);
    }
    return dp[0];
}
```

### Approach 3: Hungarian Algorithm / MCMF (For Arbitrary $N, M \le 500$)
```cpp
// Formulate as Bipartite Graph:
// Source -> Student nodes (capacity 1, cost 0)
// Student i -> Rank j (capacity 1, cost -happy[i][j])
// Rank j -> Sink (capacity 1, cost 0)
// Run Min-Cost Max-Flow; optimal when N, M are too large for 2^N bitmasking.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Max $N$ Supported | Best Use Case |
|---|---|---|---|---|
| **Top-Down Bitmask DP** | $\mathcal{O}(M \cdot N \cdot 2^N)$ | $\mathcal{O}(M \cdot 2^N)$ | $N \le 12$ | **FAANG Standard**: Simple to write, visits only reachable states |
| **Bottom-Up 1D Bitmask DP** | $\mathcal{O}(M \cdot N \cdot 2^N)$ | $\mathcal{O}(2^N)$ | $N \le 16$ | Memory-constrained environments; eliminates recursion call stack |
| **Hungarian Algorithm (Kuhn-Munkres)** | $\mathcal{O}(\max(M, N)^3)$ | $\mathcal{O}(M \cdot N)$ | $N, M \le 500$ | Large $N$ where $2^N$ explodes; standard polynomial matching |
| **Brute Force Backtracking** | $\mathcal{O}((N + 1)^M)$ | $\mathcal{O}(M)$ | $M, N \le 6$ | Small constraint validation / testing generator |

---

## Pitfalls & Code Bugs to Avoid
1. **Operator Precedence on Bitwise AND**: Writing `(1 << i) & status == 0` evaluates as `(1 << i) & (status == 0)` because `==` has higher precedence than `&`. Always wrap in parentheses: `((status & (1 << i)) == 0)`.
2. **Fixed-Size DP Array Allocation**: Hardcoding `dp.assign(M, vi(1025, -1))` works for $N \le 10$, but crashes with Out-of-Bounds if $N > 10$. Allocate dynamically using `1 << N`.
3. **Forgetting to Reset DP Table Across Test Cases**: In multi-testcase setups, failing to reinitialize the memoization table carries stale answers across runs.
4. **Unpruned Traversal When All Ranks Are Taken**: Continuing to recurse through remaining students when `status == (1 << N) - 1` wastes operations; terminate early to save time.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(M \cdot N \cdot 2^N)$
  - Total distinct states: $M \times 2^N$.
  - Work per state: 1 skip branch + $N$ rank assignments = $\mathcal{O}(N)$ loop.
  - For $N = 10, M = 1000$: $\approx 1000 \times 1024 \times 10 \approx 10^7$ operations, executing well within 0.1s in C++.
- **Space Complexity**:
  - Auxiliary Memory: $\mathcal{O}(M \cdot 2^N)$ for the memoization table `dp[M][1 << N]`.
  - Recursion Call Stack: $\mathcal{O}(M)$ depth.
  - Can be reduced to $\mathcal{O}(2^N)$ using the iterative 1D bottom-up technique.
