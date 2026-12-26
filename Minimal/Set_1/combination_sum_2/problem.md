# Combination Sum III — Quick FAANG & Uber Interview Notes

## 1. Summary & Core Pattern

- **LeetCode**: [216. Combination Sum III](https://leetcode.com/problems/combination-sum-iii/)
- **Pattern**: Backtracking / Bitmasking / Subsets Generation
- **Goal**: Find all valid combinations of $k$ distinct numbers picked from $1$ to $9$ that sum up to $n$.

---

## 2. FAANG & Uber Interviewer Question Variations

- 🚗 **Uber (Driver Shift Pool Allocation)**: "Pick exactly $k$ distinct driver shift lengths (1 to 9 hours) to total an exact coverage target of $n$ hours for a regional dispatch zone."
- 🏢 **Meta (Pin Code Generator)**: "Find all $k$-digit security tokens using unique digits 1–9 whose digits sum to $n$."
- 🔍 **Google (Resource Partitioning)**: "Distribute workload $n$ across exactly $k$ unique worker pools sized 1 to 9."
- 📦 **Amazon (Coupon Bundles)**: "Pick $k$ distinct discount tier cards (values 1–9) totaling $n$ dollars."

---

## 3. Critical Edge Cases (State Out Loud First!)

- $k > 9$ or $n > 45$: Impossible (max sum of digits 1–9 is 45). Return `[]`.
- $n < \frac{k(k+1)}{2}$: Impossible (minimum possible sum of smallest $k$ digits). Return `[]`.
- $k = 1$: Valid if $1 \le n \le 9$. Return `[[n]]`.

---

## 4. Follow-up Questions (Round 2 Escalations)

- **Digits can be repeated?**
  - Use Unbounded Backtracking / DP Knapsack instead of bitmask/subsets of 9 digits.
- **Numbers range from 1 to $N$ instead of 1 to 9?**
  - Bitmasking fails when $N > 64$. Switch to standard recursive DFS backtracking: `backtrack(start_digit, current_sum, current_k)`.

---

## 5. Common Interviewer Cross-Questions (Quick Q&A)

**Q: Why does bitmasking work well for digits 1–9?**
> **A:** Because the search space is tiny ($2^9 = 512$ subsets). Iterating through 512 masks takes $O(1)$ constant time.

**Q: Why prefer DFS recursion over Bitmasking for arbitrary range $1..N$?**
> **A:** DFS allows early pruning (`sum > n` or `subset.size() > k`), skipping whole subtrees. Bitmasking must evaluate mask bits for all subsets unless optimized.

**Q: How do you guarantee unique combinations without duplicate sorting?**
> **A:** Since candidate digits (1–9) are strictly increasing and selected in increasing order of mask bits, combinations are naturally unique and sorted.

---

## 6. Alternative Solutions & Trade-offs

### Alternative: Recursive Backtracking with Early Pruning (DFS)
```cpp
void dfs(int start, int k, int target, vector<int>& path, vector<vector<int>>& res) {
    if (target == 0 && path.size() == k) { res.push_back(path); return; }
    if (target < 0 || path.size() >= k) return; // Early pruning

    for (int i = start; i <= 9; ++i) {
        path.push_back(i);
        dfs(i + 1, k, target - i, path, res);
        path.pop_back();
    }
}
```

### Quick Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Bitmasking (`solution.cpp`)** | $\mathcal{O}(2^9 \cdot 9) = \mathcal{O}(1)$ | $\mathcal{O}(1)$ | 🟢 Very Simple | Fixed candidate set (1 to 9) |
| **DFS Backtracking** | $\mathcal{O}(\binom{9}{k})$ | $\mathcal{O}(k)$ (Recursion stack) | 🟢 Clean & Scalable | Variable range $1..N$ |

---

## 7. Common Bugs & Pitfalls

- ❌ **Incorrect bit shift**: Using `1 << i` without zero-indexing alignment (array `nums` is 0-indexed for digits 1..9).
- ❌ **Missing size check**: Forgetting to verify `subset.size() == k`.

---

## 8. Time & Space Complexity

- **Time Complexity**: $\mathcal{O}(1)$ constant bounds ($2^9 \times 9 = 4,608$ operations).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
