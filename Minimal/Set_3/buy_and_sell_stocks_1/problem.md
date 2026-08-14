# Best Time to Buy and Sell Stock

## Problem Summary & Core Pattern
- **Problem**: Given an array `prices` of size $N$ where `prices[i]` is the stock price on day $i$, find the maximum profit from buying on one day and selling on a future day. Return `0` if no profit is possible.
- **Core Pattern**: **Single-Pass Greedy / Dynamic Programming (Running Minimum Tracking)**. Maintain the lowest buy price seen so far (`best_buy_price`) and compute potential profit `prices[i] - best_buy_price` at each day $i$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Dynamic Fuel Price Arbitrage)**: "An Uber fleet driver receives daily projected fuel prices for the next $N$ days. The driver is allowed to buy bulk fuel on one day and sell back unused capacity on a single future day. Calculate the maximum profit the driver can net."
- 🏢 **Meta (Ad Impression Cost vs Revenue Window)**: "A marketing manager tracks daily ad spot prices over $N$ days. Given a budget to buy 1 ad slot and sell it back later before campaign end, determine the optimal buy and sell days to maximize return on ad spend (ROAS)."
- 🔍 **Google (Cloud Compute Spot Instance Leasing)**: "Google Cloud tracks daily spot instance pricing. A batch processing job requires locking in a spot instance rate on day $i$ and relinquishing it on day $j$ ($j > i$). Find the maximum cost savings difference achievable."
- 📦 **Amazon (Inventory Supplier Price Arbitrage)**: "Amazon procurement tracks vendor supply prices for a commodity item across $N$ consecutive days. Identify the single best pair of days to execute a buy-then-sell transaction to maximize profit margin."

---

## Key Edge Cases to Speak Out Loud
- **Strictly Decreasing Prices (`[7, 6, 4, 3, 1]`)**: No profit can be made; minimum buy price updates constantly while max profit remains `0`.
- **Strictly Increasing Prices (`[1, 2, 3, 4, 5]`)**: Buy on day 1 (`1`) and sell on day $N$ (`5`); maximum profit is $5 - 1 = 4$.
- **Flat Prices (`[5, 5, 5, 5]`)**: Buy and sell prices match everywhere; returns `0`.
- **Single Day / Empty Input (`[7]` or `[]`)**: Cannot buy and sell on separate days; return `0` (validate $N < 2$).
- **Large Price Spikes (`[100, 1, 10, 1, 1000]`)**: Ensures algorithm updates `best_buy_price` dynamically before calculating potential spikes.

---

## Follow-up Questions (Round 2)
1. **Unlimited Transactions (Stock II)**: "What if you can buy and sell multiple times (at most 1 stock held at any time)?"
   - *Answer*: Sum all positive price differences $prices[i] - prices[i-1]$ in a single greedy pass ($\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space).
2. **At Most $K$ Transactions (Stock IV)**: "What if you are allowed at most $K$ transactions?"
   - *Answer*: Use Dynamic Programming with 2 states (Hold / Not Hold) for each transaction $1 \dots K$ in $\mathcal{O}(N \cdot K)$ time and $\mathcal{O}(K)$ space.
3. **Transaction Fee or Cooldown**: "What if each sale incurs a transaction fee or requires a 1-day cooldown before buying again?"
   - *Answer*: State-machine DP with variables `hold`, `sell`, `cooldown` updated iteratively in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Can we solve this using Kadane's Algorithm for Maximum Subarray Sum?**
  - *A*: Yes. Create a daily price difference array $D[i] = prices[i] - prices[i-1]$. Finding maximum profit is equivalent to finding the maximum subarray sum in $D$.
- **Q: Why don't we need to store all previous prices or use a nested loop?**
  - *A*: Because the future sell day $j$ only cares about the minimum price in range $0 \dots j-1$. Maintaining a single scalar `best_buy_price` captures all necessary historical state.
- **Q: How do you handle stream processing where prices arrive one by one?**
  - *A*: Maintain two integer state variables (`max_profit` and `min_price`). Update `max_profit = max(max_profit, current_price - min_price)` and `min_price = min(min_price, current_price)` in $\mathcal{O}(1)$ time per incoming price event.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Single Pass Greedy (Optimal)
```cpp
int maxProfitGreedy(vector<int>& prices) {
    int max_p = 0, min_buy = INT_MAX;
    for (int p : prices) {
        min_buy = min(min_buy, p);
        max_p = max(max_p, p - min_buy);
    }
    return max_p;
}
```

### Approach 2: Kadane's Algorithm on Price Differences
```cpp
int maxProfitKadane(vector<int>& prices) {
    int max_curr = 0, max_so_far = 0;
    for (size_t i = 1; i < prices.size(); ++i) {
        max_curr = max(0, max_curr + (prices[i] - prices[i-1]));
        max_so_far = max(max_so_far, max_curr);
    }
    return max_so_far;
}
```

### Approach 3: Brute Force (Nested Loops)
```cpp
int maxProfitBrute(vector<int>& prices) {
    int max_p = 0;
    for (size_t i = 0; i < prices.size(); ++i) {
        for (size_t j = i + 1; j < prices.size(); ++j) {
            max_p = max(max_p, prices[j] - prices[i]);
        }
    }
    return max_p;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Read Passes | Best Use Case |
|---|---|---|---|---|
| **Single Pass Greedy** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Ideal FAANG interview solution |
| **Kadane's on Differences** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Demonstrates connection to Max Subarray |
| **Brute Force** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | $\mathcal{O}(N^2)$ | Naive baseline to state before optimizing |

---

## Pitfalls & Code Bugs to Avoid
1. **Buying and Selling on Same Day or Reverse Order**: Calculating profit as $prices[i] - prices[j]$ where $i < j$ (selling before buying) or allowing $i = j$.
2. **Uninitialized `best_buy_price`**: Initializing `best_buy_price` to `0` instead of `prices[0]` or `INT_MAX`, leading to incorrect zero-profit bounds when prices $> 0$.
3. **Out-of-Bounds on Empty/Single-element Input**: Accessing `a[0]` without checking if `a.empty()`.
4. **Integer Overflow on Price Differences**: If price values approach `INT_MAX` and `INT_MIN`, subtract operations could overflow signed 32-bit integers (use `long long` if constraints exceed $2 \cdot 10^9$).

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass scanning array of size $N$. Performs 1 min comparison and 1 max comparison per element.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space for running variables `res` and `best_buy_price`.
