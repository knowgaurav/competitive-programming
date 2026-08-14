# Best Time to Buy and Sell Stock II

## Problem Summary & Core Pattern
- **Problem**: Given an array `prices` of size $N$ representing daily stock prices, find the maximum total profit from executing unlimited buy/sell transactions (holding at most 1 stock at any given time).
- **Core Pattern**: **Greedy Accumulation / Peak-Valley Harvesting**. Since any multi-day price gain $prices[j] - prices[i]$ equals the sum of contiguous daily price differences $\sum_{k=i+1}^{j} (prices[k] - prices[k-1])$, capturing every positive daily price jump ($prices[i] > prices[i-1]$) yields the overall optimal profit.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Multi-Trip Driver Surge Harvesting)**: "An Uber driver can accept and complete multiple trips across a multi-hour window. Given hourly surge pricing multiplier trends, calculate the total maximum fare profit the driver can accumulate by exploiting every positive rate increase between consecutive hours."
- 🏢 **Meta (Continuous Content Ad Bidding Arbitrage)**: "An automated Meta advertising bot can purchase and resell ad slots continuously over a week. Given daily expected ad impression CPM prices, optimize the total campaign profit by capitalizing on all upward price movements."
- 🔍 **Google (Dynamic Energy Trading in Data Centers)**: "Google data centers buy grid electricity when prices drop and sell back excess stored solar energy when prices peak. Given daily power prices over $N$ days, compute the total profit earned by selling on every day price strictly increases from the previous day."
- 📦 **Amazon (High-Frequency Merchant Inventory Arbitrage)**: "An Amazon marketplace merchant can execute multiple buying and selling trades for a volatile commodity without transaction limits. Determine maximum total profit achievable over $N$ days."

---

## Key Edge Cases to Speak Out Loud
- **Monotonically Decreasing Prices (`[7, 6, 4, 3, 1]`)**: No positive daily differences; loop accumulates `0`, total profit is `0`.
- **Monotonically Increasing Prices (`[1, 2, 3, 4, 5]`)**: Captures every adjacent gain $(2-1)+(3-2)+(4-3)+(5-4) = 4$, which equals selling on day 5 after buying on day 1.
- **Flat Prices (`[3, 3, 3, 3]`)**: All adjacent differences are `0`; total profit is `0`.
- **Zig-Zag Prices (`[1, 5, 2, 8, 3, 10]`)**: Gains harvested at each peak: $(5-1) + (8-2) + (10-3) = 4 + 6 + 7 = 17$.
- **Single Element / Empty Input (`[5]` or `[]`)**: Loop does not execute; returns `0`.

---

## Follow-up Questions (Round 2)
1. **Transaction Fee (LeetCode 714)**: "What if every transaction incurs a fixed fee $F$?"
   - *Answer*: Simple adjacent sum breaks because frequent trades incur repeated fees. Use Dynamic Programming with 2 state variables (`hold` and `cash`): `hold = max(hold, cash - price)`, `cash = max(cash, hold + price - fee)` in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.
2. **1-Day Cooldown (LeetCode 309)**: "What if selling a stock requires a mandatory 1-day cooldown before buying again?"
   - *Answer*: State-machine DP with 3 states (`held`, `sold`, `rest`): `held = max(held, rest - price)`, `sold = held + price`, `rest = max(rest, sold)` in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.
3. **At Most $K$ Transactions (LeetCode 188)**: "What if you can perform at most $K$ transactions?"
   - *Answer*: If $K \ge N/2$, fallback to this Stock II greedy algorithm ($\mathcal{O}(N)$). Otherwise, use 2D DP `dp[k][i]` taking $\mathcal{O}(N \cdot K)$ time and $\mathcal{O}(K)$ space.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does buying on day 1 and selling on day 4 equal buying on day 1, selling day 2, buying day 2, selling day 3, buying day 3, and selling day 4?**
  - *A*: Mathematically, $(p_4 - p_1) = (p_4 - p_3) + (p_3 - p_2) + (p_2 - p_1)$. Since there are zero transaction fees, executing continuous 1-day trades across an ascending sequence yields the exact same total profit as a single multi-day hold.
- **Q: Is this algorithm Greedy or Dynamic Programming?**
  - *A*: It is a Greedy local choice strategy that yields the global optimum because the problem exhibits optimal substructure with zero transaction costs.
- **Q: Why return `long long` instead of `int`?**
  - *A*: If price differences are large and $N$ is up to $10^5$, cumulative profit could exceed 32-bit signed integer limits ($2 \cdot 10^9$), causing integer overflow. `long long` prevents arithmetic overflow.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Greedy One-Pass Adjacent Difference (Optimal)
```cpp
long long maxProfitGreedy(vector<int>& prices) {
    long long res = 0;
    for (size_t i = 1; i < prices.size(); ++i) {
        if (prices[i] > prices[i-1]) {
            res += (prices[i] - prices[i-1]);
        }
    }
    return res;
}
```

### Approach 2: Peak-Valley Simulation
```cpp
long long maxProfitPeakValley(vector<int>& prices) {
    long long max_profit = 0;
    int i = 0, n = prices.size();
    while (i < n - 1) {
        while (i < n - 1 && prices[i] >= prices[i+1]) i++;
        int valley = prices[i];
        while (i < n - 1 && prices[i] <= prices[i+1]) i++;
        int peak = prices[i];
        max_profit += (peak - valley);
    }
    return max_profit;
}
```

### Approach 3: State-Machine DP
```cpp
long long maxProfitDP(vector<int>& prices) {
    long long hold = -1e18, cash = 0;
    for (int p : prices) {
        long long prev_cash = cash;
        cash = max(cash, hold + p);
        hold = max(hold, prev_cash - p);
    }
    return cash;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Read Passes | Best Use Case |
|---|---|---|---|---|
| **Greedy Single Pass** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Shortest code & optimal execution |
| **Peak-Valley Simulation** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Intuitive visualization of trade pairs |
| **State-Machine DP** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Extensible to transaction fees & cooldowns |

---

## Pitfalls & Code Bugs to Avoid
1. **Integer Overflow**: Accumulating profit into a standard 32-bit `int` instead of `long long` when prices are large or $N$ is up to $10^5$.
2. **Index Out of Bounds**: Loop starting from `i = 0` and accessing `a[i-1]`, or starting `i = 1` without checking if $N=0$.
3. **Adding Negative Differences**: Forgetting the `max(0, prices[i] - prices[i-1])` condition and subtracting losses on market drops.
4. **Trying to Hold Multiple Shares Simultaneously**: Misinterpreting the problem as allowing buying multiple shares without selling prior purchases.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass scanning array of size $N$. Performs 1 subtraction and 1 addition per step.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space storing scalar accumulator `res`.
