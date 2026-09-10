# Chess and GCD (Sequential Pair Matching Bitmask DP)

## Problem Summary & Core Pattern
- **Problem**: Given an array $A$ of $2N$ integers ($N \le 10$). We must execute $N$ pairing operations (rounds $1$ to $N$). In the $k$-th operation (1-indexed, $k = \text{lvl} + 1$), we choose two previously unselected elements $A[p_1]$ and $A[p_2]$ ($p_1 < p_2$), add $k \times |A[p_1] - A[p_2]| \times \gcd(A[p_1], A[p_2])$ to our total score, and remove them. Find the maximum possible score achievable after all $N$ operations.
- **Core Pattern**: **Bitmask Dynamic Programming (Ordered Pair Partitioning)**.
  - **Implicit Round Deduction**: The current operation number $k$ is deterministically known from the bitmask:
    $$\text{lvl} = \frac{\text{popcount}(\text{mask})}{2}, \quad k = \text{lvl} + 1$$
    Hence, `lvl` is redundant in the DP memoization state; `dp[mask]` alone uniquely defines the subproblem.
  - **State Representation**: `dp[mask]` = Maximum score obtainable from the remaining unselected elements represented by the unset bits of `mask`.
  - **Transition**:
    $$\text{dp}[\text{mask}] = \max_{\substack{p_1 < p_2 \\ p_1, p_2 \notin \text{mask}}} \Big( (\text{lvl} + 1) \cdot |A[p_1] - A[p_2]| \cdot \gcd(A[p_1], A[p_2]) + \text{dp}[\text{mask} \mid (1 \ll p_1) \mid (1 \ll p_2)] \Big)$$
  - **Base Case**: When all $2N$ elements are paired ($\text{lvl} == N$ or $\text{mask} == (1 \ll 2N) - 1$), return $0$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Multi-Round Surge Batch Pairing)**: "Uber dispatch bundles $2N$ pending rider pickups into $N$ sequential dispatch windows (rounds $1 \dots N$). In round $k$, a chosen driver-rider pair $(i, j)$ earns an escalating surge multiplier $k \times |t_i - t_j| \times \gcd(\text{fare}_i, \text{fare}_j)$. Determine the optimal sequence of pairings to maximize total platform dispatch surge yield."
- 🏢 **Meta (Phased Campaign Pairing in Priority Ad Auctions)**: "Meta's ad marketplace pairs $2N$ unallocated advertiser campaigns across $N$ sequential bidding tiers. In tier $k \in [1, N]$, pairing campaigns $i$ and $j$ earns a priority quality score $k \times |\text{bid}_i - \text{bid}_j| \times \gcd(\text{budget}_i, \text{budget}_j)$. Determine the pairing schedule that maximizes auction utility."
- 🔍 **Google (Heterogeneous Batch Task Matching on Pipeline Stages)**: "Google Borg scheduler pairs $2N$ heterogeneous background tasks into $N$ pipeline execution slots. Slot $k$ multiplies task synergy by $k \times |\text{mem}_i - \text{mem}_j| \times \gcd(\text{cpu}_i, \text{cpu}_j)$. Compute the maximum throughput configuration."
- 📦 **Amazon (Robotic Sortation Wave Pairing Across Conveyor Slots)**: "An Amazon fulfillment center routes $2N$ package totes in $N$ successive induction waves. In wave $k$, two unallocated totes $i$ and $j$ are inducted simultaneously with synergy $k \times |w_i - w_j| \times \gcd(d_i, d_j)$. Find the pairing order that maximizes sortation synergy."

---

## Key Edge Cases to Speak Out Loud
- **Identical Elements ($A[p_1] == A[p_2]$)**: The difference $|A[p_1] - A[p_2]| = 0$, meaning the pair yields $0$ score regardless of $\gcd$ or round multiplier $k$.
- **Co-prime Elements ($\gcd(A[p_1], A[p_2]) = 1$)**: Score simplifies to $k \times |A[p_1] - A[p_2]|$.
- **Base Case ($N = 1$, Array Size = 2)**: Exactly one pairing is possible; return $1 \times |A[0] - A[1]| \times \gcd(A[0], A[1])$.
- **All Elements Equal ($A[0] = A[1] = \dots = A[2N-1]$)**: Difference is always zero; total maximum score is strictly $0$.
- **Arithmetic Overflow**: Multiplying $(lvl + 1) \times \text{diff} \times \gcd$ can exceed 32-bit signed integers when $A[i] \approx 10^5$; 64-bit integers (`long long`) must be used for DP and calculations.

---

## Follow-up Questions (Round 2)
1. **Can we fix $p_1$ to the first unset bit (`__builtin_ctz(~mask)`) to reduce transitions from $\mathcal{O}(N^2)$ to $\mathcal{O}(N)$?**
   - *Answer*: **NO!** In unordered matching (e.g. Blossom / Max Weight Matching), fixing $p_1$ works because the order of formed pairs does not affect their weights. However, here **each round has a distinct multiplier $k$**. If you force the first unset element to be paired in the current round, you prohibit configurations where that element is saved for a later, higher-multiplier round. Thus, all pairs $(p_1, p_2)$ must be evaluated in each round.
2. **How can we optimize repeated $\gcd$ calls during DP transitions?**
   - *Answer*: Precompute a 2D matrix $\text{score\_matrix}[i][j] = |A[i] - A[j]| \times \gcd(A[i], A[j])$ in $\mathcal{O}(N^2 \log(\max A))$ time before running the DP. This removes all runtime $\gcd$ overhead from the tight DP loops.
3. **What if $N$ is large ($N \le 100$), but the round multiplier is constant ($k = 1$ for all rounds)?**
   - *Answer*: When the multiplier is uniform ($k = 1$), the problem reduces to finding a Maximum Weight General Matching in a complete graph with $2N$ vertices, which can be solved in polynomial time $\mathcal{O}(V^3)$ using **Edmonds' Blossom Algorithm**.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is `dp` indexed only by `mask` and not `dp[lvl][mask]`?**
  - *A*: The number of set bits in `mask` equals $2 \times \text{lvl}$. Because $\text{lvl} = \text{popcount}(\text{mask}) / 2$, `lvl` is a deterministic function of `mask`. Storing `dp[lvl][mask]` would waste memory and create redundant states.
- **Q: Why does a Greedy strategy (e.g., sorting pair scores and assigning largest multipliers to largest scores) fail?**
  - *A*: Pairing is mutually exclusive: choosing pair $(A, B)$ prevents choosing $(A, C)$ or $(B, D)$. A greedy selection for the top multiplier may consume an element that could have unlocked significantly higher scores across other pairs, yielding a suboptimal global sum.
- **Q: Exactly how many states are visited out of the $2^{2N}$ total masks?**
  - *A*: Only masks with an **even number of set bits** are ever reached, since elements are consumed in pairs of 2. That is $\sum_{k=0}^N \binom{2N}{2k} = 2^{2N - 1}$ states (exactly half of $2^{2N}$, i.e., $2^{19} = 524,288$ states for $N = 10$).

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-Down Bitmask DP with Memoization (Current Solution)
```cpp
int helper(int mask, int N, const vector<int>& A, vector<int>& dp) {
    if (mask == (1 << (2 * N)) - 1) return 0;
    if (dp[mask] != -1) return dp[mask];

    int lvl = __builtin_popcount(mask) / 2;
    int res = 0;

    for (int p1 = 0; p1 < 2 * N; p1++) {
        if (mask & (1 << p1)) continue;
        for (int p2 = p1 + 1; p2 < 2 * N; p2++) {
            if (mask & (1 << p2)) continue;
            int gain = (lvl + 1) * abs(A[p1] - A[p2]) * std::gcd(A[p1], A[p2]);
            res = max(res, gain + helper(mask | (1 << p1) | (1 << p2), N, A, dp));
        }
    }

    return dp[mask] = res;
}
```

### Approach 2: Bottom-Up Iterative DP with Precomputed Costs ($\mathcal{O}(N^2 2^{2N})$)
```cpp
long long maxScoreBottomUp(int N, const vector<long long>& A) {
    int totalMasks = 1 << (2 * N);
    vector<vector<long long>> cost(2 * N, vector<long long>(2 * N, 0));
    for (int i = 0; i < 2 * N; i++) {
        for (int j = i + 1; j < 2 * N; j++) {
            cost[i][j] = abs(A[i] - A[j]) * std::gcd(A[i], A[j]);
        }
    }

    vector<long long> dp(totalMasks, 0);

    for (int mask = 0; mask < totalMasks; mask++) {
        int cnt = __builtin_popcount(mask);
        if (cnt % 2 != 0) continue;
        int lvl = cnt / 2;

        for (int p1 = 0; p1 < 2 * N; p1++) {
            if (mask & (1 << p1)) continue;
            for (int p2 = p1 + 1; p2 < 2 * N; p2++) {
                if (mask & (1 << p2)) continue;
                int nmask = mask | (1 << p1) | (1 << p2);
                dp[nmask] = max(dp[nmask], dp[mask] + (lvl + 1) * cost[p1][p2]);
            }
        }
    }

    return dp[totalMasks - 1];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Max $N$ Supported | Best Use Case |
|---|---|---|---|---|
| **Top-Down Bitmask DP** | $\mathcal{O}(2^{2N} \cdot N^2 \log(\max A))$ | $\mathcal{O}(2^{2N})$ | $N \le 10$ | Natural recursive structure; visits only reachable even masks |
| **Bottom-Up DP + Precomputed Costs** | $\mathcal{O}(N^2 \log(\max A) + 2^{2N} \cdot N^2)$ | $\mathcal{O}(2^{2N})$ | $N \le 10$ | **FAANG Standard**: Fastest execution, no recursion overhead |
| **Edmonds' Blossom Algorithm** | $\mathcal{O}((2N)^3)$ | $\mathcal{O}(N^2)$ | $N \le 200$ | Only applicable when round multipliers are uniform ($k = 1$) |
| **Brute Force Permutations** | $\mathcal{O}((2N)!)$ | $\mathcal{O}(N)$ | $N \le 4$ | Verification generator on small test cases |

---

## Pitfalls & Code Bugs to Avoid
1. **Invalid First-Unset-Bit Pruning**: Assuming `p1 = __builtin_ctz(~mask)` works. This breaks optimality because the sequence of rounds applies different multipliers ($1, 2, \dots, N$). Every pair combination must be tried in every round.
2. **Redundant 2D DP Table**: Declaring `dp[11][1 << 20]` wastes cache and memory when `dp[1 << 20]` is completely sufficient since $\text{lvl} = \text{popcount}(\text{mask}) / 2$.
3. **Repeated GCD Computations**: Calling `gcd` inside the innermost transition loop can cause TLE if $N = 10$. Precomputing `gcd` in a 2D matrix speeds up execution by up to $10\times$.
4. **Integer Overflow**: Always calculate with 64-bit integers (`long long`), as cumulative multiplied products easily overflow 32-bit signed integers.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(2^{2N} \cdot N^2 \cdot \log(\max A))$
  - Number of reachable states: $2^{2N - 1}$ (masks with even popcount). For $N = 10$, this is $2^{19} = 524,288$ states.
  - Transitions per state: $\binom{2N - 2\cdot \text{lvl}}{2} \le \binom{20}{2} = 190$ pairs.
  - Average transitions per state: $\approx 50$. Total operations $\approx 5 \times 10^5 \times 50 \approx 2.5 \times 10^7$, well within 0.2 seconds in C++.
- **Space Complexity**: $\mathcal{O}(2^{2N})$
  - DP table `dp[1 << 20]` requires $2^{20} \times 8 \text{ bytes} = 8.38 \text{ MB}$.
  - Recursion call stack depth is $\mathcal{O}(N)$.
