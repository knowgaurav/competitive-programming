---
title: "Count Valid Grid Paths — backtracking with geometric pruning"
aliases:
  - "Count Valid Grid Paths — visual walkthrough"
  - "Grid Paths 7x7 — backtracking and wall splits"
type: approach
topic: recursion
patterns:
  - backtracking
  - pruning
tags:
  - dsa/type/approach
  - dsa/topic/recursion
  - dsa/pattern/backtracking
  - dsa/pattern/pruning
parent_problem: "[[Recursion/count_valid_grid_paths/problem]]"
approach: backtracking
note_read_min: 18
focus_recall_min: 5
estimate_basis: "Five concrete board/recursion traces, mutation ownership, the split proof, and exponential search bounds"
---

# Count Valid Grid Paths — let's walk the board together

[Study home](../../Study_Home.md) · [Recursion roadmap](../../Topics/Recursion.md) · [Problem and interview Q&A](./problem.md) · [Backtracking pattern](../../Patterns/backtracking.md)

**Read and trace:** about 18 minutes. **Optional focused recall:** 5 minutes. The [canonical problem](./problem.md) owns your full learning budget and review progress.

**Approach:** recursive backtracking with geometric pruning. **Source:** `helper`, `check_current`, `is_valid`, and `is_blocked` in [the complete, unchanged implementation](./solution.cpp). This is the only implemented approach, so there are no sibling guides. **Difficulty:** hard reasoning around an introductory CSES task. **Interview practice:** Uber, Meta, Google, and Amazon; these are practice contexts, not claims that the companies use this exact question.

| Approach | Time | Auxiliary space | Main trade-off |
| --- | --- | --- | --- |
| Implemented backtracking | O(T), where T is the number of helper calls; a loose worst-case bound is O(3^K) | O(K + 49), excluding the input string | Reuses one board and cuts branches proven impossible; still exponential |
| Possible full-state memoization, not implemented | Potentially enormous visited-set state space | Potentially enormous cache | Position and move count alone cannot identify a state |

Here K = 48 moves. The exact program has a fixed 7×7 board, up to 49 simultaneously active `helper` frames, and no memoization. Its variable `N` is the input string length, not a board dimension.

The [official CSES statement](https://cses.fi/problemset/task/1625/) specifies the 48-character pattern and gives 201 for its sample. It also reports 88,418 routes when every move is unconstrained. Those are answer checks, not recursive-call counts or runtime guarantees.

## 1. The first mental leap: count routes, not directions

Let's break this down together. Imagine laying a ribbon across a tiled floor. Each move adds a neighboring tile; touching an old tile would cross your own ribbon. You want to cover all 49 tiles and finish at the bottom-left tile.

The start is already the first tile, before any move happens. So **48 moves touch 49 distinct cells**. That one observation makes the success condition pleasantly small: never revisit a cell, make exactly 48 moves, and finish at `(6,0)`.

![A complete 7x7 route with arrival steps 0 through 48, its direction pattern, and one successful completion](./assets/backtracking_diagram1_complete_route.svg)

Read the picture from the blue cell numbered **0**. The numbers inside this board are **arrival steps**, not the values of the visited matrix.

1. Move down column 0 until step 5 at `(5,0)`.
2. Move right to `(5,1)` at step 6, then climb column 1 to step 11.
3. Weave through columns 2–5 using rows 0–5. Keeping the bottom row untouched gives the ribbon a final exit.
4. Descend column 6 to `(6,6)` at step 42. The last six left moves finish at `(6,0)` at step 48.

The pattern strip shows `S[0]` through `S[6]`, then skips to `S[42]` through `S[47]`. Notice the offset: **`S[steps]` chooses the move leaving the cell at that step**. `S[5] = 'R'` takes us from arrival step 5 to arrival step 6.

If the input specifies every direction in this pictured route, its answer is 1. A wildcard changes how many choices we must explore; it does not change the endpoint or visit-once rules.

**Copyable pictured route:** `DDDDDRUUUUURDDDDDRUUUUURDDDDDRUUUUURDDDDDDLLLLLL` (48 characters; expected count 1).

## 2. Two things must come back: the tile and the wildcard

Think of each recursive call as borrowing a shared whiteboard. It may draw its own marks, but it must erase them before handing the whiteboard back.

Here is the exact ownership rule for this implementation:

**On entry to `helper(r,c,steps)`, the `steps` ancestor cells are marked, and the current cell is still unmarked.** The caller already checked that the current cell was valid. If the call survives its guards, it marks the current cell, explores children, and unmarks that cell before returning.

![Four snapshots of the R-question-mark-L prefix: entry, a blocked R branch, restored parent state, and the D sibling](./assets/backtracking_diagram2_restore_siblings.svg)

This picture crops the top-left two rows and three columns of the same 7×7 board. Cropping adds no walls; the board continues outside the picture. Here the cell numbers are the actual **`grid` bits**: 1 is marked and 0 is unmarked. Orange locates the current call; its printed bit tells you whether that snapshot is before or after marking.

Use the input prefix **`R?L`**, followed by any allowed suffix, and follow the four snapshots clockwise:

1. **Enter `(0,1,1)`.** The start `(0,0)` is already marked. `(0,1)` is still 0 and `S[1]` is `?`. The parent marks `(0,1)` before choosing a move.
2. **Try R first.** Your direction arrays iterate R, D, L, U. The parent sets `S[1] = 'R'` and enters `(0,2,2)`. That child survives the guards and marks `(0,2)`. Its forced next character is `S[2] = 'L'`, which points into marked `(0,1)`. No recursive child is called, so its total stays 0.
3. **Return to the parent.** The child clears `(0,2)`. The parent restores `S[1] = '?'`. The parent itself is still active, so `(0,1)` must remain marked. These are two separate restorations owned by two separate frames.
4. **Try D next.** The parent sets `S[1] = 'D'` and enters `(1,1,2)`. That child is still unmarked at entry. Its forced L points toward `(1,0)`, which is available. The failed R branch has left no stray marks.

When the D child eventually returns, the parent restores `S[1]` again. Only after all of its own children finish does the parent clear `(0,1)`.

**Why don't the early-return guards unmark a cell?** They run before this call marks anything. A destination return, step-limit return, or split return has no local drawing to erase. Its caller still performs the caller's own cleanup.

Forgetting `S[steps] = '?'` corrupts the original input pattern seen by later traversal. Forgetting `grid[r][c] = 0` leaves an explored route drawn on the board and blocks legitimate siblings.

## 3. The wall split: both doors are open, but you cannot use both

The most revealing trap is not a cell with no exit. It is a cell with **two open exits that lead into separated regions**.

![The RRRDDDDDD prefix reaches (6,3) and would seal a vertical barrier, separating 18 and 21 unvisited cells](./assets/backtracking_diagram3_wall_split.svg)

Trace **`RRRDDDDDD`** from `(0,0)`. It reaches `(6,3)` after 9 moves. The left board shows the actual helper-entry state: the nine ancestor cells are 1, and the orange current cell is still 0.

Check its four neighbors using the actual `is_blocked` helper:

| Neighbor | Concrete cell | Why it is blocked or open |
| --- | --- | --- |
| Up | `(5,3)` | Marked ancestor: blocked |
| Down | `(7,3)` | Outside the board: blocked |
| Left | `(6,2)` | Unmarked: open |
| Right | `(6,4)` | Unmarked: open |

Now look at the right board. It is a **hypothetical illustration**, not another state executed by the program. Occupying `(6,3)` would finish the wall from top to bottom. There would be 18 unvisited cells on its left and 21 on its right.

Choose left and the right-hand region becomes unreachable. Choose right and the left-hand region becomes unreachable. You cannot return through `(6,3)` after leaving it, because that would reuse a tile. The wall cannot be crossed or circled around outside the grid.

That is why `check_current` returns true immediately. The real call contributes 0 **before marking the current cell or trying either door**.

The other condition is the same picture rotated: left and right blocked, up and down open. A visited trail can act as a wall just as a board edge can. The argument relies on this problem's planar grid and a connected, non-self-intersecting path from the boundary. For arbitrary graphs, two blocked neighbors alone would not prove a global split.

**Passing this check is not a promise of success.** It only rules out these two fatal local configurations. A surviving branch can still hit a fixed-direction conflict or leave a different dead end later.

An interview analogy: imagine planning a robot's once-only inspection through warehouse tiles. Before committing a turn, notice whether your inspected trail seals unfinished work behind you. This is a teaching scenario, not a report about an Amazon production system.

## 4. Why the tree works, and why a tiny cache does not

![The first two wildcard levels reach (1,1,2) through different visited histories, beside a single live recursion stack](./assets/backtracking_diagram4_history_tree.svg)

The tree follows an input starting with two wildcards. Both **R then D** and **D then R** reach `(1,1)` after two moves, but compare their boards:

- R then D has already used `(0,1)`, so moving U is blocked and moving L remains possible.
- D then R has already used `(1,0)`, so moving L is blocked and moving U remains possible.

The orange endpoint is 0 in both helper-entry snapshots. The difference lives in the purple ancestor cells. A cache keyed only by `(r,c,steps)` would merge states with different legal continuations.

For this forward-only pattern, the future suffix of `S` is restored to the original suffix at each entry. Earlier chosen characters are never consulted again. Thus a legitimate full-state cache would need the position and the visited set; the move count can be derived from the visited-set size with this entry convention. A 49-cell mask has up to `2^49` possible subsets before considering endpoint states. Many subsets are unreachable, but a dense cache is still far too large to be an attractive default here. This program keeps no such cache.

### The five-second correctness argument

Each call counts all legal completions of its own prefix. A fixed character allows one candidate, and a wildcard allows each valid direction exactly once. Different first moves create disjoint sets of complete direction strings, so summing child counts neither misses nor double-counts a route. Cleanup restores the shared state for each sibling.

The guards discard only impossible completions: revisiting or leaving the board is forbidden; arriving early cannot end a 48-move route and cannot be revisited later; sealing two unfinished regions makes full coverage impossible. At step 48, a distinct-cell route has covered all 49 cells, so it contributes 1 exactly when its endpoint is `(6,0)`.

### Read the cost from the branches and the stack

Let T be the total number of helper calls for the particular input. Each call performs constant work: a few guards, neighbor checks, and at most four loop iterations. Its total search work is **O(T)**.

After the first move, the previous cell is always marked. That leaves at most three available directions. A loose upper bound is therefore **O(3^K)** for K moves; the corner start actually has at most two children. Fixed directions, boundaries, early arrival, and splits shrink the tree. They do **not** establish a polynomial bound or a universal speedup percentage.

The purple stack draws steps 0, 1, 2, skips the middle, and ends at 48. This represents **49 simultaneously active helper calls** at the deepest successful route. We retain one shared 49-cell board, constant local state per call, and no board or string copies per child. Auxiliary space is **O(K + 49)**, excluding the input string. For a generalized n×n board with K = n²−1, that becomes O(n²); the existing code is hardcoded for 7×7 and 48 moves.

## 5. Finish at the right time

![A six-move downward route reaches the destination with 42 cells untouched, while the complete 48-move route visits all 49 cells](./assets/backtracking_diagram5_interview_flashcard.svg)

Let's check the two routes' clocks. The left route takes six D moves and reaches `(6,0)` at step 6. It has touched 7 cells, leaving 42 untouched. Its contribution is 0. Leaving the destination and returning later would reuse it.

The right route reaches the same cell at step 48 and has touched all 49 cells. Its contribution is 1. Here the board numbers are arrival steps again, as in the first diagram.

At this successful call's entry, the visited matrix actually contains **48 marked ancestors**, and the destination is still 0. The conceptual route nevertheless includes 49 cells, because the current call has arrived at the final cell. The base case returns before marking it. Keep that distinction in mind when inspecting `grid` in a debugger.

The current code checks the early destination, then the 48-step base case, then the split. That ordering also keeps `S[48]` from ever being accessed. No call beyond step 48 is created.

### 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Steps 0–48 across 49 tiles | Start already counts | “48 distinct moves plus the start cover every cell.” |
| 2 | R child erased before D child | Borrow and return the whiteboard | “Each frame clears its tile; each wildcard choice restores its character.” |
| 3 | 18 tiles separated from 21 | Two open doors can still be fatal | “Opposite blocked neighbors and two perpendicular openings seal a split.” |
| 4 | Two `(1,1,2)` nodes with different boards | History determines exits | “Position-only memoization loses which cells were used.” |
| 5 | Destination clocks 6 and 48 | Endpoint plus exact timing | “Early arrival returns zero; exact completion returns one.” |

### Traps to say out loud

- **Indexing:** `S[steps]` is the next move, while the current cell's arrival number is `steps`.
- **Mutation:** a parent's tile stays marked while every child is explored. A child's cleanup must not erase the parent.
- **Walls:** out-of-bounds and visited both mean blocked; the two split orientations are equally necessary.
- **Symmetry:** reflecting across the main diagonal takes the required endpoint `(6,0)` to `(0,6)`. Do not count only first-R paths and double them.
- **Input contract:** `solve()` assumes exactly 48 characters drawn from U, D, L, R, and ?. Its final `else` treats a forced non-R/L/U character as D; it does not validate malformed input.
- **Alternative optimization:** a 49-cell board fits in one 64-bit mask, but the recursion stack remains. A padded 9×9 board has 81 positions and needs a different representation.

## Source implementation and a focused practice pass

Use [the complete source implementation](./solution.cpp). The diagrams document its actual in-place wildcard mutation and guard ordering. The cleaner alternative listing in [the interview notes](./problem.md) expresses the same search without changing `S`; it is an illustration, not another implementation in `solution.cpp`.

For a five-minute recall pass, cover the explanations and follow the arrows. Explain why snapshot 3 still has the parent's tile marked, why `(6,3,9)` contributes zero, and why the two `(1,1,2)` states cannot share a position-only cache entry. Then describe the endpoint rule and the exponential bound without quoting an unmeasured runtime.

When you later re-solve, check the pictured fixed route gives 1, an input starting with six D moves gives 0, and the [official sample](https://cses.fi/problemset/task/1625/) gives 201. The all-wildcard answer is 88,418. These are proposed checks for your practice pass; generating this guide does not record a completed review or a C++ execution.
