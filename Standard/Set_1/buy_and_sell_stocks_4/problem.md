# Best Time to Buy and Sell Stock IV (At Most K Transactions)

## Problem Summary & Core Pattern
- **Problem**: Given an array `prices` of size $N$ and an integer $K$, return the maximum profit achievable by completing **at most $K$ transactions** (buying and selling one share of stock). You cannot engage in multiple transactions simultaneously.
- **Core Pattern**: **Dynamic Programming (State Machine / 3D Memoization / Space-Optimized Tabulation)**. State at day $i$ tracks `(day, holding_flag, transaction_count)`.
  - When $K \ge N/2$, any sequence of peaks and valleys can be harvested, reducing the problem to **Stock II (Greedy Single Pass)** in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Surge Pricing Arbitrage)**: "An Uber fleet driver receives daily projected surge multipliers for $N$ days and holds $K$ promotional transaction vouchers. Each voucher allows buying and selling a fuel futures contract once. Find the maximum profit achievable using at most $K$ vouchers."
- 🏢 **Meta (Ad Spot Budget Allocation)**: "Meta's marketing manager is allocated $K$ ad-buy permissions across an $N$-day campaign window. Given fluctuating daily ad slot prices, determine the optimal sequence of up to $K$ buy-sell trades to maximize ad return."
- 🔍 **Google (Cloud Compute Spot Reservation Limits)**: "A batch job scheduler on Google Cloud is capped at $K$ spot instance reservation trades over $N$ market cycles. Maximize total computing cost savings."
- 📦 **Amazon (Supplier Commodity Forward Contracts)**: "Amazon procurement tracks vendor supply prices across $N$ days with a regulatory cap of $K$ total buy-sell trades. Identify the trading strategy yielding maximum profit margin."

---

## Key Edge Cases to Speak Out Loud
- **$K \ge N/2$ (Unconstrained Cap)**: You can execute transactions on every positive price increase. Optimization bypasses 3D DP to prevent Memory Limit Exceeded (MLE).
- **$K = 0$ or $N \le 1$**: No transactions possible; return `0`.
- **Strictly Decreasing Prices (`[7, 6, 4, 3, 1]`)**: No profitable transactions possible; return `0`.
- **Strictly Increasing Prices (`[1, 2, 3, 4, 5]` with $K = 1$)**: Buy at day 0 (`1`), sell at day 4 (`5`); max profit is `4`.
- **Large $N$ and $K$ ($N = 10^5, K = 10^5$)**: Without $K \ge N/2$ guard, allocating a 3D table of size $N \times 2 \times K$ results in severe MLE ($\sim 1.6\text{ GB}$).

---

## Follow-up Questions (Round 2)
1. **$K \ge N/2$ Optimization Requirement**: "What happens if $K = 10^9$ and $N = 10^5$?"
   - *Answer*: If $K \ge N/2$, we can complete as many transactions as needed. Fall back to greedy Stock II algorithm: sum all positive differences `prices[i] - prices[i-1]` in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.
2. **Transaction Fee / Cooldown Penalty**: "What if each of the $K$ transactions incurs a flat fee $C$ or a mandatory 1-day cooldown?"
   - *Answer*: Subtract fee $C$ upon sale or transition to index `day + 2` after selling.
3. **Optimizing Auxiliary Space to $\mathcal{O}(K)$**: "Can you eliminate the day dimension from the DP matrix?"
   - *Answer*: Maintain two 1D vectors `buy[K+1]` and `sell[K+1]`, updating states sequentially for each day in $\mathcal{O}(K)$ space.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does allocating `vector<vector<vector<long long>>> dp` dynamically per testcase cause memory overhead?**
  - *A*: Nested C++ `std::vector` allocations incur heap allocation overhead per inner vector. For $N=10^5, K=10^5$, this causes high memory overhead and potential cache misses. Flattening into 1D array or space-optimized 1D/2D DP is significantly faster.
- **Q: Should transaction count increment on BUY or on SELL?**
  - *A*: Either is valid as long as it is applied consistently. Typically, incrementing on `SELL` marks a completed transaction cycle.
- **Q: How to prevent Stack Overflow in Top-Down Memoization?**
  - *A*: Top-down recursion has depth $N$. For $N = 10^5$, recursion stack can exceed default limits ($1\text{ MB} - 8\text{ MB}$). Bottom-up tabulation avoids stack frame overhead.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Space-Optimized 1D Tabulation ($\mathcal{O}(K)$ Space - Production Optimal)
```cpp
int maxProfitOptimized(int k, vector<int>& prices) {
    int n = prices.size();
    if (n <= 1 || k == 0) return 0;

    // If K >= N/2, fallback to Greedy Stock II
    if (k >= n / 2) {
        int max_p = 0;
        for (int i = 1; i < n; i++) {
            if (prices[i] > prices[i - 1])
                max_p += prices[i] - prices[i - 1];
        }
        return max_p;
    }

    vector<int> buy(k + 1, INT_MIN), sell(k + 1, 0);
    for (int p : prices) {
        for (int j = 1; j <= k; j++) {
            buy[j]  = max(buy[j], sell[j - 1] - p);
            sell[j] = max(sell[j], buy[j] + p);
        }
    }
    return sell[k];
}
```

### Approach 2: 2D Tabulation DP ($\mathcal{O}(N \cdot K)$ Time & Space)
```cpp
int maxProfitTabulation(int k, vector<int>& prices) {
    int n = prices.size();
    if (n <= 1 || k == 0) return 0;
    
    if (k >= n / 2) {
        int profit = 0;
        for (int i = 1; i < n; i++) profit += max(0, prices[i] - prices[i-1]);
        return profit;
    }

    vector<vector<int>> dp(k + 1, vector<int>(n, 0));
    for (int t = 1; t <= k; t++) {
        int max_diff = -prices[0];
        for (int d = 1; d < n; d++) {
            dp[t][d] = max(dp[t][d - 1], prices[d] + max_diff);
            max_diff = max(max_diff, dp[t - 1][d] - prices[d]);
        }
    }
    return dp[k][n - 1];
}
```

### Approach 3: Top-Down 3D Memoization (Current Solution)
```cpp
long long helper(vector<int>& prices, int day, int flag, int count, int N, int K, vector<vector<vector<long long>>>& dp) {
    if (count > K) return -1e9;
    if (day == N) return 0;
    if (dp[day][flag][count] != -1) return dp[day][flag][count];

    long long res = 0;
    if (flag) { // Buy state
        res = max(res, helper(prices, day + 1, 0, count, N, K, dp) - prices[day]);
    } else { // Sell state
        res = max(res, helper(prices, day + 1, 1, count + 1, N, K, dp) + prices[day]);
    }
    res = max(res, helper(prices, day + 1, flag, count, N, K, dp));
    return dp[day][flag][count] = res;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Memory Risk | Best Use Case |
|---|---|---|---|---|
| **Space-Optimized 1D DP** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(K)$ | Minimal | Top FAANG solution for large $N$ |
| **2D Tabulation DP** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(N \cdot K)$ | Low | Clear matrix visualization |
| **Top-Down 3D Memoization** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(N \cdot K)$ | High (Stack + Dynamic Vectors) | Natural recursive decision tree formulation |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing $K \ge N/2$ Check**: Attempting to allocate 3D vector for $K = 10^9$ causes instant Memory Limit Exceeded (MLE) or crash.
2. **Incorrect Base Case Return Value**: Returning `0` instead of `-1e9` for `count > K` can incorrectly pick invalid transaction paths.
3. **Double Counting Transactions**: Incrementing transaction count on both buy AND sell transitions.
4. **Stack Overflow on Large $N$**: Dynamic recursion depth up to $N = 10^5$ without stack space optimization.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \cdot K)$ where $N$ is total days and $K$ is max transactions. With $K \ge N/2$ optimization, reduces to $\mathcal{O}(N)$ time.
- **Space Complexity**: $\mathcal{O}(N \cdot K)$ for 3D DP table / memoization. Can be optimized to $\mathcal{O}(K)$ auxiliary space using 1D state vectors (`buy[k]`, `sell[k]`).
