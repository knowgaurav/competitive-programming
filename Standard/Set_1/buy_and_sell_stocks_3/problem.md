# Best Time to Buy and Sell Stock III (At Most 2 Transactions)

## Problem Summary & Core Pattern
- **Problem**: Given an array `prices` of size $N$ where `prices[i]` is the stock price on day $i$, find the maximum profit achievable by completing **at most 2 transactions** (buying and then selling 1 share). You cannot engage in multiple transactions simultaneously (must sell before buying again).
- **Core Pattern**: **Dynamic Programming (State Machine / Memoization)**. The decision state on day $i$ tracks `(day, holds_stock, transaction_count)`. At each day, choose to:
  1. Hold current state.
  2. Buy stock (if currently not holding and transaction count $< 2$).
  3. Sell stock (if holding, incrementing completed transaction count).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Fleet Fuel Futures Contract Trading)**: "An Uber fleet procurement manager is authorized to lock in bulk fuel options at daily market rates. Due to financial compliance, the manager can execute **at most 2 purchase-and-sale cycles** over an $N$-day horizon. Maximize the total net arbitrage profit."
- 🏢 **Meta (Ad Slot Futures Arbitrage)**: "A marketing partner receives daily spot prices for high-converting Meta feed ad slots over $N$ days. They can buy an ad slot and sell it back to third parties up to 2 times during the quarter. Calculate maximum return on investment."
- 🔍 **Google (Spot Compute Instance Reservation)**: "Google Cloud allows enterprise clients to reserve spot compute capacity and release it back to the spot market. A client is granted at most 2 reservation-release cycles per month. Find optimal trading days."
- 📦 **Amazon (Vendor Inventory Options)**: "Amazon procurement monitors seasonal wholesale prices over $N$ days. Given capital constraints allowing at most 2 bulk order purchase-sell cycles, calculate maximum attainable margin."

---

## Key Edge Cases to Speak Out Loud
- **Strictly Decreasing Prices (`[7, 6, 4, 3, 1]`)**: Impossible to make profit; best profit is `0` (do 0 transactions).
- **Strictly Increasing Prices (`[1, 2, 3, 4, 5]`)**: Buy on day 0 (`1`), sell on day 4 (`5`) for profit 4 (or 2 transactions `1->2` and `3->5` giving same profit 4).
- **Flat Prices (`[5, 5, 5, 5]`)**: Zero profit achievable; return `0`.
- **Single Day / Empty Input (`[7]` or `[]`)**: Cannot complete any transaction; return `0`.
- **Two Local Peaks (`[3, 3, 5, 0, 0, 3, 1, 4]`)**: Transaction 1: Buy at 3, sell at 5 (profit 2). Transaction 2: Buy at 0, sell at 4 (profit 4). Total profit = 6.

---

## Follow-up Questions (Round 2)
1. **At Most $K$ Transactions (Stock IV)**: "What if the problem permits at most $K$ transactions instead of 2?"
   - *Answer*: Generalize DP state space to $DP[N][2][K+1]$. If $K \ge N/2$, problem simplifies to Stock II (Unlimited Transactions). Time $\mathcal{O}(N \cdot K)$, Space $\mathcal{O}(K)$.
2. **Unlimited Transactions (Stock II)**: "What if there is no restriction on number of transactions?"
   - *Answer*: Sum up all positive price increments `prices[i] - prices[i-1]` in a single greedy pass ($\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space).
3. **Transaction Fee or Cooldown**: "What if each sale incurs a flat fee $C$ or requires 1 day rest before re-buying?"
   - *Answer*: Modify state machine transitions: subtract fee $C$ on selling, or transition to day $i+2$ after selling when cooldown applies ($\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space).

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Can we solve this problem in $\mathcal{O}(1)$ Auxiliary Space?**
  - *A*: Yes! Use a 4-variable state machine tracking running maximum balances: `buy1 = max(-prices[i])`, `sell1 = max(buy1 + prices[i])`, `buy2 = max(sell1 - prices[i])`, `sell2 = max(buy2 + prices[i])`.
- **Q: Why does standard 3D Top-Down DP risk bugs across multiple test cases in CP platforms?**
  - *A*: If global 3D array `dp[100100][2][3]` is initialized once or cleared with `memset` for $N$, forgetting to clear or hardcoding $N > 100,000$ leads to stale memoization values or segmentation faults.
- **Q: How does the Forward-Backward Prefix/Suffix Array solution work?**
  - *A*: Calculate `left[i]` = max profit from day $0 \dots i$ (1 transaction). Calculate `right[i]` = max profit from day $i \dots N-1$ (1 transaction). Total max profit = $\max_{0 \le i < N} (left[i] + right[i])$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: State Machine $\mathcal{O}(1)$ Space (Optimal)
```cpp
int maxProfitState(vector<int>& prices) {
    int buy1 = INT_MIN, sell1 = 0;
    int buy2 = INT_MIN, sell2 = 0;
    for (int p : prices) {
        buy1  = max(buy1, -p);
        sell1 = max(sell1, buy1 + p);
        buy2  = max(buy2, sell1 - p);
        sell2 = max(sell2, buy2 + p);
    }
    return sell2;
}
```

### Approach 2: Left-Right Split Arrays ($\mathcal{O}(N)$ Space)
```cpp
int maxProfitSplit(vector<int>& prices) {
    int n = prices.size();
    if (n == 0) return 0;
    
    vector<int> left(n, 0), right(n, 0);
    int min_price = prices[0];
    for (int i = 1; i < n; i++) {
        min_price = min(min_price, prices[i]);
        left[i] = max(left[i - 1], prices[i] - min_price);
    }
    
    int max_price = prices[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        max_price = max(max_price, prices[i]);
        right[i] = max(right[i + 1], max_price - prices[i]);
    }
    
    int max_profit = 0;
    for (int i = 0; i < n; i++) {
        max_profit = max(max_profit, left[i] + right[i]);
    }
    return max_profit;
}
```

### Approach 3: Top-Down 3D Memoization DP (Current Solution)
```cpp
long long dp[100100][2][3];
long long helper(vector<int>& prices, int day, int holding, int count, int n) {
    if (day == n || count == 2) return 0;
    if (dp[day][holding][count] != -1) return dp[day][holding][count];
    
    long long skip = helper(prices, day + 1, holding, count, n);
    long long act = 0;
    if (!holding) {
        act = helper(prices, day + 1, 1, count, n) - prices[day];
    } else {
        act = helper(prices, day + 1, 0, count + 1, n) + prices[day];
    }
    return dp[day][holding][count] = max(skip, act);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
|---|---|---|---|---|
| **State Machine 4-Vars** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Low | Optimal FAANG Interview Solution |
| **Left-Right Split Arrays** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Medium | Easy to explain intuitive breakdown |
| **Top-Down 3D DP** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Higher | Flexible for general $K$-transaction extensions |

---

## Pitfalls & Code Bugs to Avoid
1. **Global DP Array Stale Memory across Testcases**: Global array `dp[100100][2][3]` not fully cleared when processing multiple test cases `t > 1`.
2. **Fixed Global Array Size Buffer Overflow**: If $N > 100,000$, static sizing `100100` causes undefined behavior / out-of-bounds access. Use dynamic `vector` or state machine variables instead.
3. **Double Counting Transactions**: Incrementing transaction count on both buy AND sell, limiting total actual transactions to 1 instead of 2.
4. **Allowing Concurrent Holdings**: Buying stock without selling previous share, violating domain rules.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ where $N$ is total trading days. Top-down DP visits $N \times 2 \times 3 = 6N$ states. State-machine approach completes in 1 linear pass.
- **Space Complexity**: $\mathcal{O}(N)$ auxiliary space for Top-down DP memoization table (or $\mathcal{O}(1)$ space using state machine variables `buy1, sell1, buy2, sell2`).
