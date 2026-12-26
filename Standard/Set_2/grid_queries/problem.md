# Grid Queries (Search a 2D Matrix II)

## 1. Problem Summary & Core Pattern

Given an $N \times M$ 2D matrix where each row is sorted in ascending order from left to right and each column is sorted in ascending order from top to bottom, determine if a target value $X$ exists in the matrix. **Core pattern: Staircase Search / Saddleback Search (2D Pointer Elimination)** — starting at the top-right corner `(0, M-1)` or bottom-left corner `(N-1, 0)` eliminates an entire row or column at each comparison in $O(N + M)$ time.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"In a ride pricing engine, base fares are organized in a 2D grid indexed by distance tier (rows) and surge multiplier tier (columns), both sorted ascending. Given $Q$ target fare lookups, verify if an exact fare quote exists in the tariff grid."*
- 🏢 **Meta**: *"A 2D user interaction affinity matrix stores user engagement scores sorted along both dimensions. Given target threshold $X$, quickly check if any user pair matches this score exactly."*
- 🔍 **Google**: *"Search for a target elevation in a digital elevation model where elevation increases monotonically both South-to-North and West-to-East. Optimize query response time for millions of coordinate lookups."*
- 📦 **Amazon**: *"A warehouse storage bin grid is indexed by package weight (rows) and volume (columns), both sorted. Check if an item with specific dimension product $X$ can fit an exact slot."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$1 \times 1$ Matrix**: Single comparison `grid[0][0] == x`.
- **Target smaller than minimum**: `x < grid[0][0]` — immediately returns `false`.
- **Target larger than maximum**: `x > grid[N-1][M-1]` — immediately returns `false`.
- **Target within global range but missing**: e.g., `grid = [[1, 4], [2, 5]]`, target = `3` — requires walking the full staircase to exit condition without match.
- **Asymmetric Grid ($N \gg M$ or $M \gg N$)**: Non-square matrix where row/col bounds must be checked independently (`i < N && j >= 0`).

---

## 4. Follow-up Questions (Round 2)

1. **Count occurrences / Find all coordinates**: *"What if duplicates are allowed and we need to count total occurrences of $X$?"* (Continue moving instead of immediately returning `true`, or use divide-and-conquer binary partitioning).
2. **Strictly Sequential Matrix (LeetCode 74)**: *"What if the first element of each row is strictly greater than the last element of the previous row?"* (Flatten conceptually to a 1D array of size $N \times M$ and perform single binary search in $O(\log(N \cdot M))$).
3. **$K$-th Smallest Element in Sorted Matrix**: *"How would you find the $K$-th smallest element in this same 2D sorted matrix?"* (Binary search on the value range `[grid[0][0], grid[N-1][M-1]]` using the staircase counter in $O((N + M) \log(\text{max} - \text{min}))$).

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why can't we start from the top-left `(0, 0)` or bottom-right `(N-1, M-1)` corner?**
> At `(0, 0)`, moving right increases the value and moving down also increases the value. If `grid[0][0] < x`, we cannot decide which direction to branch. At top-right `(0, M-1)`, moving left **decreases** and moving down **increases**, providing a deterministic binary decision.

**Q: When is Binary Search on each row ($O(N \log M)$) faster than Staircase Search ($O(N + M)$)?**
> When $N \ll M$ (e.g., $N = 5, M = 10^6$), $N \log_2 M \approx 5 \times 20 = 100$, whereas $N + M \approx 10^6$. If $M \gg N$, binary searching each row (or columns if $M \ll N$) is asymptotically superior.

**Q: Can we achieve $O(\log N \cdot \log M)$ using 2D Divide and Conquer?**
> A quadtree-style 2D divide-and-conquer discarding 1 of 4 quadrants yields recurrence $T(N) = 3T(N/2) + O(1)$, giving $O(N^{\log_2 3}) \approx O(N^{1.58})$, which is slower than $O(N + M)$. However, specialized binary-search partitioning can achieve $O(N \log(M/N))$ when dimensions are skewed.

---

## 6. Alternative Solutions & Trade-off Table

### A. Staircase Search (Optimal & Standard)

```cpp
bool searchMatrix(vector<vector<int>>& grid, int x) {
    if (grid.empty() || grid[0].empty()) return false;
    int n = grid.size(), m = grid[0].size();
    int row = 0, col = m - 1;
    while (row < n && col >= 0) {
        if (grid[row][col] == x) return true;
        else if (grid[row][col] > x) col--;
        else row++;
    }
    return false;
}
```

### B. Row-wise Binary Search

```cpp
bool searchMatrixBS(vector<vector<int>>& grid, int x) {
    for (const auto& row : grid) {
        if (binary_search(row.begin(), row.end(), x))
            return true;
    }
    return false;
}
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Best Scenario |
|---|---|---|---|
| Staircase Search | $O(N + M)$ | $O(1)$ | Square or balanced rectangular matrices ($N \approx M$) |
| Binary Search per Row | $O(N \log M)$ | $O(1)$ | Very short & wide matrix ($N \ll M$) |
| Binary Search per Column | $O(M \log N)$ | $O(1)$ | Very tall & narrow matrix ($M \ll N$) |
| Brute Force Linear Scan | $O(N \cdot M)$ | $O(1)$ | Unsorted arbitrary matrices |

---

## 7. Bugs & Pitfalls to Avoid

- **Wrong starting corner**: Starting at `(0, 0)` causes branching ambiguity; must start at `(0, M-1)` or `(N-1, 0)`.
- **Index Out of Bounds**: Using `col > 0` instead of `col >= 0` misses checking the 0-th column.
- **Empty Matrix Input**: Calling `grid[0].size()` on an empty `vector<vector<int>>` causes segfault / UB.

---

## 8. Time & Space Complexity

- **Time Complexity**: $O(N + M)$ per query — At each step, either the row index increases or the column index decreases, making at most $N + M$ steps.
- **Auxiliary Space**: $O(1)$ — Only two pointer variables (`i` and `j`) are maintained.
