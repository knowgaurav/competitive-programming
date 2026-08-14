# Sudoku Solver — Quick FAANG & Uber Interview Notes

## 1. Summary & Core Pattern

- **LeetCode**: [37. Sudoku Solver](https://leetcode.com/problems/sudoku-solver/)
- **Pattern**: Backtracking / Depth-First Search (DFS) with Constraint Validation
- **Goal**: Fill an incomplete $9 \times 9$ board so that every row, column, and $3 \times 3$ sub-grid contains digits $1-9$ without repetition.

---

## 2. FAANG & Uber Interviewer Question Variations

- 🚗 **Uber (Driver Dispatch Zone Schedule Validation)**: "Schedule driver shifts 1–9 across a $9 \times 9$ regional grid where no row zone, column route, or 3x3 dispatch hub contains duplicate driver shift assignments."
- 🏢 **Meta (Access Control Grid Provisioning)**: "Assign server roles 1–9 across a $9 \times 9$ cluster matrix where no row, column, or rack availability zone can host duplicate roles."
- 🔍 **Google (Constraint Satisfaction Scheduling)**: "Schedule 9 time slots across 9 departments such that cross-departmental and team-level conflicts are eliminated."
- 📦 **Amazon (Warehouse Location Slotting)**: "Allocate product IDs 1–9 to a grid of storage bins ensuring row, column, and block uniqueness policies."

---

## 3. Critical Edge Cases (State Out Loud First!)

- **Already solved board**: Should validate instantly without making any recursive calls or modifications.
- **Empty board (81 dots)**: Backtracking places digits starting from top-left, guaranteeing a valid solution.
- **Unsolvable / Invalid initial state**: Handled by returning `false` / backtracking when no valid digit exists.
- **Multiple valid solutions**: Problem guarantees a unique solution, but algorithm can be modified to count all or return any valid grid.
- **Sub-box indexing math**: Mention `(row / 3) * 3 + (col / 3)` calculation or precomputed range arrays.

---

## 4. Follow-up Questions (Round 2 Escalations)

- **How do you optimize validation from $\mathcal{O}(N)$ lookup to $\mathcal{O}(1)$?**
  - Use bitmasks or boolean lookup arrays for rows, columns, and $3 \times 3$ boxes: `rows[r]`, `cols[c]`, `boxes[box_idx]`.
- **How would you handle an $N^2 \times N^2$ grid (e.g., $16 \times 16$ Hexadoku or $25 \times 25$)?**
  - Standard backtracking TLEs due to combinatorial explosion. Use Knuth's Algorithm X with Dancing Links (DLX) for exact cover problem.
- **How do you select which empty cell to fill next to optimize search time?**
  - Apply the Minimum Remaining Values (MRV) heuristic: pick the empty cell with the fewest valid digit choices to prune search space earlier.

---

## 5. Common Interviewer Cross-Questions (Quick Q&A)

**Q: Why is standard backtracking acceptable for $9 \times 9$ despite worst-case exponential complexity?**
> **A:** The grid size is constant ($9 \times 9 = 81$ cells). The search space is bounded by $9^{81}$ at maximum (and far fewer in practice due to heavy pruning by rules), making it $\mathcal{O}(1)$ operations for fixed board size.

**Q: How does the bitmask optimization work for checking validity in $\mathcal{O}(1)$?**
> **A:** Keep three integer arrays of size 9: `row_mask[9]`, `col_mask[9]`, `box_mask[9]`. To check/set digit $d$, inspect `(mask >> d) & 1` and update using bitwise OR (`mask |= (1 << d)`) and XOR (`mask ^= (1 << d)`).

**Q: How can we stop early as soon as one solution is found?**
> **A:** Change helper function signature to return `bool`. When recursion returns `true`, propagate `return true` up the call stack immediately without resetting `board[r][c] = '.'`.

---

## 6. Alternative Solutions & Trade-offs

### Alternative: Bitmasking Backtracking with Early Return (`bool`)
```cpp
int row_mask[9], col_mask[9], box_mask[9];

bool solveSudokuBitmask(vector<string>& board, int r, int c) {
    if (r == 9) return true;
    if (c == 9) return solveSudokuBitmask(board, r + 1, 0);
    if (board[r][c] != '.') return solveSudokuBitmask(board, r, c + 1);

    int box_idx = (r / 3) * 3 + (c / 3);
    for (int d = 1; d <= 9; d++) {
        int mask = 1 << d;
        if (!(row_mask[r] & mask) && !(col_mask[c] & mask) && !(box_mask[box_idx] & mask)) {
            board[r][c] = '0' + d;
            row_mask[r] |= mask; col_mask[c] |= mask; box_mask[box_idx] |= mask;
            
            if (solveSudokuBitmask(board, r, c + 1)) return true;

            board[r][c] = '.';
            row_mask[r] ^= mask; col_mask[c] ^= mask; box_mask[box_idx] ^= mask;
        }
    }
    return false;
}
```

### Quick Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Pruning Efficiency |
| :--- | :--- | :--- | :--- |
| **Row-by-Row Scan (`solution.cpp`)** | $\mathcal{O}(9^M)$ ($M$ empty cells) | $\mathcal{O}(81)$ stack depth | 🟡 Basic board scan |
| **Bitmasking Backtracking** | $\mathcal{O}(9^M)$ (Faster constant) | $\mathcal{O}(81)$ stack depth | 🟢 Fast bitwise lookup |
| **MRV Heuristic Search** | $\mathcal{O}(9^M)$ (Drastically reduced branch factor) | $\mathcal{O}(81)$ stack depth | 🚀 High (Chooses tightest constraint first) |
| **Exact Cover (Dancing Links / DLX)** | $\mathcal{O}(2^M)$ bounded | $\mathcal{O}(N^2)$ matrix size | 💎 Optimal for large generalized $N$ |

---

## 7. Common Bugs & Pitfalls

- ❌ **Forgetting to Backtrack**: Overwriting `board[r][c] = '.'` after recursive call failure.
- ❌ **Sub-box Calculation Errors**: Using `(x % 3) * 3 + (y % 3)` instead of `(x / 3) * 3 + (y / 3)`.
- ❌ **Infinite Loop / Call Stack Overflow**: Not advancing column/row index correctly when cell is already filled.
- ❌ **Global State Leaks**: Global board/masks not cleared when processing multiple test cases.

---

## 8. Time & Space Complexity

- **Time Complexity**: $\mathcal{O}(9^{M})$ where $M$ is the number of empty cells ($0 \le M \le 81$). Bound is constant $\mathcal{O}(1)$ for $9 \times 9$.
- **Space Complexity**: $\mathcal{O}(M)$ recursion stack space, bounded by $\mathcal{O}(81) = \mathcal{O}(1)$ auxiliary space.
