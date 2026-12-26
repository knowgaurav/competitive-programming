---
title: "One Punch Man (Stronger Takahashi)"
aliases:
  - "One Punch Man"
  - "Stronger Takahashi"
  - "ABC 213 E"
  - "0-1 BFS Grid Pathfinding"
  - "Punch Obstacle Traversal"
type: problem
topic: graphs
patterns:
  - zero_one_bfs
  - shortest_paths
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/zero_one_bfs
  - dsa/pattern/shortest_paths
note_read_min: 10
first_learn_min: 40
recall_min: 10
solve_min: 20
estimate_basis: "0-1 BFS deque mechanics, the corner-excluded 5x5 punch footprint, duplicate records, and linear O(N * M) grid traversal"
status: unassessed
last_reviewed:
next_review:
---

# One Punch Man (Stronger Takahashi) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [0-1 BFS](../../Patterns/zero_one_bfs.md)

**Study budget (mentor estimate):** learn 40 min · recall 10 min · timed re-solve 20 min. **This file:** about 10 min to read, included in learning.

| Implemented approach and visual guide | Code reference | Time / auxiliary space, excluding graph storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [0-1 BFS and punch geometry](./zero_one_bfs.md) | [solution.cpp](./solution.cpp) | O(N * M) / O(N * M) | 18 min, included in learning |

The complete implementation is in [solution.cpp](./solution.cpp). The company stories below frame the problem in emergency clearing, autonomous robotics, warehouse automated guided vehicles (AGVs), and urban logistics.

> **Source interpretation:** The problem is set on an $N \times M$ grid of open cells (`.`) and obstacle walls (`#`). From $(0, 0)$ to $(N-1, M-1)$, walking orthogonally onto an adjacent open cell costs $0$ punches. Clearing an accessible $2 \times 2$ square gives one-punch macro-edges within a $5 \times 5$ footprint minus its four extreme corners. A double-ended queue (`deque`) handles 0-cost improvements with `push_front` and 1-cost improvements with `push_back`, achieving linear time. The saved program keeps the original grid unchanged and processes the full deque.

The [official statement](https://atcoder.jp/contests/abc213/tasks/abc213_e) guarantees $2 \le N,M \le 500$ and open start and goal cells. The [official editorial](https://atcoder.jp/contests/abc213/editorial/2409) explains delaying punches until needed and replacing them with local one-cost transitions. The company settings below are hypothetical interview practice analogies.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"This is a 0-1 shortest path problem on a grid. Walking onto an adjacent open cell costs zero punches. A punch gives local one-cost transitions in a 21-offset footprint, including an ineffective self-transition. Dijkstra would work, but a deque avoids its heap overhead. I send free improvements to the front and paid improvements to the back, finalize cells at their first unprocessed pop, and skip later duplicates. Each cell's fixed-size neighborhood is expanded once, giving O(N*M) time and space."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  You are given an $N \times M$ grid. Cell $(i, j)$ is either an empty road (`.`) or an impassable wall (`#`).
  You start at the top-left cell $(0, 0)$ and want to reach the bottom-right cell $(N-1, M-1)$.
  In each move, you can either:
  1. **Walk**: Move 1 step up, down, left, or right to an adjacent empty cell (`.`). This costs **0 punches**.
  2. **Punch**: Select any $2 \times 2$ square of cells and destroy all walls inside it (turning them into empty cells). You can then walk freely within that cleared area to reach a new destination cell. This costs **1 punch**.
  Find the minimum number of punches required to reach $(N-1, M-1)$.

* **The Interviewer's Trap (Why Mutating the Grid Fails & Why Dijkstra is Suboptimal)**:
  * 🗣️ **Interviewer**: *"Should we simulate the punch by actually modifying the grid strings (turning '#' into '.') and running BFS?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"Modifying the grid creates combinatorial state explosion! If we mutate the grid, each grid configuration becomes a distinct state, ballooning our state space to $2^{NM}$, which is utterly intractable.*
  * *Instead, the 'Aha!' insight is to realize that punching is simply a **macro-edge transition**: standing at $(x, y)$, a single punch allows us to jump directly to any cell that could be reached by clearing some $2 \times 2$ block adjacent to or containing $(x, y)$.*
  * *Dijkstra is correct, with $\mathcal{O}((NM) \log(NM))$ heap overhead. With binary weights $\{0, 1\}$, a **0-1 BFS with `deque`** achieves linear $\mathcal{O}(N \cdot M)$ time."*

* **The Core Mental Leap (The 21-Cell Punch Footprint & Deque Mechanics)**:
  * **Invariant 1: The Geometry of a $2 \times 2$ Punch**:
    From current cell $(x, y)$, what cells $(nx, ny)$ can you reach after destroying some $2 \times 2$ block of cells?
    - The statement permits any square; after delaying punches until useful, consider a square containing or orthogonally adjoining your current position.
    - Such a $2 \times 2$ square can cover cells at offsets $|di| \le 2$ and $|dj| \le 2$.
    - None can contain an extreme corner $(x \pm 2, y \pm 2)$ while also being orthogonally accessible from $(x,y)$. These are excluded **direct edges**; further free walking can still reach an excluded corner with one punch on some grids.
    - Therefore, the direct one-punch footprint is the $5 \times 5$ square centered at $(x, y)$, **excluding the 4 extreme diagonal corners**, clipped by the grid boundaries:
      $$\{ (di, dj) \mid -2 \le di, dj \le 2 \text{ and } (|di| \ne 2 \lor |dj| \ne 2) \}$$
      This gives $25 - 4 = 21$ offsets before boundary checks, including the ineffective current-cell offset.
  * **Invariant 2: Deque Distance Monotonicity**:
    - Weight 0 edge (normal walk to adjacent `.`): `dq.push_front({nx, ny})`.
    - Weight 1 edge (punch to any of the 20 valid neighbor cells): `dq.push_back({nx, ny})`.
    Valid first expansions occur in nondecreasing punch counts. Historical insertion costs follow adjacent layers $D$ and $D+1$. However, the deque stores coordinates only: an old record's latest `dist` may have decreased while it remains near the back. Its better record is processed first; the old duplicate is skipped by `done`.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Disaster-Recovery Snowplow & Roadblock Clearing)**:
  > *"During a catastrophic blizzard, autonomous shuttle vehicles navigate city grids. Driving along plowed street segments costs 0 energy/clearance points. When encountering impassable snowdrifts or fallen trees, dispatching a heavy rotary snowplow clears a contiguous $2 \times 2$ city block corridor at the cost of 1 clearance credit. Find the minimum clearance credits needed to evacuate passengers from downtown to the airport."*

* 🏢 **Meta (Autonomous Campus Security Rover Patrol)**:
  > *"Meta’s Menlo Park security rovers patrol indoor building grids. Rolling through open hallways costs 0 security overrides. Breaching locked blast doors or partitioned office modules requires firing an RF pulse that disables a $2 \times 2$ badge-access sensor cluster (cost 1 override). Determine the minimum overrides needed to route a rover to a triggered fire alarm zone."*

* 🔍 **Google (Subterranean Data Center Fiber Excavation)**:
  > *"Google engineers are routing fiber optic conduits across a dense bedrock subterranean grid. Routing through pre-existing utility channels costs $0$. Deploying a hydraulic directional drill head blasts through rock in $2 \times 2$ excavation chunks at cost $1$. Find the minimum drill activations to connect two server buildings."*

* 📦 **Amazon (Automated Fulfillment Center Kiva AGV Jam Recovery)**:
  > *"In an Amazon robotics fulfillment center, automated guided vehicles (AGVs) navigate pod grids. Travelling along clear floor lanes costs 0 interventions. If pallets collapse into aisle jams, an automated overhead gantry crane can clear a $2 \times 2$ pod zone in a single pick cycle (cost 1 intervention). Minimize crane interventions to route a bot to a packing station."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Start Already at Destination (Generalization Only)**:
   - *Verbal Script*: *"Official dimensions are at least two. A generalized open $1 \times 1$ input would return zero; the saved program still runs its loops and has no early return."*
2. **Completely Clear Grid (Zero Walls)**:
   - *Verbal Script*: *"The final answer is zero. The punch loop can still queue temporary cost-one candidates before free walking reaches them; those values improve to zero."*
3. **Intermediate Cell was Originally a Wall**:
   - *Verbal Script*: *"Start and goal are open by the official promise, but intermediate paid landings can be original walls. The grid stays unchanged. From such a coordinate, I can walk for free onto an adjacent original open cell because the walk guard checks the destination only."*
4. **Diagonal Corner Restriction ($|di| == 2 \land |dj| == 2$)**:
   - *Verbal Script*: *"We must strictly exclude the four outer diagonal corners $(\pm 2, \pm 2)$. A $2 \times 2$ square cannot simultaneously touch $(x, y)$ and reach $(x+2, y+2)$ without an extra step."*
5. **Visited / Done Check Upon Deque Pop**:
   - *Verbal Script*: *"Because a cell can be pushed into the back of the deque with cost $D + 1$ and later discovered via a 0-cost open walk and pushed to the front with cost $D$, a cell can appear multiple times in the deque. We must check `if (done[x][y]) continue; done[x][y] = true;` when popping."*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: What ordering does the deque actually guarantee?
* 🗣️ **Interviewer**: *"In standard BFS with a normal queue, edge weights are all 1. How does putting weight-0 edges at the front and weight-1 edges at the back guarantee that we always pop elements in increasing order of distance?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"A valid expansion at cost D puts free improvements at the front at cost D and paid improvements at the back at cost D+1. All valid work at D finishes before valid work at D+1. That makes first unprocessed pops safe to finalize.*
* *The saved deque stores only coordinates, including duplicates. Historical insertion-cost tickets obey the adjacent-layer ordering; the latest distance array values at every raw queue position need not be sorted. A coordinate can improve while its old copy remains at the back. The better front copy is expanded first, and `done` skips the later copy."*

### Dialogue 2: Why can a punch land on ANY cell in the 21-cell footprint?
* 🗣️ **Interviewer**: *"What if the path to that cell within the $2 \times 2$ square was completely blocked by walls? Can you really jump across walls in 1 punch?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Yes, because a punch destroys **the entire $2 \times 2$ block of walls simultaneously**!*
* *Since all cells in the $2 \times 2$ square become open space `.`, Takahashi can step into the cleared square and walk freely to any cell within that square in 0 punches.*
* *Because $(x, y)$ is adjacent to or inside that cleared area, any cell in the 21-cell footprint can be covered by some valid placement of a $2 \times 2$ punch that borders $(x, y)$."*

### Dialogue 3: Can we push-front a node if its distance is improved?
* 🗣️ **Interviewer**: *"What if a node is already in the deque with distance 3 (from a punch), but later we discover a 0-cost walk that reaches it with distance 2?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"When we discover the 0-cost path, `dist[x][y] < dist[nx][ny]` evaluates to true ($2 < 3$). We update `dist[nx][ny] = 2` and execute `dq.push_front({nx, ny})`!*
* *The new coordinate record is processed first at distance 2. The old record does not store a historical price of 3: both copies read the shared distance array. When the old copy reaches the front, `done` is already true and skips repeated neighbor scans."*

### Dialogue 4: How does 0-1 BFS compare with Dial's Algorithm?
* 🗣️ **Interviewer**: *"How does 0-1 BFS relate to Dial's algorithm (Bucket Dijkstra)?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"0-1 BFS is simply Dial's algorithm specialized for maximum edge weight $W = 1$!*
* *Dial's algorithm uses $W + 1$ circular buckets. When $W = 1$, we have two buckets: distance $D$ and distance $D + 1$. A double-ended queue perfectly implements these two alternating buckets: the front represents the current bucket ($D$), and the back represents the next bucket ($D + 1$)."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Variable Punch Size (Punch clears a $K \times K$ block)**:
  * *Interviewer Twist*: *"What if Takahashi can punch a $K \times K$ block of walls instead of $2 \times 2$?"*
  * *Solution*: Derive the footprint from placements of an orthogonally accessible square; do not assume a Manhattan-radius formula generalizes the saved guard. There are $\mathcal{O}(K^2)$ distinct possible landing offsets, so a precomputed footprint gives $\mathcal{O}(N \cdot M \cdot K^2)$ transition work. This is an unimplemented extension.

* 🎯 **Curveball 2: Limited Punch Budget ($K$ Punches, Minimize Walk Distance)**:
  * *Interviewer Twist*: *"You have a maximum budget of $K$ punches ($K \le 10$). Find the path with the minimum total walking steps that uses at most $K$ punches."*
  * *Solution*: Clarify whether “steps” means physical footsteps or macro transitions. The saved punch edge hides several physical steps, and previously cleared walls can matter when minimizing footsteps. The position-only reduction needs a fresh proof for that objective. If the interviewer instead specifies independent local transitions plus a punch budget, `(x,y,p)` is a useful state; heap Dijkstra has a logarithmic factor. Do not promise the original linear bound for a changed problem.

* 🎯 **Curveball 3: Reconstructing the Complete Path with Punch Locations**:
  * *Interviewer Twist*: *"Print the exact step-by-step movement path, including where each punch was centered."*
  * *Solution*: Maintain `parent[x][y]` and `move_type[x][y]` (Walk vs Punch). When backtracking from $(N-1, M-1)$ to $(0, 0)$, if `move_type` was Punch from $(px, py)$ to $(cx, cy)$, determine the bounding $2 \times 2$ box containing $(cx, cy)$ and adjacent to $(px, py)$.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach: 0-1 BFS with Deque (Suggested Early-Return Variant)

The function below illustrates the same transitions and adds a goal return after finalization. The authoritative [saved implementation](./solution.cpp) instead empties the entire deque; it is not rewritten by this guide.

```cpp
using namespace std;

int solve_01_bfs(int n, int m, const vector<string>& grid) {
    const int INF = 1e9;
    vector<vector<int>> dist(n, vector<int>(m, INF));
    vector<vector<bool>> done(n, vector<bool>(m, false));
    deque<pair<int, int>> dq;

    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    dist[0][0] = 0;
    dq.push_back({0, 0});

    auto is_valid = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < m;
    };

    while (!dq.empty()) {
        auto [x, y] = dq.front();
        dq.pop_front();

        if (done[x][y]) continue;
        done[x][y] = true;

        if (x == n - 1 && y == m - 1) return dist[x][y];

        // Cost 0: Walk orthogonally to an adjacent empty cell
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (!is_valid(nx, ny) || grid[nx][ny] != '.') continue;
            if (dist[x][y] < dist[nx][ny]) {
                dist[nx][ny] = dist[x][y];
                dq.push_front({nx, ny});
            }
        }

        // Cost 1: Punch a 2x2 wall block and land on any cell in reach
        for (int di = -2; di <= 2; di++) {
            for (int dj = -2; dj <= 2; dj++) {
                if (abs(di) == 2 && abs(dj) == 2) continue; // Exclude corners
                int nx = x + di, ny = y + dj;
                if (!is_valid(nx, ny)) continue;
                if (dist[x][y] + 1 < dist[nx][ny]) {
                    dist[nx][ny] = dist[x][y] + 1;
                    dq.push_back({nx, ny});
                }
            }
        }
    }
    return dist[n - 1][m - 1];
}
```

### Alternative Approach: Dijkstra with Min-Priority Queue

```cpp
using namespace std;

// Standard Dijkstra replacing deque with priority_queue<tuple<int, int, int>, ...>
// Incurs O((NM) log(NM)) time and larger memory allocations
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **0-1 BFS with Deque (Saved Code)** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N \cdot M)$ | Low | **Recommended**. Optimal linear time, no sorting overhead, clean transitions. |
| **Dijkstra Priority Queue** | $\mathcal{O}((N \cdot M) \log(NM))$ | $\mathcal{O}(N \cdot M)$ | Low | Overkill. Unnecessary logarithmic factor on binary weights $\{0, 1\}$. |
| **A* with zero heuristic** | $\mathcal{O}((N \cdot M) \log(NM))$ | $\mathcal{O}(N \cdot M)$ | Moderate | Equivalent to heap Dijkstra. Manhattan distance overestimates punch cost on an open corridor, so it is not an admissible heuristic here. |
| **Dial's Algorithm ($W = 1$)** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N \cdot M)$ | Low–Moderate | Functionally equivalent to 0-1 BFS, but requires managing circular array buckets. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Forgetting to Exclude the Four Diagonal Corners**:
   * *Bug*: Looping `di, dj \in [-2, 2]` without `if (abs(di) == 2 && abs(dj) == 2) continue;`.
   * *Consequence*: This adds unsupported direct edges. A target two rows and two columns away, surrounded by walls, needs more than one punch; the unchecked edge falsely charges one. Free continuations can make a corner reachable with one punch on other grids, but that does not justify a direct edge on every grid.
2. **Pushing Weight-0 Moves to the Back of the Deque**:
   * *Bug*: Writing `dq.push_back({nx, ny})` for both walk moves and punch moves.
   * *Consequence*: Turns the deque into a standard FIFO queue. Distance monotonicity is violated because weight-0 and weight-1 transitions intermix randomly, producing suboptimal paths. Always use `push_front` for weight 0!
3. **Confusing a Punch with a One-Step Move**:
   * *Bug*: Only checking four adjacent destinations for the paid transition.
   * *Consequence*: A cleared square can carry you farther. From `(2,2)`, clearing rows `1..2`, columns `3..4` lets you exit at `(1,4)` for one punch. The saved footprint includes both original walls and roads. A wall-only paid-landing variant can also be correct if it retains free road moves: land on the last original wall in the cleared-square traversal, then walk along its original-open suffix. That is a separate proof, not a required source change.
4. **Marking `done` at Push Time Instead of Pop Time**:
   * *Bug*: Treating first discovery as final and rejecting later improvements, or using a push-time flag with the saved pop-time skip guard.
   * *Consequence*: A cost-one discovery can later improve to zero, as the all-open `2×3` example shows. With the saved guard, marking at push time also skips the cell's first expansion. Finalize at the first unprocessed pop.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **State Space**: The grid has $N \times M$ cells. Each cell is expanded once at its first unprocessed pop. Duplicate pops are skipped before its transition loops.
  * **Walk Transitions**: Each expansion runs four orthogonal-direction iterations.
  * **Punch Transitions**: Each expansion runs 25 offset iterations, skips four corners, and considers 21 candidates including the ineffective center. Boundaries reject more candidates.
  * **Deque Work**: Every successful relaxation inserts one record; constant outgoing work per expanded cell bounds total insertions and duplicate pops by $\mathcal{O}(NM)$.
  * **Total Time**: $\mathcal{O}(N \cdot M)$. No runtime benchmark is claimed.

* **Space Complexity**:
  * **Distance and Done Matrices**: Each has $N \times M$ entries. The source uses 64-bit numeric types; `vector<bool>` is specialized storage, not a guaranteed byte per flag.
  * **Double-Ended Queue (`dq`)**: At most $\mathcal{O}(N \cdot M)$ pending coordinate records, including duplicates.
  * **Total Auxiliary Space**: $\mathcal{O}(N \cdot M)$. Exact bytes depend on container overhead and peak queue occupancy; the input grid is another $\mathcal{O}(NM)$.
