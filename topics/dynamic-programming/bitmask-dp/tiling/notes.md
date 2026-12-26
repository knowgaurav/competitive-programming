---
type: support
title: Tiling — Notes
parent_problem: '[[topics/dynamic-programming/bitmask-dp/tiling/problem]]'
topic: dynamic_programming
---

[Tiling](problem.md) · [Study home](../../../../Study_Home.md)

Let's walk through the code step by step and see how it works using an example.

---

## Code Overview

The code uses a **dynamic programming (DP)** approach with **bitmasking** to count the number of ways to tile an \( n \times m \) grid with dominoes. Here’s what the main components are:

1. **DP Array**:
   - `dp[x][vis]` represents the number of ways to completely fill all rows before row \( x \) (using 1-based indexing for rows in the DP logic) such that the current row \( x \) has a configuration given by the bitmask `vis`.
   - In this bitmask, each bit represents whether the corresponding cell in that row is already occupied by a domino placed vertically from the previous row.
2. **dfs Function**:  
   The function `dfs(x, y, vis, nvis)` is used to process row \( x \) starting from column \( y \) given:

   - `vis`: The bitmask for row \( x \) showing which cells are already occupied.
   - `nvis`: A bitmask being built to represent the state (occupied cells) of the **next** row as a result of placing vertical dominoes.

   The function tries to place dominoes at every cell of the current row, updating the bitmask for the next row appropriately.

3. **Transition Explanation**:
   - If we have reached the end of the current row (i.e. `y >= m`), we add the ways from `dp[x][vis]` to the next row state `dp[x+1][nvis]`.
   - If the current cell at column \( y \) is already occupied (checked by `if(vis & mask)`), we simply move to the next cell by calling `dfs(x, y+1, vis, nvis)`.
   - If the current cell is free:
     - **Vertical Placement**: Place a vertical domino, which occupies the current cell in row \( x \) and the corresponding cell in the next row. In this case, update `nvis` by turning on the bit corresponding to this column.
     - **Horizontal Placement**: Place a horizontal domino covering the current cell \( y \) and the cell at \( y+1 \) (if available). For a horizontal domino, both cells in the current row are filled without affecting the next row, so `nvis` remains unchanged for these cells.
4. **Main Loop**:  
   In the `main()` function, we loop row by row:
   - Start with `dp[0][0] = 1` meaning before any row is processed, there is one way to have an “empty” starting state.
   - For each row \( i \) and for each possible configuration `j` (a bitmask of length \( m \)) for that row, we call `dfs(i, 0, j, 0)` to compute the possible placements for the entire row.
   - The final answer for a completely tiled grid is stored in `dp[n][0]`, meaning that after processing all rows, the “extra” row has no pending cells that were filled by vertical dominoes from the last row.

---

## Detailed Example: \(2 \times 2\) Grid

Let’s run through the code using \( n = 2 \) and \( m = 2 \).

### Initialization:

- `dp[0][0] = 1`  
  This means before any rows are processed, we have one valid configuration: an empty row (bitmask `00`).

### Processing the First Row (\( x = 0 \)):

- We iterate over all possible bitmasks for row 0. Here, the only state that matters is `vis = 0` (i.e. `00` in binary) because \( dp[0][0] = 1 \).

- **Call**: `dfs(0, 0, vis=0, nvis=0)`

  **At (0,0):**

  - Cell (0,0) is free (since `vis` is `00`).
  - **Vertical Domino**:
    - Place a domino vertically covering (0,0) and (1,0).
    - Update: mark the next row’s column 0 by setting bit 0 in `nvis` → `nvis` becomes `01`.
    - **Call**: `dfs(0, 1, vis=0, nvis=01)`.
  - **Horizontal Domino**:
    - Place a domino horizontally covering (0,0) and (0,1).
    - Here, both cells in row 0 get covered, but nothing is added to the next row.
    - **Call**: `dfs(0, 2, vis=0, nvis=0)`.

---

#### Exploring the Vertical Domino Path:

- **Call**: `dfs(0, 1, vis=0, nvis=01)`

  **At (0,1):**

  - Cell (0,1) is free.
  - Only option here is vertical placement (horizontal is not possible since there is no column 2):
    - Place a vertical domino covering (0,1) and (1,1).
    - Update: set bit 1 in `nvis`: from `01` it becomes `11` (in binary).
    - **Call**: `dfs(0, 2, vis=0, nvis=11)`.

- **At (0,2)** (end of row, since \( y = m \)):
  - The call returns and updates:
    - `dp[1][nvis] += dp[0][vis]` i.e. `dp[1][11] += dp[0][0]`.
  - Since `dp[0][0]` was 1, we have `dp[1][11] = 1`.

---

#### Exploring the Horizontal Domino Path:

- **Call**: `dfs(0, 2, vis=0, nvis=0)`  
  Since \( y \ge m \), we update:
  - `dp[1][0] += dp[0][0]`
  - So, `dp[1][0] = 1`.

### After Row 0:

We have:

- `dp[1][0] = 1` (first row filled by a horizontal domino)
- `dp[1][11] = 1` (first row filled by two vertical dominoes)

---

### Processing the Second Row (\( x = 1 \)):

Now, we process each possible state for row 1.

#### For \( vis = 0 \) (bitmask `00`):

- **Call**: `dfs(1, 0, vis=0, nvis=0)`

  **At (1,0):**

  - Cell (1,0) is free.
  - **Vertical Domino**:
    - Even though we are on the last row, we still “simulate” a vertical placement which would affect a hypothetical next row (this state must be 0 at the end).
    - Place vertical domino covering (1,0) (and a cell in the next row). Update: `nvis` becomes `01`.
    - **Call**: `dfs(1, 1, vis=0, nvis=01)`.
  - **Horizontal Domino**:
    - Place horizontal domino covering (1,0) and (1,1).
    - **Call**: `dfs(1, 2, vis=0, nvis=0)`.

- **Vertical Domino Path for Row 1**:

  - **Call**: `dfs(1, 1, vis=0, nvis=01)`

    **At (1,1):**

    - Cell (1,1) is free.
    - Only option: vertical domino covering (1,1) updating `nvis`: from `01` to `11`.
    - **Call**: `dfs(1, 2, vis=0, nvis=11)`.

  - **At (1,2)**: End of row \( \rightarrow dp[2][nvis] += dp[1][0] \).
    - This gives: `dp[2][11] += 1`.

- **Horizontal Domino Path for Row 1**:
  - **Call**: `dfs(1, 2, vis=0, nvis=0)` → End of row.
    - Update: `dp[2][0] += 1`.

#### For \( vis = 11 \) (bitmask `11`):

- **Call**: `dfs(1, 0, vis=11, nvis=0)`

  Here, both cells in row 1 are already filled from the previous vertical placements.

  - At \( y = 0 \): cell is occupied → move to next cell.
  - At \( y = 1 \): cell is occupied → move to next cell.
  - When \( y \ge m \), update: `dp[2][0] += dp[1][11]` i.e. `dp[2][0] += 1`.

### Final DP Array:

- We are interested in `dp[n][0]` where \( n = 2 \).
- We get:

  - From the horizontal domino path of \( vis = 0 \) branch: `dp[2][0] = 1`
  - From the \( vis = 11 \) branch: `dp[2][0] = 1` (additional)

  Thus, the total count is **2** ways to tile a \(2 \times 2\) grid.

---

## Summary of How It Works

1. **Initialization**:  
   We start with an empty row (state `0`) having one way.

2. **Row Processing with DFS**:  
   For each row, the `dfs` function explores every column:

   - It checks if a cell is already occupied.
   - If not, it tries both vertical and horizontal domino placements.
   - For vertical placements, it updates the next row's bitmask (`nvis`).
   - When a row is fully processed, it transfers the computed state to the DP for the next row.

3. **Final Answer**:  
   The answer is `dp[n][0]` which represents that after processing all rows, the “hypothetical next row” is completely empty (meaning all domino placements have been accounted for).

This method efficiently counts tilings by reducing the state space to \(2^m\) per row and ensuring transitions are only made on valid domino placements, though it requires careful handling of the bitmask transitions.

---

This is the detailed explanation of how the code works using a \(2 \times 2\) grid as an example.

The double loop iterates over each row and every possible configuration (state) of that row. Here's the breakdown:

- **Outer loop (`for (int i = 0; i < n; ++i)`)**:  
  This loop processes each row one by one. The DP array is structured such that after processing row \(i\), the next row \(i+1\) will have been updated with all possible configurations that can result from valid domino placements in row \(i\).

- **Inner loop (`for (int j = 0; j < (1<<m); ++j)`)**:  
  For each row \(i\), the inner loop iterates over every possible bitmask \(j\) of length \(m\) (i.e., \(2^m\) possible states).

  - Each bitmask represents a configuration of filled cells in the current row.
  - For example, in a row with \(m=3\) columns, the bitmask `101` means cells 0 and 2 are filled while cell 1 is empty.

- **Calling `dfs(i, 0, j, 0)`**:  
  For each row \(i\) and each configuration \(j\) of that row, the `dfs` function is called to process the row starting at column 0 with:

  - `vis = j`: The current row's filled state.
  - `nvis = 0`: Initially, the next row has no cells marked as occupied by vertical placements from the current row.

  The `dfs` function then explores all valid domino placements for the row, updating the DP array for the next row (\(i+1\)).

### Why This Approach?

- **Comprehensive State Transition**:  
  The inner loop ensures that every possible configuration of the current row is considered. Even if some configurations might have a zero count, the algorithm still goes through all \(2^m\) states to correctly propagate the count from row \(i\) to row \(i+1\).

- **Building the DP Table**:  
  The DP array \(dp[i][vis]\) holds the number of ways to fill up to row \(i\) with the current row having configuration `vis`. By iterating over every possible state `j` for row \(i\), and running the DFS to generate all possible next states for row \(i+1\), we are systematically building our solution.

- **Correct Domino Placements**:  
  The DFS function explores how to place dominoes in the current row based on the current configuration (`vis`) and constructs the next row's configuration (`nvis`). This way, every valid tiling arrangement is counted by updating the DP for the next row.

In summary, the loops ensure that for every row and every configuration of that row, we explore all valid domino placements and correctly update the DP table. This process eventually gives us the total number of tilings when we reach the last row with no pending vertical dominoes (i.e., \(dp[n][0]\)).
