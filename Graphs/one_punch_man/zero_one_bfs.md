---
title: "One Punch Man — 0-1 BFS and punch geometry"
aliases:
  - "One Punch Man — deque visual walkthrough"
  - "Stronger Takahashi — 0-1 BFS revision guide"
type: approach
topic: graphs
patterns:
  - zero_one_bfs
  - shortest_paths
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/zero_one_bfs
  - dsa/pattern/shortest_paths
parent_problem: "[[Graphs/one_punch_man/problem]]"
approach: zero_one_bfs
note_read_min: 18
focus_recall_min: 6
estimate_basis: "Trace five grid and deque diagrams, derive the 20 useful punch offsets, separate discovery from finalization, and explain the immutable-grid reduction"
---

# One Punch Man — 0-1 BFS and punch geometry

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [0-1 BFS pattern](../../Patterns/zero_one_bfs.md)

**Read and trace:** about 18 minutes, included in the parent problem's learning budget. **Focused recall:** about 6 minutes. Personal review status and dates stay on the parent.

**Pattern:** a grid shortest path with weights zero and one. **Difficulty:** intermediate graph practice, a mentor estimate. **Practice company framing:** Uber, Meta, Google, Amazon; these are teaching analogies, not claims about their systems or actual interviews.

**Implemented approach:** `solve()` builds `dist`, `done`, and `dq`; `is_valid(x,y)` checks boundaries. Time **O(N*M)**; auxiliary space **O(N*M)**. The authoritative complete program is [solution.cpp](./solution.cpp). This folder has one implemented approach and no sibling guides. The early-return function in the parent's alternatives section is a suggested variant; the saved program processes the full deque.

The official problem uses grids of at least `2×2`, at most `500×500`, with open start and goal cells. One punch clears the walls in a chosen `2×2` square; that square can already contain open cells. [AtCoder statement](https://atcoder.jp/contests/abc213/tasks/abc213_e).

## 1. The mental leap: count punches, not footsteps

Let's break this down together. A long walk through open roads is free in the objective. A single punch costs one, even if it lets you cross several blocked cells. So “fewest moves” and “fewest punches” are different questions.

Think of free corridors connected by paid doors. We want to finish every free continuation at the current punch count before committing to the next paid layer.

### See exactly where one punch can take you

![A five-by-five neighborhood excludes four outer corners; a concrete two-by-two cleared square lets a traveler go from row two column two to row one column four](./assets/zero_one_bfs_diagram1_punch_footprint.svg)

The left grid is centered at **`(2,2)`**. Its numeric row and column labels are absolute coordinates for this small example. Purple `1` cells are candidate one-punch destinations. The orange `0` is the current cell; red crosses mark the four excluded offsets `(±2,±2)`.

There are 21 allowed offsets **including the center**, hence 20 other candidate cells. The center is included by the code's loops but can never improve itself: `dist[x][y]+1 < dist[x][y]` is false.

On the right, the orange border encloses rows `1..2`, columns `3..4`. From `(2,2)`, enter the cleared square at `(2,3)`, walk to `(1,3)`, then to `(1,4)`. One punch paid for the square; the three physical steps add no punch cost. This explains the offset **`(-1,+2)`** without treating a punch as a literal teleport.

In a useful punch, choose a cleared square adjoining the current position. Its cells fit within row and column offsets `-2..2`, but a single such square cannot cover an outer corner `(±2,±2)` while also being orthogonally accessible from the current cell. The saved guard excludes exactly those four corners. The official reduction delays punches until needed and replaces them with these one-cost transitions. [AtCoder editorial](https://atcoder.jp/contests/abc213/editorial/2409).

This footprint is a set of **direct graph edges**, not every cell reachable after a punch followed by arbitrary free walking. Open corridors may lead much farther. An excluded corner can therefore still become reachable with one punch through another landing and free steps; the corner simply gets no direct one-punch edge from this position.

### Why the program keeps `town` unchanged

The right-hand drawing is a physical witness. The program does not change any `#` to `.`. It charges one for a transition to a cell inside a possible cleared square, regardless of that cell's original character.

You can think of an optimal journey as a chain of free regions and cleared squares: when using a square, take the exit that matters for the rest of the journey. The macro-edge records entry plus traversal to that exit. A later open destination still permits a free step. There is no need to simulate every previously cleared wall configuration for this minimum-punch objective.

In particular, the walk loop checks the **destination** character only. A current coordinate whose original `town` character is `#` may have been reached by a paid transition and can then step freely onto an adjacent original `.`.

## 2. Follow a real deque update, including the duplicate

Use a **2×3 all-open town** to see why first discovery is not final. This is deliberately a different tiny example from the local footprint drawing.

![On an all-open two-by-three grid, the source temporarily gives three cells cost one; a free step lowers the middle bottom cell to zero and inserts another copy at the deque front](./assets/zero_one_bfs_diagram2_deque_improvement.svg)

The left arrays are `dist`, with row and column indices. Deque cells on the right store **coordinates only**, matching `deque<pair<int,int>>`. The numbers underneath show **cost when inserted**, for our trace; they are not stored queue fields. Both copies of a coordinate read the same current distance from `dist`.

### ① After expanding `(0,0)`

The first four direction entries are right, down, left, up. The walk loop pushes `(0,1)` to the front, then `(1,0)` to the front. The second push is now first in the deque.

The punch loop runs `di` in ascending order, then `dj` in ascending order. Three still-undiscovered cells receive cost `1`: `(0,2)`, `(1,1)`, `(1,2)`. They are appended in that order.

So the exact deque, front to back, is:

`(1,0), (0,1), (0,2), (1,1), (1,2)`.

`dist` is `[[0,0,1],[0,1,1]]`. These punch candidates appear even though every cell is open; the free flood has not reached all of them yet.

### ② After expanding `(1,0)`

The right neighbor `(1,1)` is open. Its candidate cost is `0`, better than its current `1`. The program changes `dist[1][1]` to zero and pushes another `(1,1)` to the front.

Now the exact deque is:

`(1,1), (0,1), (0,2), (1,1), (1,2)`.

The two outlined records refer to **the same cell**. One is newly urgent; the older record remains farther back. `done[1][1]` is still false, because merely pushing a coordinate does not finalize it.

### Continue to the answer

The front `(1,1)` gives `(1,2)` cost zero. That cell then gives `(0,2)` cost zero. All six cells eventually have distance zero. The old records are popped later and skipped by `done`; their adjacency loops are not repeated.

There is no erase operation and no historical price stored in an old queue item. Calling it an “old cost-one ticket” describes how it was inserted, not what `dist` returns when it is later popped.

## 3. The trap: freezing a cell when it is first discovered

The previous picture exposed a cell first reached with one punch and later reached for free. Let's turn that into a counterexample.

![The same all-open grid has a zero-punch walk, while a bad variant that freezes first discoveries keeps the destination's early cost-one value; a pop-time done flag skips duplicate expansions](./assets/zero_one_bfs_diagram3_discovery_vs_finalization.svg)

On the left, walk `(0,0)→(1,0)→(1,1)→(1,2)`. Each step is free, so the answer is **0**, even though it takes three footsteps.

On the right, a one-punch transition from `(0,0)` first discovers `(1,2)` at cost **1**. A bad variant that locks a cell's distance on first discovery rejects its later zero-cost improvement. It returns the wrong value. This illustrates a “freeze on discovery” policy, not a claim that changing one line alone creates a complete alternative program.

The lower strip shows the saved guard. After the cheapest record for `(1,1)` has been processed, `done[1][1]` is true. An older duplicate reaches the front, sees that flag, and contributes no more expansions.

**Say the difference out loud:** discovery offers a candidate. A first unprocessed pop settles the minimum. Further copies are queue housekeeping.

Keep these two details attached to the source:

- Use a **strict improvement**, not `<=`. Equal-cost arrivals do not need another record, and zero-cost cycles must not enqueue endlessly.
- The saved punch loop accepts both `.` and `#` destinations, directly representing every cleared-square exit. This is convenient, rather than a requirement that every correct implementation must copy. A wall-only paid-landing variant can also work: take the last original wall on the traversal through the cleared square, then walk along the original open suffix. If there was no wall on that traversal, it was already free. That variant is not implemented here.

For an Amazon-style recovery exercise, imagine free travel down clear aisles and a paid operation that clears a square of obstruction. Paying once for a shorter route may be worse than taking a long free aisle. The same exercise can use Uber-style road access, Meta-style rover corridors, or Google-style excavation; these are hypothetical practice settings.

## 4. Why it works: exhaust one punch layer at a time

Now use a **3×5 grid** with a solid wall column at column `2`. Columns `0..1` are an open region; columns `3..4` are another. The start is `(0,0)` and the goal is `(2,4)`.

![An unchanged three-by-five town has a wall column; its final distance matrix has six zeroes and nine ones, and first expansions occur in cost-zero then cost-one groups](./assets/zero_one_bfs_diagram4_cost_layers.svg)

The original `town` on the left keeps its three `#` cells. The final `dist` on the right is a separate structure: six cells on the left cost `0`; all nine others, including the original wall cells, cost `1`.

The bottom strips show **first expansions**, with their punch counts. They omit duplicate pops that are skipped. There are six valid expansions at cost zero, then nine at cost one. The strips show counts and layer order, not a claimed within-layer coordinate order.

### The five-second proof

Suppose the next valid expansion has cost `D`. A zero-cost step offers `D` and goes to the front; a punch offers `D+1` and goes to the back. Thus all valid cost-`D` work stays ahead of valid cost-`D+1` work. No unprocessed cheaper route can remain hidden when a cell is first expanded, so marking `done` at that pop is safe.

With duplicate coordinates, describe the ordering carefully. Historical insertion-cost tickets follow the two adjacent cost layers. The latest values in `dist` for **every raw queue position** need not appear sorted: an older coordinate can have improved and still sit near the back. Its better record is processed first, and `done` neutralizes the old copy. The invariant we need is the order of **valid first expansions**, not strict sorting of every coordinate's latest array value.

The local edges are exactly the physical free steps and the one-punch macro transitions established above. Therefore shortest distance in this graph equals minimum punches for the original objective.

### Count the actual work

There are `N*M` vertices. Each cell's first unprocessed pop expands it once. Every later duplicate is skipped **before** either transition loop.

An expansion runs four walk-direction iterations and 25 punch-offset iterations. Four offsets are immediately excluded, leaving 21 candidate coordinates, including the ineffective center. Boundaries reject additional candidates. All this is constant work per expansion.

Every successful relaxation inserts one deque record. Since outgoing loops run only once per cell, the total number of inspections and insertions is O(N*M); duplicate pops are bounded by those insertions. Deque end operations take constant time. The result is **O(N*M) time**.

`dist`, `done`, and pending deque records all occupy O(N*M) space. `town` also occupies O(N*M), and the graph's constant-size neighborhood is generated on demand rather than stored as adjacency lists. Total and auxiliary space are **O(N*M)**. The boolean matrix uses `vector<bool>` rows, so do not assume one byte per flag or infer exact memory from these bounds.

The saved code has no early return at the goal. It finishes the deque and then prints `dist[N-1][M-1]`, which is why the 15 first expansions in this example are all shown.

## 5. Thirty-second rapid revision: a one-punch witness

![A two-by-two square clears the upper wall cells in a three-by-five grid; a coordinate route has transition costs zero, one, zero, zero and answer one](./assets/zero_one_bfs_diagram5_interview_flashcard.svg)

The left grid is the original input. The right grid is **one physical clearing plan**, not a mutation performed by the program. Punch rows `0..1`, columns `2..3`. The two wall cells at `(0,2)` and `(1,2)` become open; the wall `(2,2)` remains.

Walk to `(0,1)` for free. One punch makes `(1,3)` accessible through that square. Walk to `(1,4)`, then `(2,4)` for free. The macro route costs **`0+1+0+0=1`**.

Why is one optimal? A zero-punch walk cannot cross the complete wall column. The picture gives a plan costing one, so the lower bound and achievable cost meet.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Four red corners around `(2,2)` | Match the punch's geometry | “I scan offsets `-2..2` and exclude the four extreme diagonal corners.” |
| 2 | New `(1,1)` at the deque front | Free paths stay urgent | “A zero-cost improvement goes to the front; a one-cost improvement goes to the back.” |
| 3 | Two records for one coordinate | Discovery can improve | “I finalize at the first unprocessed pop and skip later duplicates.” |
| 4 | Six zeroes before nine ones | Expand by punch count | “Each cell's neighborhood is expanded once, so the work is linear in grid size.” |
| 5 | A square clearing and `0,1,0,0` route | Count operations, not footsteps | “The unchanged grid is enough: a punch is a paid macro-edge to an accessible exit.” |

**Say it in one breath:** “I model open orthogonal moves as cost zero and legal punch landings as cost one. I relax distances with a deque, placing free improvements at the front and paid improvements at the back. A pop-time `done` flag skips duplicates. The punch stencil is fixed-size, so time and space are O(N*M).”

## 6. Read the preserved source beside the drawings

The complete implementation is [solution.cpp](./solution.cpp). Read `is_valid(x,y)` and `solve()` from input to output; the program has been preserved exactly. These are the details to keep attached to the pictures:

| Source detail | Why it matters |
| --- | --- |
| Global `N`, `M`, and `is_valid` | Rejects coordinates outside the current grid before array access. |
| `vector<string> town` | Holds the original characters throughout execution. |
| `dist` starts at `INF` | Distinguishes undiscovered cells from valid zero-punch distances. |
| `dist[0][0]=0`; `dq.push_back({0,0})` | Seeds the source. With an empty deque, either end would contain the same first item. |
| `done` check immediately after pop | Prevents re-expanding an already settled coordinate. |
| `k < 4` | Uses right, down, left, up from the larger direction arrays; the diagonal entries are unused. |
| Walk destination must be `.` | Current positions can have an original `#` character after a paid landing. |
| `dist[x][y] < dist[nx][ny]` | Free relaxation; inserts at the front only on improvement. |
| Both punch offsets range from `-2` to `2` | The footprint has a fixed size. |
| Both absolute offsets equal `2` | Excludes only the four outer corners. |
| No character test in the punch loop | Both original walls and original roads are possible landings. |
| `dist[x][y]+1 < dist[nx][ny]` | Paid relaxation; inserts at the back only on improvement. |
| No goal check inside the loop | Fully processes the reachable grid before output. |
| Test-count input is commented out | Reads one grid, without a leading number of test cases. |

**Sentinel and integer details:** `INF=10^18` is well above any required punch count for the official grid sizes. Every cell can be reached by repeatedly clearing adjacent blocks, so the official destination has a finite answer. The source uses a 64-bit integer macro for its numeric types; that does not change the algorithm's asymptotic space.

**Boundary and assumption checks:** when a punch footprint is clipped by an edge, `is_valid` discards outside landings. A `1×1` all-open input would return zero, but is outside the official constraints and still runs the loops; it does not trigger an early exit. A wall goal is likewise outside the official promise, although the punch loop permits wall coordinates as intermediate states.

**Unimplemented trade-offs:** a heap-based Dijkstra on the same local graph is correct and costs O(N*M*log(N*M)); it is simply more work than the deque needs for binary weights. A Manhattan-distance heuristic is not a valid lower bound on remaining **punches**: an arbitrarily long open corridor costs zero. This task does not implement A* or a brute-force grid-mutation solver.

For related recall, compare [Flight Details](../flight_details/problem.md). It uses a heap for arbitrary positive prices; this grid has only zero/one costs and can use a deque. Keep their duplicate-handling rules separate: here `done` prevents repeated expansion after finalization.

**Before closing:** derive why `(1,4)` is legal from `(2,2)`, reproduce both deque snapshots, and explain why the one-punch barrier example cannot have answer zero. Generating notes records no completed review; use the parent's revisit schedule after actual learning.
