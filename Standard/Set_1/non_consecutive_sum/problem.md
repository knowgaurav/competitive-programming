# Maximum Sum of Non-Consecutive Elements (House Robber)

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of size $N$, select a subset of elements such that no two selected elements are adjacent in the array, maximizing the total sum of selected elements.
- **Core Pattern**: **Dynamic Programming / Include-Exclude Choice**. At index `i`, we have two options:
  1. **Pick element `i`**: Add `nums[i]` to total sum and recursively solve for subproblem starting at `i + 2`.
  2. **Skip element `i`**: Move to index `i + 1`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Trip Selection with Cooldown)**: "An Uber driver is presented with $N$ potential trip requests scheduled sequentially along a route. If the driver accepts trip $i$, safety regulations require skipping trip $i+1$ for mandatory rest. Find the sequence of trips that maximizes total driver earnings."
- 🏢 **Meta (Feed Ad Placement without Consecutive Ad Burnout)**: "Meta's Feed Ranking service evaluates $N$ post slots for potential ad insertions. To maintain user engagement, ads cannot be placed in consecutive feed slots. Determine the ad layout strategy that yields the maximum ad revenue."
- 🔍 **Google (Data Center Node Power Optimization)**: "A Google Data Center contains $N$ rack servers arranged in a row. Thermal constraints prohibit drawing max power from adjacent server racks simultaneously. Calculate the maximum total compute throughput achievable under these thermal bounds."
- 📦 **Amazon (Warehouse Robotic Fulfillment Route)**: "Amazon fulfillment robots pick items from $N$ consecutive storage bays. To prevent aisle congestion, picking items from adjacent bays back-to-back is forbidden. Maximize total picked item value."

---

## Key Edge Cases to Speak Out Loud
- **Single Element (`N = 1`)**: Array contains only one element `[7]`. Return `7` directly.
- **Two Elements (`N = 2`)**: Array `[4, 9]`. Can only pick one element; max is `max(4, 9) = 9`.
- **All Negative Numbers (`[-5, -2, -8, -1]`)**: If negative values are allowed, picking 0 elements (sum 0) or picking the max single negative element needs explicit product requirement definition.
- **Alternating High-Low Values (`[10, 1, 10, 1, 10]`)**: Ensures optimal choice selects index 0, 2, 4 yielding sum 30 rather than greedy choices.
- **All Equal Values (`[5, 5, 5, 5, 5]`)**: Choose index 0, 2, 4 for total sum 15 ($5 \times \lceil N/2 \rceil$).

---

## Follow-up Questions (Round 2)
1. **Circular Array Constraint (House Robber II)**: "What if the array is arranged in a circle where the first and last elements are also adjacent?"
   - *Answer*: Run DP twice: once for range `0` to `N - 2` and once for range `1` to `N - 1`, taking `max(DP(0...N-2), DP(1...N-1))`. $\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space.
2. **Tree Structure Constraint (House Robber III)**: "What if elements are structured as nodes in a Binary Tree where you cannot select parent and child together?"
   - *Answer*: Tree DP returning a pair `(with_root, without_root)` for each node in post-order traversal ($\mathcal{O}(N)$ time, $\mathcal{O}(H)$ stack space).
3. **Variable Cooldown Distance $K$**: "What if selecting an element requires skipping the next $K$ consecutive elements instead of just 1?"
   - *Answer*: Modify transition to `pick = nums[i] + helper(i + K + 1)`, maintaining $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: What is the main downside of Top-Down Memoization recursion here?**
  - *A*: Memory overhead of call stack frames ($\mathcal{O}(N)$ space) and risk of `StackOverflowError` if $N > 10^5$. Bottom-up DP or 2-variable iterative approach eliminates this stack risk.
- **Q: Can we reduce Auxiliary Space complexity from $\mathcal{O}(N)$ to $\mathcal{O}(1)$?**
  - *A*: Yes. State at index `i` only depends on `dp[i-1]` and `dp[i-2]`. We can track `prev1` (max sum up to `i-1`) and `prev2` (max sum up to `i-2`) using 2 variables.
- **Q: How does this differ from the 0/1 Knapsack problem?**
  - *A*: Unconstrained subset selection with an adjacency state constraint on sequential indices, rather than weight capacity constraints. It has a deterministic 1D DP state transition.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-down Memoization (Recursion)
```cpp
int helper(int lvl, vector<int>& nums, vector<int>& dp) {
    if (lvl >= nums.size()) return 0;
    if (dp[lvl] != -1) return dp[lvl];
    
    int pick = nums[lvl] + helper(lvl + 2, nums, dp);
    int not_pick = helper(lvl + 1, nums, dp);
    
    return dp[lvl] = max(pick, not_pick);
}
```

### Approach 2: Bottom-Up Tabulation DP ($\mathcal{O}(N)$ Space)
```cpp
int houseRobberTabulation(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];
    
    vector<int> dp(n, 0);
    dp[0] = max(0LL, nums[0]);
    dp[1] = max(dp[0], nums[1]);
    
    for (int i = 2; i < n; i++) {
        dp[i] = max(dp[i - 1], nums[i] + dp[i - 2]);
    }
    return dp[n - 1];
}
```

### Approach 3: Space-Optimized Iterative DP ($\mathcal{O}(1)$ Space)
```cpp
int houseRobberOptimized(vector<int>& nums) {
    int prev2 = 0, prev1 = 0;
    for (int x : nums) {
        int curr = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Call Stack Risk | Best Use Case |
|---|---|---|---|---|
| **Top-Down Memoization** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | High (Depth $N$) | Intuitive divide-and-conquer implementation |
| **Bottom-Up Tabulation** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | None | Easy state table debugging |
| **Space-Optimized DP** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | None | Production environment optimal solution |

---

## Pitfalls & Code Bugs to Avoid
1. **Recursion Out-of-Bounds**: Accessing `lvl + 2` without checking `lvl >= N` base condition.
2. **Incorrect Initialization of DP Array**: Filling DP with `0` when `0` can be a valid subproblem result (use `-1` for memoization).
3. **Ignoring Negative Numbers**: If `nums[i]` contains negative values, initializing `res = 0` could forcibly pick empty set when a negative choice might be restricted or mandatory based on problem specifications.
4. **Stack Overflow on Large $N$**: Using deep recursion without increasing stack limit when $N \ge 10^5$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ since each state from `0` to `N-1` is computed exactly once due to memoization/tabulation.
- **Space Complexity**: $\mathcal{O}(N)$ for DP table / memoization array + $\mathcal{O}(N)$ recursion call stack space in Top-Down approach. Optimized iterative approach achieves $\mathcal{O}(1)$ auxiliary space.
