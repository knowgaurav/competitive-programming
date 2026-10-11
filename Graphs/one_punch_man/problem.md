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
estimate_basis: "0-1 BFS deque mechanics, 2x2 punch obstacle destruction footprint, Chebyshev/Manhattan boundary exclusion, and linear O(N * M) grid traversal"
status: unassessed
last_reviewed:
next_review:
---

# One Punch Man (Stronger Takahashi) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [0-1 BFS](../../Patterns/zero_one_bfs.md)

**Study budget (mentor estimate):** learn 40 min · recall 10 min · timed re-solve 20 min. **This file:** about 10 min to read, included in learning.

| Implemented approach and visual guide | Code reference | Time / auxiliary space, excluding graph storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [0-1 BFS with Deque on 2D Punch Footprint](./solution.cpp) | [solution.cpp](./solution.cpp) | O(N * M) / O(N * M) | 10 min, included in learning |

The complete implementation is in [solution.cpp](./solution.cpp). The company stories below frame the problem in emergency clearing, autonomous robotics, warehouse automated guided vehicles (AGVs), and urban logistics.

> **Source interpretation:** The problem is set on an $N \times M$ grid of open cells (`.`) and obstacle walls (`#`). From $(0, 0)$ to $(N-1, M-1)$, walking orthogonally onto an adjacent open cell costs $0$ punches, while destroying a $2 \times 2$ block of walls allows reaching any cell within a $5 \times 5$ footprint minus the four corner extremes for a cost of $1$ punch. A double-ended queue (`std::deque`) handles 0-cost moves with `push_front` and 1-cost moves with `push_back`, achieving optimal linear time.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"This is a 0-1 shortest path problem on a grid. Moving to an adjacent open cell costs 0 punches, while punching a $2 \times 2$ block of walls lets us reach any cell within a 21-cell neighborhood at cost 1 punch. Because all edge weights are strictly $0$ or $1$, Dijkstra's logarithmic priority queue is an antipattern. Instead, using a double-ended queue (`std::deque`) with `push_front` for cost 0 and `push_back` for cost 1 maintains strictly monotonic distance ordering, solving the problem in optimal $\mathcal{O}(N \cdot M)$ linear time."*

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
  * *Furthermore, candidates often jump to Dijkstra's algorithm because edges have weights 0 and 1. But Dijkstra incurs an unnecessary $\mathcal{O}((NM) \log(NM))$ heap overhead. With only binary weights $\{0, 1\}$, a **0-1 BFS with `std::deque`** achieves true linear $\mathcal{O}(N \cdot M)$ time."*

* **The Core Mental Leap (The 21-Cell Punch Footprint & Deque Mechanics)**:
  * **Invariant 1: The Geometry of a $2 \times 2$ Punch**:
    From current cell $(x, y)$, what cells $(nx, ny)$ can you reach after destroying some $2 \times 2$ block of cells?
    - To punch through an obstacle, the $2 \times 2$ block must touch or be adjacent to your current cell $(x, y)$.
    - A $2 \times 2$ square starting within $\pm 1$ step can cover cells up to distance $|di| \le 2$ and $|dj| \le 2$.
    - However, the four extreme diagonal corners $(x \pm 2, y \pm 2)$ would require a $3 \times 3$ clearing or two separate punches.
    - Therefore, the reachable area from 1 punch is precisely the $5 \times 5$ square centered at $(x, y)$, **excluding the 4 extreme diagonal corners**:
      $$\{ (di, dj) \mid -2 \le di, dj \le 2 \text{ and } (|di| \ne 2 \lor |dj| \ne 2) \}$$
      This gives exactly $25 - 4 = 21$ reachable cells (including the current cell).
  * **Invariant 2: Deque Distance Monotonicity**:
    - Weight 0 edge (normal walk to adjacent `.`): `dq.push_front({nx, ny})`.
    - Weight 1 edge (punch to any of the 20 valid neighbor cells): `dq.push_back({nx, ny})`.
    Because cost 0 states are inserted at the head, the deque always contains vertices with distance $D$ at the front and $D + 1$ at the back. It behaves exactly like a bucketed priority queue with zero sorting overhead!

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

1. **Start Already at Destination ($N = 1, M = 1$)**:
   - *Verbal Script*: *"If the grid is $1 \times 1$, $(0, 0)$ is already $(N-1, M-1)$. The loop terminates immediately and outputs `0` punches."*
2. **Completely Clear Grid (Zero Walls)**:
   - *Verbal Script*: *"If the entire grid contains only `.` cells, normal orthogonal steps explore the entire grid via `push_front`. The algorithm outputs `0` punches without ever triggering a punch transition."*
3. **Destination Cell is a Wall (`town[N-1][M-1] == '#'`)**:
   - *Verbal Script*: *"The destination itself can be a wall! The problem statement allows destroying walls and standing on cleared cells. Because our punch transition evaluates all valid $(nx, ny)$ regardless of whether they are `.` or `#`, we can land directly on the destination cell via a punch at cost `dist + 1`."*
4. **Diagonal Corner Restriction ($|di| == 2 \land |dj| == 2$)**:
   - *Verbal Script*: *"We must strictly exclude the four outer diagonal corners $(\pm 2, \pm 2)$. A $2 \times 2$ square cannot simultaneously touch $(x, y)$ and reach $(x+2, y+2)$ without an extra step."*
5. **Visited / Done Check Upon Deque Pop**:
   - *Verbal Script*: *"Because a cell can be pushed into the back of the deque with cost $D + 1$ and later discovered via a 0-cost open walk and pushed to the front with cost $D$, a cell can appear multiple times in the deque. We must check `if (done[x][y]) continue; done[x][y] = true;` when popping."*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: Why does 0-1 BFS maintain monotonic order in a `std::deque`?
* 🗣️ **Interviewer**: *"In standard BFS with a normal queue, edge weights are all 1. How does putting weight-0 edges at the front and weight-1 edges at the back guarantee that we always pop elements in increasing order of distance?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"At any point during execution, the deque contains elements with at most two distinct distances: $D$ and $D + 1$.*
* *When we pop an element with distance $D$ from the front:
  - If it traverses a 0-cost edge, the neighbor has distance $D + 0 = D$. Pushing it to the **front** keeps it alongside other distance-$D$ elements. It will be popped before any distance-$(D + 1)$ elements!
  - If it traverses a 1-cost edge, the neighbor has distance $D + 1$. Pushing it to the **back** places it behind all distance-$D$ elements.
* *Therefore, the deque is always partitioned into a prefix of $D$ values and a suffix of $D + 1$ values. No element of distance $D + 2$ is ever created until all distance-$D$ elements are exhausted. This guarantees strict monotonicity without any sorting overhead!"*

### Dialogue 2: Why can a punch land on ANY cell in the 21-cell footprint?
* 🗣️ **Interviewer**: *"What if the path to that cell within the $2 \times 2$ square was completely blocked by walls? Can you really jump across walls in 1 punch?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Yes, because a punch destroys **the entire $2 \times 2$ block of walls simultaneously**!*
* *Since all cells in the $2 \times 2$ square become open space `.`, Takahashi can step into the cleared square and walk freely to any cell within that square in 0 punches.*
* *Because $(x, y)$ is adjacent to or inside that cleared area, any cell in the 21-cell footprint can be covered by some valid placement of a $2 \times 2$ punch that borders $(x, y)$."*

### Dialogue 3: Can we push-front a node if its distance is improved?
* 🗣️ **Interviewer**: *"What if a node is already in the deque with distance 3 (from a punch), but later we discover a 0-cost walk that reaches it with distance 2?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"When we discover the 0-cost path, `dist[x][y] < dist[nx][ny]` evaluates to true ($2 < 3$). We update `dist[nx][ny] = 2` and execute `dq.push_front({nx, ny})`!*
* *Now, `{nx, ny}` with distance 2 will be popped and processed first. When the old, stale entry with distance 3 eventually reaches the front of the deque, `if (done[x][y]) continue;` instantly discards it. The algorithm remains 100% correct and optimal."*

### Dialogue 4: How does 0-1 BFS compare with Dial's Algorithm?
* 🗣️ **Interviewer**: *"How does 0-1 BFS relate to Dial's algorithm (Bucket Dijkstra)?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"0-1 BFS is simply Dial's algorithm specialized for maximum edge weight $W = 1$!*
* *Dial's algorithm uses $W + 1$ circular buckets. When $W = 1$, we have two buckets: distance $D$ and distance $D + 1$. A double-ended queue perfectly implements these two alternating buckets: the front represents the current bucket ($D$), and the back represents the next bucket ($D + 1$)."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Variable Punch Size (Punch clears a $K \times K$ block)**:
  * *Interviewer Twist*: *"What if Takahashi can punch a $K \times K$ block of walls instead of $2 \times 2$?"*
  * *Solution*: The punch reach extends to $|di| \le K$ and $|dj| \le K$. The excluded outer boundary corners become any offset $(di, dj)$ where $(|di| + |dj| > 2K - 1)$ or cells that cannot be contained within a single $K \times K$ box touching $(x, y)$. The transition count per cell becomes $\mathcal{O}(K^2)$, retaining $\mathcal{O}(N \cdot M \cdot K^2)$ total time.

* 🎯 **Curveball 2: Limited Punch Budget ($K$ Punches, Minimize Walk Distance)**:
  * *Interviewer Twist*: *"You have a maximum budget of $K$ punches ($K \le 10$). Find the path with the minimum total walking steps that uses at most $K$ punches."*
  * *Solution*: This changes the objective function: walk steps are the primary weight ($w = 1$), punches are a constrained resource ($k \le K$). Model the state space as $(x, y, p)$ where $p$ is punches used. Run standard Dijkstra or 2D DP in $\mathcal{O}(N \cdot M \cdot K)$.

* 🎯 **Curveball 3: Reconstructing the Complete Path with Punch Locations**:
  * *Interviewer Twist*: *"Print the exact step-by-step movement path, including where each punch was centered."*
  * *Solution*: Maintain `parent[x][y]` and `move_type[x][y]` (Walk vs Punch). When backtracking from $(N-1, M-1)$ to $(0, 0)$, if `move_type` was Punch from $(px, py)$ to $(cx, cy)$, determine the bounding $2 \times 2$ box containing $(cx, cy)$ and adjacent to $(px, py)$.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach: 0-1 BFS with Deque (Saved Code Pattern)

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

// Standard Dijkstra replacing std::deque with priority_queue<tuple<int, int, int>, ...>
// Incurs O((NM) log(NM)) time and larger memory allocations
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **0-1 BFS with Deque (Saved Code)** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N \cdot M)$ | Low | **Recommended**. Optimal linear time, no sorting overhead, clean transitions. |
| **Dijkstra Priority Queue** | $\mathcal{O}((N \cdot M) \log(NM))$ | $\mathcal{O}(N \cdot M)$ | Low | Overkill. Unnecessary logarithmic factor on binary weights $\{0, 1\}$. |
| **A* Search with Manhattan Heuristic** | $\mathcal{O}(N \cdot M)$ average | $\mathcal{O}(N \cdot M)$ | Moderate | Great in video game development, but unnecessary for interview grids under $N, M \le 500$. |
| **Dial's Algorithm ($W = 1$)** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N \cdot M)$ | Low–Moderate | Functionally equivalent to 0-1 BFS, but requires managing circular array buckets. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Forgetting to Exclude the Four Diagonal Corners**:
   * *Bug*: Looping `di, dj \in [-2, 2]` without `if (abs(di) == 2 && abs(dj) == 2) continue;`.
   * *Consequence*: Reaching cells at $(\pm 2, \pm 2)$ requires destroying a cell that cannot be part of a single $2 \times 2$ block touching $(x, y)$. Omitting this check allows illegal 2-punch moves to be executed in 1 punch, causing Wrong Answer (WA).
2. **Pushing Weight-0 Moves to the Back of the Deque**:
   * *Bug*: Writing `dq.push_back({nx, ny})` for both walk moves and punch moves.
   * *Consequence*: Turns the deque into a standard FIFO queue. Distance monotonicity is violated because weight-0 and weight-1 transitions intermix randomly, producing suboptimal paths. Always use `push_front` for weight 0!
3. **Restricting Punch Destinations to Obstacles Only**:
   * *Bug*: Adding `if (grid[nx][ny] != '#') continue;` inside the punch loop.
   * *Consequence*: A punch destroys a $2 \times 2$ block, allowing you to traverse through that block to land on an empty cell `.` that was previously blocked. Restricting landings to walls only prevents valid detours.
4. **Marking `done` at Push Time Instead of Pop Time**:
   * *Bug*: Setting `done[nx][ny] = true` when pushing to the deque.
   * *Consequence*: If a node is pushed with cost 1 via a punch and marked done, a subsequent 0-cost open walk cannot update it to cost 0! In 0-1 BFS, you must mark `done[x][y] = true` only upon popping.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **State Space**: The grid has $N \times M$ cells. Each cell is popped from the front of the deque at most once when its minimal distance is finalized.
  * **Walk Transitions**: For each popped cell, we inspect at most 4 orthogonal neighbors ($\mathcal{O}(1)$).
  * **Punch Transitions**: For each popped cell, we inspect $21$ neighbor cells within the $5 \times 5$ subgrid ($\mathcal{O}(1)$).
  * **Total Transitions per Cell**: At most $4 + 21 = 25$ constant operations.
  * **Total Time**: $\mathcal{O}(25 \cdot N \cdot M) = \mathcal{O}(N \cdot M)$ operations. For $N, M \le 500$ ($2.5 \times 10^5$ cells), this executes in $\approx 20\text{ ms}$, effortlessly within typical $2.0\text{ s}$ limits.

* **Space Complexity**:
  * **Distance Matrix (`dist`)**: Size $N \times M$: $500 \times 500 \times 8\text{ bytes} \approx 2\text{ MB}$.
  * **Visited Matrix (`done`)**: Size $N \times M$: $500 \times 500 \times 1\text{ byte} \approx 0.25\text{ MB}$.
  * **Double-Ended Queue (`dq`)**: Contains at most $\mathcal{O}(N \cdot M)$ pending coordinate pairs: $\approx 2.5 \times 10^5 \times 16\text{ bytes} \approx 4\text{ MB}$.
  * **Total Auxiliary Space**: $\mathcal{O}(N \cdot M)$ total RAM ($\approx 6.5\text{ MB}$), well within typical $256\text{ MB}$ memory limits.
