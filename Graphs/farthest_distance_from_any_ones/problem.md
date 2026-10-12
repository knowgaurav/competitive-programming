---
title: "Farthest Distance from Any 1's (As Far from Land as Possible)"
aliases:
  - "As Far from Land as Possible"
  - "Farthest Distance from Any 1s"
  - "Max Distance to Closest 1"
  - "Multi-Source BFS Grid Radius"
type: problem
topic: graphs
patterns:
  - multi_source_bfs
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/multi_source_bfs
note_read_min: 8
first_learn_min: 35
recall_min: 10
solve_min: 20
estimate_basis: "Multi-source BFS grid traversal, queue-level concentric expansion, in-place visited marking, and max-min isolation invariant"
status: unassessed
last_reviewed:
next_review:
---

# Farthest Distance from Any 1's (As Far from Land as Possible) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md)

**Study budget (mentor estimate):** learn 35 min · recall 10 min · timed re-solve 20 min. **This file:** about 8 min to read, included in learning.

| Approach | Implementation | Time | Auxiliary Space | Key Invariant |
| :--- | :--- | :--- | :--- | :--- |
| **Multi-Source BFS (Optimal)** | `maxDistance()` in [solution.cpp](./solution.cpp) | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | Seed all `1`s at $t=0$; concentric wavefront layer count gives max-min distance |

The complete source code is available in [solution.cpp](./solution.cpp).

---

> **Quick Pitch (Say this out loud before you code)**:
> *"The problem asks for a water cell (0) that is farthest from any land cell (1). Grammatically and mathematically, distance from a point to a set of points is defined as the distance to the NEAREST point in that set. Therefore, this is a Max-Min problem: we want $\max_{0 \text{ cells}} \min_{1 \text{ cells}} \text{dist}(0, 1)$! Instead of running BFS from every single 0, we flip the perspective: push all 1s simultaneously into a BFS queue at time $t=0$. Concentric wavefronts expand outward layer by layer across the grid. The very last 0 reached is the most isolated water cell, and its BFS layer index gives the maximum distance in optimal $\mathcal{O}(N \times M)$ time and space."*

---

## 1. Problem Summary & The "Aha!" Moment

### Problem in Plain English
You are given an $N \times M$ grid containing only `0`s (water / empty cells) and `1`s (land / source cells). 
Find a water cell (`0`) such that its Manhattan distance $|r_1 - r_2| + |c_1 - c_2|$ to the **nearest** land cell (`1`) is maximized, and return this maximum distance.
If the grid contains no land cells or no water cells (i.e., all `0`s or all `1`s), return `-1`.

---

### The Interviewer's Trap: The Grammatical Trap of "Farthest from Any 1"

* 🗣️ **Interviewer**: *"The problem says 'find the farthest distance from ANY 1'. Doesn't that mean for each 0, we find the farthest 1 from it, and take the maximum over all 0s?"*

* 🧑‍💻 **The Real-Talk Pro Answer**: *"No! That naive interpretation ($\max_0 \max_1 d(0, 1)$) completely breaks the intended semantics!*
  
  *Consider a concrete real-world analogy: if someone asks, **'Which city is farthest from any hospital?'**, do you measure the distance to the hospital in another country 5,000 miles away? Of course not! If there is a hospital right across your street (distance = 100 meters), you are NOT far from a hospital! Your true distance to 'any hospital' is your distance to your **closest** hospital.*
  
  *Let's see the counterexample on a grid:*
  ```text
  [ 1 ,  0 ,  0 ]
  [ 0 ,  0 ,  0 ]
  [ 0 ,  1 ,  0 ]   <- Look at water cell (2, 2)
  ```
  *Water cell $(2, 2)$ has a land cell $(2, 1)$ right next to it with distance $|2-2| + |2-1| = 1$.*
  *If you naively computed the 'farthest 1', you would pair $(2, 2)$ with $(0, 0)$ at distance $|2-0| + |2-0| = 4$. But $(2, 2)$ is NOT isolated—it has land touching its boundary!*
  
  *Therefore, grammatically and mathematically:*
  $$\text{Distance from cell } u \text{ to the set of 1s} = \min_{v \in \text{Ones}} \text{dist}(u, v)$$
  *And our goal is to find the most isolated water cell:*
  $$\text{Max-Min Isolation} = \max_{u \in \text{Zeros}} \left( \min_{v \in \text{Ones}} \text{dist}(u, v) \right)$$
  *The naive $\max \max$ interpretation is trivial (it would simply pick opposite corners), whereas $\max \min$ is the true algorithmic challenge."*

---

### The Core Mental Leap: Multi-Source Concentric Wavefronts
If we run a separate BFS from each of the $K$ water cells, each traversal takes $\mathcal{O}(NM)$ time, exploding to $\mathcal{O}(K \cdot NM) \approx \mathcal{O}((NM)^2)$, which times out on $N, M = 100$.

**The Reversal Trick**:
Instead of searching from each `0` toward the `1`s, start from **all `1`s simultaneously**!
1. At $t = 0$, push all `1` coordinates into a FIFO queue.
2. At each time tick $t = 1, 2, 3, \dots$, pop all cells in the current layer and push their unvisited 4-directional water neighbors (`0`), flipping them to `1` in-place.
3. Because BFS traverses in non-decreasing order of edge count, the first time a water cell is reached by the wavefront, it is reached by its **closest** land cell!
4. The last layer processed before the queue empties corresponds to the water cell whose closest land cell was at the maximum possible distance. That final layer number is the answer!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Autonomous Vehicle Fleet Dead-Zone Mapping)**:
  > *"Uber operates a fleet of autonomous vehicles across a city grid. Fast-charging stations are located at specific grid intersections (`1`). Unoccupied pickup zones (`0`) need to be evaluated for range anxiety: find the pickup zone that is farthest from its nearest charging hub so emergency mobile battery vans can be stationed there."*

* 🏢 **Meta (Data Center Thermal Hotspot Isolation)**:
  > *"In a high-density hyperscale data center, liquid cooling units are positioned at rack coordinates (`1`). Uncooled compute servers (`0`) conduct heat to adjacent racks. Determine the compute rack that is maximally isolated from any liquid cooling unit to install auxiliary heat exchangers."*

* 🔍 **Google (Autonomous Drone Radar Blind-Spot Route Planning)**:
  > *"Alphabet Wing delivers packages across suburban airspace represented as a 2D matrix. Radar observation towers operate at positions marked `1`. Delivery drones need to test stealth communications in the quietest corridor: find an unmonitored zone (`0`) whose distance to the nearest radar tower is maximized."*

* 📦 **Amazon (Automated Fulfillment Center Robotic Charging Rebalance)**:
  > *"Inside an Amazon robotics fulfillment facility, mobile drive units ferry inventory pods. Automatic inductive charging plates are installed at cells marked `1`. Find the storage bay (`0`) with the longest traversal distance to its closest charging plate to evaluate worst-case battery drain."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **All 1s (No Water / 0s in the Grid)**:
   - *Behavior*: There are no water cells to evaluate.
   - *Verbal Check*: *"If the count of zeros is 0, no water cell exists. The problem specifies returning `-1`. We check `zeroCount == 0` immediately after our initial scan."*
2. **All 0s (No Land / 1s in the Grid)**:
   - *Behavior*: There are no land cells to emit a wavefront; the queue starts empty.
   - *Verbal Check*: *"If `q.empty()` after scanning, no land cell exists. We return `-1`."*
3. **Single Cell Grid ($1 \times 1$)**:
   - `[[0]]` $\to$ No 1s present $\to$ returns `-1`.
   - `[[1]]` $\to$ No 0s present $\to$ returns `-1`.
   - Both degenerate single-cell cases are handled cleanly by the guard `if (q.empty() || zeroCount == 0) return -1;`.
4. **Checkerboard / Alternating Grid**:
   - Every 0 is adjacent to at least one 1. The maximum distance is `1`.
5. **Single 1 at One Corner**:
   - Example: $N \times M$ grid with only $(0, 0) = 1$. The farthest cell is the opposite corner $(N-1, M-1)$ with distance $(N-1) + (M-1)$. The wavefront smoothly expands to the opposite corner in $N + M - 2$ layers.

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why do you mark cells as visited `grid[nr][nc] = 1` when pushing them into the queue rather than when popping them?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Marking at push time is the single most critical guard in grid BFS! If two cells in layer $k$ share the same unvisited neighbor in layer $k+1$, and we only mark on pop, both cells will see that neighbor as unvisited and push it into the queue. This causes exponential duplicate enqueuing ($\mathcal{O}(4^{NM})$), blowing up memory and causing TLE/MLE. Marking at push time guarantees every cell enters the queue exactly once."*

---

* 🗣️ **Interviewer**: *"Could you solve this without modifying the input grid in-place?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Yes. If the interviewer or production environment requires immutability, we allocate an auxiliary 2D boolean array `visited[N][M]` or a distance matrix `dist[N][M]`. That preserves the original grid at the cost of $\mathcal{O}(N \times M)$ extra memory. In an interview, I always ask: 'May I mutate the input grid in-place to save space, or should I allocate a separate visited array?'"*

---

* 🗣️ **Interviewer**: *"Can we solve this using Dynamic Programming instead of BFS?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Yes! Because Manhattan distance allows only 4 cardinal moves, we can compute the shortest distance to a 1 using two 2D DP passes:
  1. **Pass 1 (Top-Left to Bottom-Right)**: Look at the top and left neighbors:
     `dp[r][c] = min(dp[r][c], min(dp[r-1][c], dp[r][c-1]) + 1)`
  2. **Pass 2 (Bottom-Right to Top-Left)**: Look at the bottom and right neighbors:
     `dp[r][c] = min(dp[r][c], min(dp[r+1][c], dp[r][c+1]) + 1)`
  Both Multi-Source BFS and Two-Pass DP achieve $\mathcal{O}(NM)$ time. BFS is usually faster to write during an interview and naturally generalizes to arbitrary non-grid graph structures."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

1. **Curveball 1: Impassable Obstacles / Water Barriers**:
   - *Scenario*: Grid now has three values: `0` (water), `1` (land), and `2` (impassable mountain/wall).
   - *Resolution*: Multi-source BFS still applies! When checking neighbors, only allow transition if `grid[nr][nc] == 0`. Cells marked `2` are simply ignored. If some water cells are partitioned behind walls and never reached, their distance remains $\infty$ or unreachable.
2. **Curveball 2: Variable Terrain Costs (Weighted Edges)**:
   - *Scenario*: Moving into cell $(r, c)$ incurs variable transit cost $W[r][c] \ge 1$.
   - *Resolution*: Unit-step BFS no longer guarantees shortest paths. Upgrade to **Multi-Source Dijkstra**: initialize a min-priority queue with all land cells at distance 0. Time complexity becomes $\mathcal{O}(NM \log(NM))$.
3. **Curveball 3: 8-Directional Movement (Chebyshev Distance)**:
   - *Scenario*: Movement is allowed diagonally as well as orthogonally.
   - *Resolution*: Expand direction arrays from 4 offsets to 8 offsets: `dr = {-1, -1, -1, 0, 0, 1, 1, 1}` and `dc = {-1, 0, 1, -1, 1, -1, 0, 1}`. Complexity remains $\mathcal{O}(NM)$.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (C++17 / Universal)
```cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int maxDistance(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    queue<pair<int, int>> q;
    int zeroCount = 0;

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (grid[r][c] == 1) q.push({r, c});
            else zeroCount++;
        }
    }

    if (q.empty() || zeroCount == 0) return -1;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int maxDist = -1;

    while (!q.empty()) {
        int sz = q.size();
        maxDist++;

        while (sz--) {
            pair<int, int> curr = q.front();
            int r = curr.first, c = curr.second;
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] == 0) {
                    grid[nr][nc] = 1; // Mark visited immediately
                    q.push({nr, nc});
                }
            }
        }
    }

    return maxDist;
}
```

### Approach Trade-off Comparison

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | Interview Pick |
| :--- | :--- | :--- | :--- | :--- |
| **Naive BFS from every 0** | $\mathcal{O}((NM)^2)$ | $\mathcal{O}(NM)$ | Low | ❌ Brute force; TLE on $N, M \ge 50$ |
| **Two-Pass Dynamic Programming** | $\mathcal{O}(NM)$ | $\mathcal{O}(1)$ in-place | Medium | ⚠️ Great for $\mathcal{O}(1)$ memory follow-up |
| **Multi-Source BFS (Recommended)** | $\mathcal{O}(NM)$ | $\mathcal{O}(NM)$ | Low / Standard | ✅ **Standard FAANG recommendation** |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Initializing `maxDist = 0` instead of `-1`**:
   - The queue initially holds layer 0 (the 1s themselves).
   - If you increment `maxDist++` on the first iteration where the queue contains the 1s, `maxDist` starts at `0`. When BFS finishes, it accurately represents the number of edge steps away from land.
   - If initialized to `0` and incremented after the inner loop, it will be off by one. Starting at `-1` before the `sz` loop aligns `maxDist` with the true layer index.
2. **Forgetting to check for all-1 or all-0 grids**:
   - If the grid has only 1s, the queue processes layer 0, pops all 1s, and terminates without pushing any neighbors, mistakenly returning `0` instead of `-1`!
   - Always verify `zeroCount > 0` and `!q.empty()` up front.
3. **Double Counting Due to Late Visited Marking**:
   - As explained in Section 4, failing to flip `grid[nr][nc] = 1` immediately before pushing into the queue causes massive redundant enqueuing.

---

## 8. Complexity in Plain English

* **Time Complexity**: $\mathcal{O}(N \times M)$
  - Scanning the grid initially touches each cell once: $\mathcal{O}(NM)$.
  - In BFS, each cell enters the queue at most once and is popped once. For each cell, exactly 4 cardinal neighbors are checked: $4 \times NM$ transitions.
  - Overall operations: $\approx 5 \times N \times M \implies \mathcal{O}(N \times M)$.
  - For $N, M = 100$, total operations $\approx 50,000$, executing in under $2$ milliseconds in C++.

* **Space Complexity**: $\mathcal{O}(N \times M)$
  - Auxiliary queue stores coordinates of cells on the wavefront. In the worst case (e.g. diagonal wavefront across the grid), the queue holds at most $\mathcal{O}(N \times M)$ elements.
  - For $100 \times 100$ cells, each coordinate pair takes $8$ bytes $\implies \approx 80 \text{ KB}$ RAM, which is negligible.
