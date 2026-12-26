# Android Unlock Pattern

## 1. Problem Summary & Core Pattern

Count the number of valid unlock patterns of a given length `N` on a 3×3 Android grid. A pattern is valid if it doesn't revisit a dot and any "skipped-over" intermediate dot has already been visited. **Core pattern: Backtracking with constraint pruning** — enumerate all paths on a graph where edge validity depends on visited state.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"Drivers can link waypoints on a city grid to form a route. Two waypoints that are far apart can only be connected if the waypoint between them is already on the route. Count all valid routes of length N."*
- 🏢 **Meta**: *"A user sets a gesture passcode on their device. Given a 3×3 grid, how many distinct passcodes of exactly length N exist? Write clean, bug-free code — we'll time you."*
- 🔍 **Google**: *"Model a 3×3 keypad as a graph where certain edges require an intermediate node to be visited first. Count all Hamiltonian-style paths of length N. Discuss symmetry optimizations."*
- 📦 **Amazon**: *"A warehouse robot navigates a 3×3 shelf grid. It can jump over a shelf only if that shelf was already picked. Count all valid pick-sequences of length N."*

---

## 3. Key Edge Cases to Speak Out Loud

- **N = 1**: Every single dot is a valid pattern → answer is **9**.
- **N = 0**: No dots selected → should return **0** (or 1 depending on definition — clarify with interviewer).
- **N > 9**: Impossible on a 3×3 grid → answer is **0**.
- **Adjacent dots (no skip)**: e.g., dot 0 → dot 1 — no intermediate, always valid if unvisited.
- **Knight-move dots**: e.g., dot 0 → dot 5 — no intermediate exists, always valid if unvisited.
- **Diagonal/straight skips**: e.g., dot 0 → dot 8 (skip dot 4), dot 0 → dot 2 (skip dot 1) — only valid if the midpoint is already visited.

---

## 4. Follow-up Questions (Round 2)

1. **Symmetry optimization**: *"The grid has rotational and reflective symmetry. Can you reduce the search space by computing from only corner/edge/center starts and multiplying?"* (Corners ×4, Edges ×4, Center ×1 → only 3 DFS calls instead of 9.)
2. **All lengths at once**: *"Return an array `ans[1..9]` with counts for every pattern length in a single traversal."*
3. **Forbidden dots**: *"Some dots are broken/disabled. How does your solution change?"* (Add a pre-marked visited set.)

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why not BFS?**
> BFS explores level-by-level and doesn't naturally track per-path visited state without cloning the set at every node. Backtracking (DFS + undo) is the natural fit — O(1) state toggle per step.

**Q: What's the time complexity? Isn't 9! too large?**
> Worst case is all permutations of 9 dots ≈ 362,880 — but the skip constraints prune heavily. For smaller N the branching is cut even further. It's well within limits.

**Q: How does the `mid` table work?**
> For every pair `(i, j)`, we precompute whether a dot lies exactly between them on the grid. If `(row_i + row_j)` and `(col_i + col_j)` are both even, the midpoint exists at `((row_i+row_j)/2, (col_i+col_j)/2)`. Otherwise `mid[i][j] = -1` (no skip constraint).

**Q: Can you do this with bitmask DP instead?**
> Yes — `dp[mask][last]` = number of paths ending at `last` using exactly the dots in `mask`. Transition: try adding any unvisited dot, check skip rule. Time O(2⁹ × 9 × 9). Trades recursion stack for a table, useful if you need all lengths simultaneously.

---

## 6. Alternative Solutions & Trade-off Table

### A. Backtracking with Symmetry (Optimized Current Approach)

```cpp
// Only 3 starts instead of 9
int res = 0;
res += helper(0, N-1) * 4; // corners
res += helper(1, N-1) * 4; // edges
res += helper(4, N-1) * 1; // center
```

### B. Bitmask DP

```cpp
// dp[mask][last] = ways to reach 'last' using exactly 'mask' dots
int dp[1 << 9][9] = {};
for (int i = 0; i < 9; i++) dp[1 << i][i] = 1;
for (int mask = 1; mask < (1 << 9); mask++) {
    if (__builtin_popcount(mask) >= N) continue;
    for (int last = 0; last < 9; last++) {
        if (!dp[mask][last]) continue;
        for (int nxt = 0; nxt < 9; nxt++) {
            if (mask & (1 << nxt)) continue;
            int m = mid[last][nxt];
            if (m != -1 && !(mask & (1 << m))) continue;
            dp[mask | (1 << nxt)][nxt] += dp[mask][last];
        }
    }
}
int ans = 0;
for (int mask = 0; mask < (1 << 9); mask++)
    if (__builtin_popcount(mask) == N)
        for (int i = 0; i < 9; i++) ans += dp[mask][i];
```

### Trade-off Table

| Approach | Time | Space | Stack Risk | Best Use Case |
|---|---|---|---|---|
| Backtracking (brute) | O(9!) worst | O(9) | Deep recursion (max 9) | Simple, interview-friendly |
| Backtracking + symmetry | O(9!) / ~3× faster | O(9) | Same | Quick optimization win |
| Bitmask DP | O(2⁹ × 9²) ≈ 41K | O(2⁹ × 9) ≈ 4.5 KB | None | All lengths at once, no recursion |

---

## 7. Bugs & Pitfalls to Avoid

- **Skip-check direction is wrong**: The condition `if (m != -1 && !visited[m]) continue;` means "if a midpoint exists AND it's NOT visited, skip this move." Reversing this logic is the #1 bug.
- **Forgetting to unmark visited**: After the recursive call, you must set `visited[curr] = 0`. Missing this turns backtracking into a one-shot DFS.
- **Off-by-one on steps**: `helper(curr, N-1)` because the starting dot itself is step 1. Passing `N` instead of `N-1` gives patterns of length N+1.
- **Mid-table for same dot**: Ensure `curr == next` is skipped before checking `mid[curr][next]` to avoid self-loops.

---

## 8. Time & Space Complexity

- **Time**: O(9!) in the worst case (N = 9), but heavily pruned by skip constraints. Practically ≈ 140K recursive calls for N = 9.
- **Auxiliary Space**: O(9) for the visited array + O(9) recursion stack depth = **O(1)** since the grid size is fixed.
