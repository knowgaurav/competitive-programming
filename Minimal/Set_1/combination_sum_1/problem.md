# Combination Sum I — Quick FAANG & Uber Interview Notes

## 1. Summary & Core Pattern

- **LeetCode**: [39. Combination Sum](https://leetcode.com/problems/combination-sum/)
- **Pattern**: Backtracking / DFS (Unlimited reuse of candidates)
- **Goal**: Find all unique combinations of numbers in `candidates` that sum up to `target`.

---

## 2. FAANG & Uber Interviewer Question Variations

Interviewers disguise this question in real-world system scenarios:

- 🚗 **Uber (Ride Pass & Fare Promo Combinations)**: "Given a list of fixed ride discount voucher values `[1, 2, 5]` dollars, return all distinct voucher combinations that add up to an exact fare credit of `$N`. Multiple vouchers of the same denomination can be applied."
- 🏢 **Meta (Coin Change)**: "Given coin denominations `[1, 2, 5]`, return all unique ways to make change for `$N`."
- 🔍 **Google (CPU Allocation)**: "Pick server sizes `[2, 3, 7] vCPU` to hit an exact total CPU load of `C`."
- 📦 **Amazon (Ad Budgeting)**: "Select package prices `[p1, p2]` repeatedly to exhaust a fixed ad budget `$B`."

---

## 3. Critical Edge Cases (State Out Loud First!)

- `target = 0`: Return `[[]]` (empty set).
- `candidates` is empty: Return `[]`.
- All candidates > `target`: Return `[]` (stop early).
- Single candidate (`[3]`, target `9`): Output `[[3, 3, 3]]`.
- Presence of `0`: Ask interviewer if candidates are strictly positive ($>0$). Reusing `0` causes infinite recursion!

---

## 4. Follow-up Questions (Round 2 Escalations)

- **Use each number ONCE?** (Combination Sum II)
  - Increment index `i + 1` in recursive calls. Sort array and skip duplicates: `if (i > start && nums[i] == nums[i-1]) continue;`
- **Only need the COUNT of combinations?**
  - Switch from Backtracking $O(2^T)$ to DP / Unbounded Knapsack $O(N \cdot T)$.
- **Negative numbers allowed?**
  - Causes infinite recursion loops unless maximum path length is capped.

---

## 5. Common Interviewer Cross-Questions (Quick Q&A)

**Q: Why sort the candidates array upfront?**
> **A:** Enables early pruning! When `curr_sum + nums[i] > target`, we can `break` out of the loop immediately instead of checking larger numbers.

**Q: How do you prevent duplicate answers like `[2, 3]` and `[3, 2]`?**
> **A:** We pass loop index `i` as the next start level `generate_subsets(i, ...)`. This forces combinations to stay in non-decreasing order without using an expensive `std::set`.

**Q: Will this crash if `target = 100,000` and `candidates = [1]`?**
> **A:** Yes, recursion stack depth reaches $10^5$, causing a **Stack Overflow** (`SIGSEGV`). Use iterative BFS or DP tabulation for deep targets.

**Q: Why pass `vector<int>& subset` by reference?**
> **A:** Passing by value copies the array at every node, wasting time and memory. Reference makes push/pop $O(1)$.

---

## 6. Alternative Solutions & Trade-offs

### Option A: Iterative BFS (Queue-based, No Stack Overflow Risk)
```cpp
// Push {sum, start_index, path} into a queue
queue<tuple<int, int, vector<int>>> q;
q.push({0, 0, {}});
while(!q.empty()){
    auto [sum, idx, path] = q.front(); q.pop();
    if (sum == target) { res.push_back(path); continue; }
    for (int i = idx; i < candidates.size(); i++) {
        if (sum + candidates[i] <= target) {
            auto next_path = path; next_path.push_back(candidates[i]);
            q.push({sum + candidates[i], i, next_path});
        }
    }
}
```

### Option B: Bottom-Up DP Tabulation
```cpp
// dp[w] stores valid combination lists for sum w
vector<vector<vector<int>>> dp(target + 1);
dp[0] = {{}};
for (int c : candidates)
    for (int w = c; w <= target; w++)
        for (auto comb : dp[w - c]) { comb.push_back(c); dp[w].push_back(comb); }
```

### Quick Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Stack Overflow Risk? | Best Used For |
| :--- | :--- | :--- | :--- | :--- |
| **Backtracking (Solution)** | $O(N^{T/M})$ | $O(T/M)$ | ⚠️ Yes (Deep recursion) | Standard interview default |
| **Iterative BFS** | $O(N^{T/M})$ | $O(\text{Queue Size} \cdot T)$ | 🟢 No | Avoiding stack limits |
| **Bottom-Up DP** | $O(N \cdot T \cdot \text{num\_combs})$ | $O(T \cdot \text{num\_combs})$ | 🟢 No | Counting total paths |

---

## 7. Common Bugs & Pitfalls

- ❌ **Global state bug**: Forgetting `res.clear();` between multiple test runs.
- ❌ **Missing backtrack**: Forgetting `subset.pop_back()` after recursive call.
- ❌ **Generating permutations**: Passing `0` instead of `i` in recursive calls.

---

## 8. Time & Space Complexity

- **Time Complexity**: $\mathcal{O}(N^{T/M})$ where $T = \text{target}$ and $M = \min(\text{candidates})$.
- **Space Complexity**: $\mathcal{O}(T/M)$ auxiliary recursion stack space.
