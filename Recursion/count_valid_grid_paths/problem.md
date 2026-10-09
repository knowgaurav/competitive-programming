---
title: "Count Valid Grid Paths"
aliases:
  - "Grid Paths 7x7"
  - "CSES 1625"
  - "Hamiltonian Grid Paths"
type: problem
topic: recursion
patterns:
  - backtracking
  - pruning
tags:
  - dsa/type/problem
  - dsa/topic/recursion
  - dsa/pattern/backtracking
  - dsa/pattern/pruning
note_read_min: 12
first_learn_min: 60
recall_min: 15
solve_min: 35
estimate_basis: "Exhaustive grid backtracking with Hamiltonian path constraints and geometric wall-splitting pruning"
status: unassessed
last_reviewed:
next_review:
---

# Count Valid Grid Paths — Big Tech Interview Field Notes

[Study home](../../Study_Home.md) · [Recursion roadmap](../../Topics/Recursion.md) · [Backtracking pattern](../../Patterns/backtracking.md)

**Study budget (mentor estimate):** learn 60 min · recall 15 min · timed re-solve 35 min.
**This file:** about 12 min to read, included in the learning budget.

| Implemented approach | Visual guide / reading budget | Source implementation | Time / auxiliary space | Key pruning mechanism |
| :--- | :--- | :--- | :--- | :--- |
| Backtracking with Geometric Pruning | [Concrete board and branch walkthrough](./backtracking.md) · 18 min | [`helper` in solution.cpp](./solution.cpp) | O(T) helper calls; loose O(3^K) bound / O(K + 49) auxiliary space | Wall-hit T-split detection + early destination guard |

Here K = 48 and T is the actual number of calls for the input. The fixed board has 49 cells and the deepest route has 49 active helper frames. `N` in the saved program stores the pattern length. The visual guide's reading time is included in the learning budget, not added to it.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this before you code)**:
> *"I count self-avoiding 48-move routes on a $7 \times 7$ grid. A loose four-way decision tree has $4^{48}$ leaves before legality checks. I discard early arrivals at $(6,0)$ and states where two opposite neighbors are blocked while both perpendicular neighbors are open. Those splits strand unfinished cells. I restore both the visited tile and each temporary wildcard choice when backtracking."*

---

## 1. Problem Summary & The "Aha!" Moment

### Problem in Plain English
You are given a $7 \times 7$ grid. You start at the top-left corner $(0, 0)$ and must reach the bottom-left corner $(6, 0)$ in exactly $48$ steps, visiting **all 49 cells exactly once** (a complete Hamiltonian path).

You are also given a pattern string $S$ of length $48$ consisting of characters `'U'` (Up), `'D'` (Down), `'L'` (Left), `'R'` (Right), and `'?'` (any valid direction). Your task is to calculate the total number of valid paths that match this description.

See the numbered [complete-route diagram](./assets/backtracking_diagram1_complete_route.svg) and its explanation in [the visual guide](./backtracking.md).

### The Interviewer's Trap: The Exponential Explosion ($4^{48}$)
Why can't you just write a standard DFS backtracking solver?
- At each cell, there are up to 4 possible moves.
- A completely unconstrained four-way decision tree has $4^{48} \approx 7.9 \times 10^{28}$ leaves. This is a loose bound, not the number of legal grid paths.
- Once visited cells are excluded, the previous cell blocks at least one direction. A loose bound becomes O(3^K), with at most two first moves at the corner. Fixed directions and geometric pruning reduce actual work further; timings and call counts require measurements.
- Greedy heuristics do not help because this is an exact path-counting problem, not an optimization problem.

The [recursion-state diagram](./assets/backtracking_diagram4_history_tree.svg) shows the first two actual wildcard levels and the different histories behind equal endpoints.

### The Core Mental Leap
The breakthrough comes from **two rejection rules** that prove a partial path cannot complete the required traversal. They remove entire doomed subtrees without assuming a universal speedup percentage:

1. **Early Target Pruning**:
   - The cell $(6, 0)$ is the designated terminal cell.
   - If our path arrives at $(6, 0)$ at step $t < 48$, it is dead on arrival! Any move away from $(6, 0)$ would violate the rule that $(6, 0)$ is the end of the path, and stopping there leaves at least one unvisited cell on the board.
   - **Action**: Return `0` immediately if `r == 6 && c == 0 && steps < 48`.

2. **The Wall-Splitting / T-Intersection Pruning**:
   - Suppose the path moves into a cell where moving forward is blocked (by a grid boundary or by an already-visited cell), but **both lateral perpendicular sides are open**.
   - For example: Moving right and hitting the right boundary ($c = 6$), where both Up ($r-1, 6$) and Down ($r+1, 6$) are unvisited.
   - If the path turns Up, it can *never* cross back over its own visited trail to reach the Down section!
   - This single move partitions the remaining unvisited cells into **two disconnected components**.
   - Because a valid path is self-avoiding and cannot jump over visited cells, it can only visit one component, stranding the other component forever.
   - **Action**: If `(up_blocked && down_blocked && !left_blocked && !right_blocked)` OR `(left_blocked && right_blocked && !up_blocked && !down_blocked)`, prune immediately!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

These are hypothetical interview analogies, not verified descriptions of these companies' production systems.

| Company | Production Context & Engineering Scenario |
| :--- | :--- |
| 🚗 **Uber** | **Autonomous Street-Sweeper & Street-Audit Routing**<br>In autonomous municipal mapping, a scanning vehicle is dispatched to sweep every single block of a $7 \times 7$ grid district exactly once before docking at the depot $(6, 0)$. When testing route generators against partial driver constraints ($S$), detecting topological bottlenecks (where a path splits unmapped sectors into disconnected islands) prevents executing doomed simulation batches. |
| 🏢 **Meta** | **Distributed Shard Ring Audit & Cache Warm-Up**<br>During a cold-start cluster recovery, an automated coordinator audits 49 memory shards arranged in an 2D interconnect mesh. The audit must visit every shard once to verify cryptographic parity before terminating at the gateway node. Pruning paths that partition the uninspected mesh saves compute cycles in cluster schedulers. |
| 🔍 **Google** | **Planetary Surface Exploration Rover / Chip Floorplanning**<br>In a hypothetical routing puzzle, a trace must cover all functional units without self-intersecting. Pruning branches that bisect the unfinished area removes doomed work; the worst-case search remains exponential. |
| 📦 **Amazon** | **Kiva Warehouse Robotic Cycle Counting**<br>An automated fulfillment bot must traverse every storage rack in a mezzanine zone to read RFID tags before reporting to the recharge pad at $(6, 0)$. If the bot enters an aisle configuration that isolates uncounted pods on either flank, the route scheduler rejects that candidate route immediately. |

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Early Arrival at Target `(r == 6 && c == 0 && steps < 48)`**:
   - *Verbal Script*: *"If we touch the destination cell $(6, 0)$ before taking all 48 steps, we must immediately return 0. Because $(6, 0)$ is the terminal cell, we cannot leave it, which guarantees that at least one of the 49 grid cells will remain unvisited."*

2. **Fixed Direction vs Wildcard (`S[steps] != '?'`)**:
   - *Verbal Script*: *"When the character at the current step is not `'?'`, we must follow that exact direction (`'U'`, `'D'`, `'L'`, or `'R'`). If that mandated step goes out of bounds or into an already-visited cell, that branch is invalid and contributes 0."*

3. **Wall-Splitting T-Junctions (`check_current`)**:
   - *Verbal Script*: *"Whenever we hit an obstacle directly ahead and both perpendicular sides are unvisited, our trail splits the grid into two isolated islands of empty cells. Since a Hamiltonian path cannot jump across visited cells, visiting both sides is topologically impossible. We prune this branch instantly."*

4. **Grid Boundary Collisions**:
   - *Verbal Script*: *"The grid boundary acts exactly like a visited cell. Hitting row 0, row 6, col 0, or col 6 while having two open parallel escape routes triggers the same topological partition pruning."*

5. **Step Count Exact Match `(steps == 48)`**:
   - *Verbal Script*: *"At step 48, we have made 48 moves and visited 49 cells. A valid path must land precisely on $(6, 0)$. If we are at $(6, 0)$, return 1; otherwise, return 0."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Question 1: *"Why does `check_current` check if opposite directions are blocked while perpendiculars are open? What makes that state fatal?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Picture moving downwards and hitting either the bottom wall ($r = 6$) or a previously visited cell.
> - Straight ahead (Down) is blocked.
> - The cell we just came from (Up) is already visited, so Up is also blocked.
> - Now, what if both Left and Right are open?
> - If we turn Left, our future path is physically blocked from ever reaching the Right side, because above us is visited, below us is a wall, and behind us is visited!
> - The remaining unvisited cells on the Right become an isolated island that can never be reached without crossing our own path.
> - Since a Hamiltonian path must visit all 49 cells, isolating any unvisited cell guarantees failure. Pruning here cuts millions of dead branches."*

---

### 🗣️ Question 2: *"Could we solve this with Dynamic Programming / Memoization instead of Backtracking with Pruning?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"This is Hamiltonian path counting with a pattern constraint. A full memoization state could use `(r, c, steps, visited_mask)`; `(r,c,steps)` alone loses which cells are blocked.
> - However, the grid has 49 cells. A bitmask of visited cells requires $2^{49}$ states—that is approximately $5.6 \times 10^{14}$ states!
> - Even with 64-bit integers, an array or hash table of size $10^{14}$ would require hundreds of terabytes of RAM.
> - A dense cache is infeasible. Sparse memoization is theoretically possible, but reachable-state counts and overhead would need measurement.
> - The saved backtracking search reuses one board and needs O(K + 49) auxiliary space. Its actual call count depends on the pattern."*

---

### 🗣️ Question 3: *"Why do you temporarily mutate `S[steps] = dir[k]` during the `'?'` loop and restore it afterward?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"In the user's implementation:
> ```cpp
> using namespace std;
> S[steps] = dir[k];
> res += helper(new_r, new_c, steps+1);
> S[steps] = '?'; // Backtracking invariant
> ```
> This is a clean in-place backtracking idiom. If downstream helpers inspected `S`, it would reflect the active branch. Restoring `S[steps] = '?'` ensures subsequent sibling branches see the original wildcard string without allocating string copies on every call."*

---

### 🗣️ Question 4: *"How much does this geometric pruning actually cut down the runtime?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Each detected split rejects all possible descendants of that prefix. The gain depends on how many branches the pattern allows and how often they become trapped. I would instrument helper calls and time this exact program on representative inputs before quoting a call count or runtime. Pruning changes practical search size, not its exponential worst-case bound."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🎯 Round 2 Escalation 1: Dead-End Lookahead (Corridor / 3-Wall Trap Pruning)
- **Interviewer Prompt**: *"Suppose an empty neighbor cell (not our destination) currently has only 1 unvisited neighbor left. What happens if we don't move into it right now?"*
- **Candidate Strategy**:
  > *"Count neighbors in the graph containing the current endpoint and all unvisited cells. A non-target unvisited cell must eventually have both an entry and an exit. If it has degree less than two there, completion is impossible. If it is adjacent to the current endpoint and has exactly one other unvisited neighbor, we must enter it now: after leaving the endpoint, that entry edge disappears. Multiple incompatible forced moves or a pattern conflict also kill the branch. The target is an exception because it needs an entry but no exit. This lookahead is not implemented, and its speedup would need measurement."*

### 🎯 Round 2 Escalation 2: 64-Bit Bitmask Grid Representation & Bitwise Operations
- **Interviewer Prompt**: *"The 2D vector `vector<vector<int>> grid(7, vector<int>(7, 0))` introduces pointer indirection and cache overhead. How would you optimize this for high-frequency trading or embedded hardware?"*
- **Candidate Strategy**:
  > *"Since $7 \times 7 = 49 \le 64$, we can represent the entire visited grid as a single `uint64_t` bitmask!
  > - Setting visited: `mask |= (1ULL << (r * 7 + c))`
  > - Checking visited: `(mask >> (r * 7 + c)) & 1ULL`
  > - A padded 9×9 board is a separate idea: its 81 positions do not fit in a single 64-bit mask. A padded array or a wider representation is needed.
  > A 49-bit mask can replace the visited matrix, but the recursive call stack still consumes O(K) space. Neither representation alone promises a particular speedup."*

### 🎯 Round 2 Escalation 3: Symmetry Exploitation (All `'?'` Pattern)
- **Interviewer Prompt**: *"If the entire input string is 48 question marks (`"????..."`), can we halve the runtime?"*
- **Candidate Strategy**:
  > *"Not by swapping the first R and D move. Reflection across the main diagonal preserves `(0,0)` but takes the required destination `(6,0)` to `(0,6)`. It maps us to a different endpoint problem, so it does not justify doubling first-R counts. Any symmetry optimization must preserve the endpoints and the pattern, or establish a separate valid bijection."*

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Production Implementation (Backtracking with Pruning)

```cpp
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Direction vectors: R, D, L, U
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};
char dir[] = {'R', 'D', 'L', 'U'};

bool is_valid(int r, int c, const vector<vector<int>>& grid) {
    return r >= 0 && r < 7 && c >= 0 && c < 7 && !grid[r][c];
}

bool is_blocked(int r, int c, const vector<vector<int>>& grid) {
    return !is_valid(r, c, grid);
}

// Geometric pruning: wall collision splitting board into two components
bool splits_grid(int r, int c, const vector<vector<int>>& grid) {
    bool up_blocked = is_blocked(r - 1, c, grid);
    bool down_blocked = is_blocked(r + 1, c, grid);
    bool left_blocked = is_blocked(r, c - 1, grid);
    bool right_blocked = is_blocked(r, c + 1, grid);

    if (up_blocked && down_blocked && !left_blocked && !right_blocked) return true;
    if (left_blocked && right_blocked && !up_blocked && !down_blocked) return true;

    return false;
}

int count_paths(int r, int c, int steps, const string& S, vector<vector<int>>& grid) {
    // Early target arrival guard
    if (r == 6 && c == 0) {
        return steps == 48 ? 1 : 0;
    }

    if (steps == 48) return 0;

    // Prune if topological partition occurs
    if (splits_grid(r, c, grid)) return 0;

    grid[r][c] = 1;
    int total = 0;

    if (S[steps] == '?') {
        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k], nc = c + dy[k];
            if (is_valid(nr, nc, grid)) {
                total += count_paths(nr, nc, steps + 1, S, grid);
            }
        }
    } else {
        int nr = r, nc = c;
        if (S[steps] == 'R') nc++;
        else if (S[steps] == 'L') nc--;
        else if (S[steps] == 'U') nr--;
        else if (S[steps] == 'D') nr++;

        if (is_valid(nr, nc, grid)) {
            total += count_paths(nr, nc, steps + 1, S, grid);
        }
    }

    grid[r][c] = 0; // Backtrack
    return total;
}
```

### Trade-Off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Backtracking + Geometric Pruning (Implemented)** | O(T) calls; loose O(3^K) bound | O(K + 49); up to 49 helper frames | Medium | Clear split proof and exact state restoration. |
| **Bitmask Backtracking (Not Implemented)** | Same exponential bound without stronger pruning | O(K) stack plus one 49-bit board mask | High | Discuss representation costs; measure practical differences. |
| **Dead-End Lookahead (Not Implemented)** | Exponential; potentially fewer explored states | O(K + 49) with local lookahead | High | Explain degree rules and target exceptions before coding. |
| **DFS Without Geometric Pruning (Not Implemented)** | Loose O(3^K) self-avoiding bound; O(4^K) before legality checks | O(K + 49) | Low | Explain why rejecting proven dead branches matters. |
| **Dense Dynamic Programming with Bitmask (Not Implemented)** | O(n² · 2^(n²)) state bound for a generalized n×n board | O(n² · 2^(n²)) cached counts | Very High | A dense cache is infeasible here: even one bit for each of 2^49 subsets needs 64 TiB, before endpoint states and count storage. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **Off-By-One on Total Steps**:
   - *Bug*: Checking `if (steps == 49)` instead of `steps == 48`.
   - *Explanation*: The grid has $7 \times 7 = 49$ cells. Starting at $(0, 0)$ means 1 cell is visited at `steps = 0`. To visit all 49 cells, exactly 48 transitions/steps are taken.

2. ⚠️ **Forgetting to Backtrack the Visited State**:
   - *Bug*: Leaving `grid[r][c] = 1` without executing `grid[r][c] = 0` at the end of the helper function.
   - *Explanation*: Backtracking requires that state mutations be strictly reversed when unwinding the stack frame. Forgetting to unmark cells leaves the grid permanently blocked for alternative paths.

3. ⚠️ **Missing One of the Two Wall-Split Orientations**:
   - *Bug*: Checking only horizontal wall collisions `(up_blocked && down_blocked)` and omitting vertical collisions `(left_blocked && right_blocked)`.
   - *Explanation*: The board can be bisected both horizontally and vertically. Both conditions are required to prune all disconnected component traps.

4. ⚠️ **Reading the Pattern Before the Step-Limit Guard**:
   - *Bug*: Accessing `S[steps]` when `steps == 48`, or continuing to move after a terminal return.
   - *Explanation*: Terminal cases settle the count before branching. The exact two split conditions cannot fire at the bottom-left corner because Down and Left are both blocked; do not invent a target-corner split as the reason for this ordering.

---

## 8. Complexity in Plain English

### Time Complexity: O(T), with a Loose O(3^K) Bound
- T counts the actual calls for the input; each call does constant local work.
- K = 48. The start has at most two children, and the visited predecessor leaves at most three choices afterward.
- Fixed directions, boundaries, early destination arrival, and the two geometric split patterns cut the explored tree. They do not guarantee polynomial runtime, detect every possible dead end, or imply a fixed benchmark.

### Space Complexity: O(K + 49) Auxiliary Space
- **Call stack:** up to 49 simultaneously active helper frames, for arrival steps 0 through 48.
- **Visited matrix:** one shared 7×7 board. With the source's integer macro, cell payload is 392 bytes, plus vector storage overhead.
- **Input:** one shared 48-character string; children do not copy it or the board. Input storage is excluded from the auxiliary bound.
- **Generalization:** an n×n board with K = n²−1 would need O(n²) auxiliary space. The saved program is hardcoded for 7×7; its `N` variable is the string length.
