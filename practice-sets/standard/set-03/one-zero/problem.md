---
title: One Zero
aliases:
- One Zero • Greedy
type: problem
topic: greedy
patterns: []
tags:
- dsa/type/problem
- dsa/topic/greedy
revision_problem_id: c8efbdcd-76a2-5b5f-9b37-ac4ce8231977
status: unassessed
last_reviewed: null
next_review: null
track: standard
practice_set: set-03
---

# Ones and Zeroes (2D Knapsack Problem)

[Study home](../../../../Study_Home.md) · [Greedy](../../../../topics/greedy/README.md) · [C++ solution](solution.cpp)

## Problem Summary & Core Pattern
- **Problem**: Given an array of binary strings `v` and constraints on maximum zeros ($x$) and maximum ones ($y$), find the maximum size of a subset of strings such that total zeros $\le x$ and total ones $\le y$.
- **Core Pattern**: **Multi-Constraint (2D) 0/1 Knapsack Dynamic Programming**. Each binary string acts as an item with two cost dimensions (`zeros_count`, `ones_count`) and a uniform value of $1$. The choice for each string is binary: **pick** or **skip**.

---

## Key Edge Cases to Speak Out Loud
- **Empty String Array ($N = 0$)**: Return `0` immediately.
- **Zero Budgets ($x = 0, y = 0$)**: Can only pick empty strings `""` (if any exist); otherwise result is `0`.
- **Strings Exceeding Budgets**: Individual string has `zeros > x` or `ones > y`; must be skipped.
- **Single Character Strings**: Strings containing only `0`s (costs `ones = 0`) or only `1`s (costs `zeros = 0`).
- **All Strings Fit**: If sum of all zeros $\le x$ and sum of all ones $\le y$, return total string count $N$.

---

## Follow-up Questions (Round 2)
1. **How to reduce auxiliary space from $\mathcal{O}(N \cdot x \cdot y)$ to $\mathcal{O}(x \cdot y)$?**
   - *Answer*: Convert to Bottom-Up DP using a 2D matrix `dp[x+1][y+1]`. Iterate backward from $x \to \text{zeros}$ and $y \to \text{ones}$ for each string to prevent reusing the same string within the same iteration (standard 0/1 knapsack space optimization trick).
2. **What if strings also have fractional values / priorities (Knapsack with Value)?**
   - *Answer*: Replace the uniform value addition `1 + dp[...]` with `value[i] + dp[...]`.
3. **What if items can be picked infinitely (Unbounded 2D Knapsack)?**
   - *Answer*: Iterate forward from $\text{zeros} \to x$ and $\text{ones} \to y$ in the 2D DP table.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we iterate backwards in the 2D space-optimized DP?**
  - *A*: Iterating backwards ($i$ from $x \to \text{zeros}$, $j$ from $y \to \text{ones}$) ensures that `dp[i - zeros][j - ones]` uses state values from the *previous* string, preventing a single string from being picked multiple times.
- **Q: Top-Down Memoization vs Bottom-Up 2D DP — which is better in practice?**
  - *A*: Top-Down only visits reachable states (can be faster if many states are unreachable), but has recursion stack overhead and $\mathcal{O}(N \cdot x \cdot y)$ memory. Bottom-Up with space optimization uses $\mathcal{O}(x \cdot y)$ memory, eliminating stack overhead and memory allocation costs.
- **Q: Can Greedy (sorting by zeros + ones ratio) work?**
  - *A*: No! Counterexample: $x=2, y=2$, strings = `["11", "00", "01"]`. Greedy sorting by length or ratio might pick sub-optimally. Multi-dimensional 0/1 Knapsack is NP-hard and requires Dynamic Programming.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Bottom-Up 2D DP ($\mathcal{O}(x \cdot y)$ Space - Optimal)
```cpp
int findMaxForm(vector<string>& strs, int m, int n) {
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    for (const string& s : strs) {
        int zeros = 0, ones = 0;
        for (char c : s) {
            if (c == '0') zeros++;
            else ones++;
        }
        
        for (int i = m; i >= zeros; i--) {
            for (int j = n; j >= ones; j--) {
                dp[i][j] = max(dp[i][j], 1 + dp[i - zeros][j - ones]);
            }
        }
    }
    return dp[m][n];
}
```

### Approach 2: Top-Down 3D Memoization ($\mathcal{O}(N \cdot x \cdot y)$ Space)
```cpp
int dp[101][101][101];

int solve(int idx, int zeroes, int ones, const vector<pair<int, int>>& counts) {
    if (idx == counts.size()) return 0;
    if (dp[idx][zeroes][ones] != -1) return dp[idx][zeroes][ones];

    int skip = solve(idx + 1, zeroes, ones, counts);
    int pick = 0;
    if (counts[idx].second <= zeroes && counts[idx].first <= ones) {
        pick = 1 + solve(idx + 1, zeroes - counts[idx].second, ones - counts[idx].first, counts);
    }
    return dp[idx][zeroes][ones] = max(pick, skip);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Stack Risk | Best Use Case |
|---|---|---|---|---|
| **Bottom-Up 2D DP** | $\mathcal{O}(N \cdot x \cdot y)$ | $\mathcal{O}(x \cdot y)$ | None | **Production / Optimal**: Cache-friendly and low memory footprint |
| **Top-Down 3D Memoization** | $\mathcal{O}(N \cdot x \cdot y)$ | $\mathcal{O}(N \cdot x \cdot y)$ | Recursion Stack ($N$) | Quick interview intuition / sparse state space |
| **Brute Force (Recursion)** | $\mathcal{O}(2^N)$ | $\mathcal{O}(N)$ | Call Stack | Small $N \le 20$, baseline verification |

---

## Pitfalls & Code Bugs to Avoid
1. **Swapping Zeros & Ones Parameters**: Confusing parameter order ($x$ max zeros vs $y$ max ones) when passing to helper functions or index dimensions.
2. **Global State Contamination**: Using uninitialized global arrays or failing to `memset(dp, -1, sizeof(dp))` or clear global vectors between multiple test cases.
3. **Forward Iteration in 2D Space Optimization**: Iterating $i$ from $\text{zeros} \to x$ reuses the current string multiple times, breaking the 0/1 knapsack constraint.
4. **Static Array Overflow**: Memory bounds crash if $N, x, y > 100$ while `dp[101][101][101]` is statically sized.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \cdot x \cdot y + \sum |s_i|)$, where $N$ is the number of strings, $x$ is max zeros, $y$ is max ones, and $\sum |s_i|$ is total length of all strings preprocessed to count zeros and ones.
- **Space Complexity**:
  - **Optimal 2D DP**: $\mathcal{O}(x \cdot y)$ auxiliary space.
  - **3D Memoization**: $\mathcal{O}(N \cdot x \cdot y)$ auxiliary table space + $\mathcal{O}(N)$ recursion stack depth.

**Practice set** · Standard / Set 03
