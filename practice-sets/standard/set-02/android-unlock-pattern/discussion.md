---
type: support
title: Android Unlock Pattern — Discussion
parent_problem: '[[practice-sets/standard/set-02/android-unlock-pattern/problem]]'
topic: recursion
---

# Android Unlock Pattern

[Android Unlock Pattern](problem.md) · [Study home](../../../../Study_Home.md)

**Pattern:** Backtracking (DFS over permutations with a validity guard)
**Difficulty:** Medium
**Equivalent:** LeetCode 351 — Android Unlock Patterns
**Limits:** 1 sec / 256 MB

---

## Problem Statement

The Android unlock pattern is a 3×3 grid of cells. Drawing a specific pattern connecting a
specific sequence of cells in order unlocks the phone.

Given a number `n`, find the number of unlock patterns connecting **exactly** `n` cells.

**Rules of a valid pattern:**

1. Each pattern must connect exactly `n` cells.
2. All the cells must be distinct.
3. If the line connecting two consecutive cells passes through any other cell, that other cell
   must have **previously** been selected. No jumps over a non-selected cell.
4. The order of cells used matters.

---

## Attempt 1 — Why it was Wrong Answer

```cpp
int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

vector<vector<int>> visited(3, vector<int>(3, 0));

bool is_valid(int x, int y){
    return x>=0 && x<3 && y>=0 && y<3 && !visited[x][y];
}

int helper(int x, int y, int steps){
    if(steps == 0) return 1;
    int res = 0;
    for(int k=0; k<8; k++){
        int new_x = x + dx[k], new_y = y + dy[k];
        if(is_valid(new_x, new_y))
            res += helper(new_x, new_y, steps-1);
    }
    return res;
}
```

### Bug 1 — `visited` is never actually marked

`is_valid` checks `!visited[x][y]`, but nothing ever writes `visited[x][y] = 1`. The array stays
all-zero forever, so rule 2 (all cells distinct) is never enforced. Backtracking needs the
mark-before / unmark-after sandwich.

### Bug 2 — the move model is wrong (the big one)

`dx[]` / `dy[]` only reach the **8 neighbouring cells**. But an unlock pattern is not a king's
walk — you can swipe from **any cell to any other cell**. `1 → 6` is legal (knight-shaped), so is
`1 → 9`. This code can never produce either, so it massively undercounts.

The transition is not "loop over 8 directions" — it is "loop over all 9 cells, skip the visited ones".

### Bug 3 — rule 3 (the skip rule) is not implemented at all

Nothing checks whether the swipe drags over an intermediate cell.

---

## "Where does the statement say you can move to any cell?"

Nowhere explicitly — and that is the point. The statement lists the **only** restrictions under
"Rules of a valid pattern", and adjacency is not among them. Anything not forbidden is allowed.

The strongest evidence is **rule 3 itself**:

> If the line connecting two consecutive cells in the pattern passes through any other cells, the
> other cells must have previously been selected.

If moves were restricted to the 8 neighbours, that line could **never** pass through another cell —
a king-step always lands on a directly touching cell with nothing in between. Rule 3 would be dead
text describing an impossible situation. The rule only has meaning because long swipes like
`1 → 3`, `1 → 7`, `1 → 9`, `3 → 7` exist. So the statement implicitly tells you arbitrary
cell-to-cell moves are legal, then carves out the one case needing care.

It also matches the real device: on an actual Android lock screen you can drag from `1` straight
to `6` in one stroke.

---

## What the Skip Rule Actually Means

### The grid and its coordinates

```
1 2 3        (0,0) (0,1) (0,2)
4 5 6   =>   (1,0) (1,1) (1,2)
7 8 9        (2,0) (2,1) (2,2)
```

### The rule in plain words

When you swipe from cell `a` to cell `b`, draw the straight line segment between their centres.
If that segment passes exactly through the centre of a third cell `m`, your finger physically drags
over `m`. That is only allowed if `m` is **already part of the pattern so far**. Otherwise the
swipe would silently pick up `m`, which is illegal.

Key word: **previously**. `m` must appear *earlier* in the sequence, not later.

### Example: `1 → 3`

The segment from `1` to `3` runs along the top row and passes through `2`.

| Pattern | Reasoning | Verdict |
|---------|-----------|---------|
| `1 → 3 → 2` | at the `1 → 3` move, selected = `{1}`; `2` not there yet | **illegal** |
| `2 → 1 → 3` | at the `1 → 3` move, selected = `{2, 1}`; `2` is present | **legal** |

Passing over `2` a second time does **not** re-add it or count toward `n`. `2 → 1 → 3` uses
exactly 3 cells.

### Complete list of blocked pairs (only 8, both directions)

| Move | Must already have |
|------|-------------------|
| 1 ↔ 3 | 2 |
| 4 ↔ 6 | 5 |
| 7 ↔ 9 | 8 |
| 1 ↔ 7 | 4 |
| 2 ↔ 8 | 5 |
| 3 ↔ 9 | 6 |
| 1 ↔ 9 | 5 |
| 3 ↔ 7 | 5 |

Every other move — `1→2`, `1→5`, `1→6`, `1→8`, `2→7`, `4→9`, … — has nothing in between and is
always allowed.

---

## Attempt 2 — Still Wrong Answer

```cpp
int helper(int curr, int steps){
    if(steps == 0) return 1;
    visited[curr] = 1;
    int res = 0;
    for(int next=0; next<9; next++){
        if(curr != next){
            if(!visited[next]){
                res += helper(curr, steps-1);
            }else if(!skipped[next]){
                skipped[next] = 1;
                res += helper(curr, steps-1);
                skipped[next] = 0;
            }
        }
    }
    visited[curr] = 0;
    return res;
}
```

### Bug 1 — it never actually moves

`helper(curr, steps-1)` passes `curr`, not `next`. Every recursive call stays on the **same** cell;
the DFS just decrements `steps` while sitting still. Must be `helper(next, steps-1)`.

### Bug 2 — the `skipped` array is a wrong idea

If `visited[next]` is true, that cell is already in the pattern and rule 2 forbids landing on it
again. There is no second chance. This `else if` branch lets you re-select used cells, which
massively overcounts.

Two different things got conflated:

- **landing on** a cell → must be **unvisited**
- **passing over** a cell mid-swipe → must be **visited**

`skipped` applied the "pass over" idea to the destination, which is backwards.

### Bug 3 — the skip rule is still missing

Nothing checks the midpoint between `curr` and `next`.

---

## Correct Solution (C++14)

```cpp
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

int N;
vector<int> visited(9);
int mid[9][9];

void precompute() {
    for (int a = 0; a < 9; a++)
        for (int b = 0; b < 9; b++) {
            int x1 = a / 3, y1 = a % 3, x2 = b / 3, y2 = b % 3;
            // a lattice cell sits between a and b only when both sums are even
            if ((x1 + x2) % 2 == 0 && (y1 + y2) % 2 == 0)
                mid[a][b] = ((x1 + x2) / 2) * 3 + (y1 + y2) / 2;
            else
                mid[a][b] = -1;
        }
}

int helper(int curr, int steps) {
    if (steps == 0) return 1;

    visited[curr] = 1;
    int res = 0;

    for (int next = 0; next < 9; next++) {
        if (next == curr || visited[next]) continue;
        int m = mid[curr][next];
        if (m != -1 && !visited[m]) continue;   // would drag over an unselected cell
        res += helper(next, steps - 1);
    }

    visited[curr] = 0;
    return res;
}

void solve() {
    cin >> N;
    int res = 0;
    for (int curr = 0; curr < 9; curr++)
        res += helper(curr, N - 1);
    cout << res << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    precompute();               // easy to forget — the table must be built first
    solve();
    return 0;
}
```

---

## Walkthrough of `precompute()`

### Step 1 — turn a cell index into (row, col)

Cells are numbered `0..8` in reading order:

```
index:      0 1 2        (row,col):  (0,0) (0,1) (0,2)
            3 4 5                    (1,0) (1,1) (1,2)
            6 7 8                    (2,0) (2,1) (2,2)
```

So `row = a / 3` and `col = a % 3`. Check `a = 5`: `5/3 = 1`, `5%3 = 2` → `(1,2)`, the right cell
of the middle row. Correct.

### Step 2 — where is the geometric midpoint?

Treat each cell as a point at its centre. The midpoint of the segment from `(x1,y1)` to `(x2,y2)` is

```
( (x1+x2)/2 , (y1+y2)/2 )
```

Two possibilities:

- midpoint lands **exactly on another cell's centre** → the swipe passes over that cell
- midpoint lands **between** cells → nothing is dragged over

### Step 3 — the parity test decides which case

A cell centre only exists at *integer* coordinates, so the midpoint is a real cell **iff** both
sums are even.

| Move | coords | `x1+x2` | `y1+y2` | verdict |
|---|---|---|---|---|
| `0 → 2` (cell 1→3) | (0,0)→(0,2) | 0 even | 2 even | midpoint `(0,1)` = cell `2` |
| `0 → 8` (cell 1→9) | (0,0)→(2,2) | 2 even | 2 even | midpoint `(1,1)` = cell `5` |
| `0 → 5` (cell 1→6) | (0,0)→(1,2) | 1 odd  | 2 even | no cell in between |
| `0 → 4` (cell 1→5) | (0,0)→(1,1) | 1 odd  | 1 odd  | no cell in between |

**Why "both even" works:** on a 3×3 grid an even difference can only be `0` or `±2`. A difference
of `0` means same row/column; `±2` means the far side — in both cases a cell sits squarely in the
middle. Any odd difference (`±1`) means the cells are neighbours on that axis, so the line slips
past the corners without touching a centre.

### Step 4 — convert the midpoint back to an index

`index = row * 3 + col`, the inverse of step 1. For `0 → 8`:
`((0+2)/2)*3 + ((0+2)/2) = 1*3 + 1 = 4`, which is cell `5` (the centre). Correct.

### Step 5 — the sentinel

`-1` can never be a valid cell index, so it cleanly means *"nothing in between, always allowed."*
The DFS reads it as `if (m != -1 && !visited[m]) continue;`.

### What the table ends up containing

Out of 81 pairs, only these 16 entries (8 unordered pairs × 2 directions) are non-`-1` with `a != b`:

`0↔2`→`1`, `3↔5`→`4`, `6↔8`→`7`, `0↔6`→`3`, `1↔7`→`4`, `2↔8`→`5`, `0↔8`→`4`, `2↔6`→`4`

In 1-based numbers that is exactly the blocked-pair table above.

One harmless quirk: when `a == b` the formula yields `mid[a][a] = a` (a cell is its own midpoint).
It is never read, because the DFS skips `next == curr` before touching the table.

**Why precompute:** the table is 81 fixed values that never change, so the inner-loop check becomes
a single array read instead of arithmetic repeated across hundreds of thousands of recursive calls.

---

## Dry Run — `n = 2`

- From a **corner**, say `1`: blocked to `3`, `7`, `9` (midpoints `2`, `4`, `5` unvisited).
  Legal: `2, 4, 5, 6, 8` → **5**. Four corners → `20`.
- From an **edge**, say `2`: only `8` is blocked (midpoint `5`).
  Legal: `1, 3, 4, 5, 6, 7, 9` → **7**. Four edges → `28`.
- From the **centre** `5`: nothing is ever in the way → **8**.

Total `20 + 28 + 8 = 56`

## Reference Values

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| count | 9 | 56 | 320 | 1624 | 7152 | 26016 | 72912 | 140704 | 140704 |

Sum over `n = 1..9` = `389112`.

---

## Complexity

- **Time:** worst case `O(9!)` ≈ 362k leaf paths — trivially fast within 1 sec.
- **Space:** `O(9)` recursion depth plus a constant 9×9 `mid` table.

## Optimisation (optional)

By symmetry the answer starting from cell `1` equals that from `3`, `7`, `9`; and from `2` equals
`4`, `6`, `8`. So only three DFS runs are needed — a corner, an edge, and the centre — weighted
×4, ×4, ×1. Roughly a 3× speedup, not required here.

## Edge Cases

- `n = 1` → answer `9` (`helper(curr, 0)` returns `1` for each of the 9 starts).
- `n > 9` → answer `0` (impossible; the DFS naturally returns 0 since cells run out).
- Counts fit comfortably in 32-bit, but `long long` is harmless.
- Remember to reset `visited[curr] = 0` on the way out, or later branches see stale marks.

## Follow-up Problems

- LeetCode 351 — Android Unlock Patterns (identical)
- LeetCode 46 / 47 — Permutations I & II (pure backtracking base)
- LeetCode 52 — N-Queens II (counting via backtracking with a validity guard)
- LeetCode 79 — Word Search (grid DFS with visited marking)
- LeetCode 980 — Unique Paths III (count all Hamiltonian-style grid paths)
