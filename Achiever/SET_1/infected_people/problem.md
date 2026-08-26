# Infected People (Rotting Oranges)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times M$ grid where `0` represents an empty cell, `1` represents an uninfected person (fresh), and `2` represents an infected person (rotten). Every minute, any infected person infects 4-directionally adjacent uninfected people. Find the minimum time required for all people to become infected. If some people can never be reached, return `-1`.
- **Core Pattern**: **Multi-Source Breadth-First Search (BFS)**.
  - **Simultaneous Wavefront Propagation**: All initially infected individuals (`2`s) begin transmitting infection concurrently at $t=0$.
  - Enqueue all initial $(r, c)$ coordinates where $\text{grid}[r][c] == 2$, and count total uninfected individuals (`fresh_count`).
  - Process level-by-level (minute-by-minute). For each infected cell, spread to valid adjacent uninfected neighbors (`1`), flip them to `2`, decrement `fresh_count`, and push them into the queue.
  - If `fresh_count == 0` when the queue is exhausted, return the elapsed minutes; otherwise, return `-1`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Emergency Alert Protocol Propagation Across Vehicle Grid)**: "During a severe weather emergency, initial alert signals are triggered simultaneously at multiple regional Uber dispatch hubs ($2$). The alert propagates to adjacent vehicle telematics units ($1$) across a cellular grid every second. Empty cells ($0$) represent dead zones without signal towers. Determine the minimum seconds until all active vehicles receive the emergency protocol, or return $-1$ if isolated zones cannot be reached."
- 🏢 **Meta (Viral Misinformation Exposure Simulation)**: "Meta's Trust and Safety team models the viral propagation of high-risk content starting from multiple seed spammer accounts ($2$) across a localized user coordinate matrix. Every time tick, uninfected neighbor accounts ($1$) are exposed. Calculate the total time ticks until full exposure or flag unreachable user clusters."
- 🔍 **Google (Data Center Server Cluster Firmware Hotfix Rollout)**: "Google Cloud deploys an urgent kernel hotfix across a 2D server rack matrix. Seed master servers ($2$) simultaneously push firmware over direct intra-rack links to neighboring unpatched nodes ($1$) every minute. Empty slots ($0$) contain unpopulated rack bays. Compute the total rollout time to achieve $100\%$ fleet compliance, or return $-1$ if disconnected segments exist."
- 📦 **Amazon (Automated Warehouse Hazard Spread Simulation)**: "Amazon Robotics analyzes hazard spread across grid-based fulfillment center storage aisles. Hazard origin points ($2$) expand to adjacent inventory pods ($1$) per minute. Empty aisles ($0$) block spread. Find the minimum time until all pods are affected or identify unreachable pods."

---

## Key Edge Cases to Speak Out Loud
- **Zero Fresh People (`fresh_count == 0`)**: If the grid contains only `2`s and `0`s (no `1`s), return `0` immediately (0 minutes needed).
- **No Initial Infected People (`2`s) with Fresh People Present (`1`s)**: Infection can never initiate $\to$ return `-1`.
- **Isolated / Walled-Off Person**: A fresh person (`1`) completely enclosed by `0`s (empty cells) or boundaries cannot be reached $\to$ return `-1`.
- **Single Cell Grids ($1 \times 1$)**:
  - `[[0]]` $\to 0$ (no fresh people)
  - `[[1]]` $\to -1$ (cannot be infected)
  - `[[2]]` $\to 0$ (already infected)
- **Multiple Disconnected Components**: Multi-source BFS naturally handles independent clusters in parallel without extra bookkeeping.

---

## Follow-up Questions (Round 2)
1. **What if edge traversal delays / infection times vary between adjacent cells (weighted edges)?**
   - *Answer*: Multi-source BFS only works for uniform weights (weight = 1). For variable edge weights $w \ge 0$, use **Multi-Source Dijkstra's Algorithm** with a Min-Priority Queue initialized with all source nodes at distance 0. Time complexity becomes $\mathcal{O}(NM \log(NM))$.
2. **Can infection spread diagonally (8 directions) or with a decay probability?**
   - *Answer*: For 8 directions, expand `dx` and `dy` arrays to 8 offsets. For probabilistic transmission, simulate Monte Carlo runs or compute transmission probability trees.
3. **How do you solve this in 3D grid space (e.g., multi-story warehouse floors)?**
   - *Answer*: Extend coordinate states to $(x, y, z)$ with 6 directional moves $(\pm 1, 0, 0), (0, \pm 1, 0), (0, 0, \pm 1)$. Time and space complexity remain linear in total cells $\mathcal{O}(X \cdot Y \cdot Z)$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is Multi-Source BFS strictly superior to running Single-Source BFS from each source node?**
  - *A*: Running single-source BFS from each of the $K$ sources takes $\mathcal{O}(K \times NM)$ time. Multi-source BFS initializes the queue with all $K$ sources at once, visiting each cell at most once in optimal $\mathcal{O}(NM)$ total time.
- **Q: Why does DFS fail to find the minimum infection time efficiently?**
  - *A*: DFS explores deep paths first rather than equidistant concentric waves. To find minimum arrival time with DFS, cells would need to be updated and revisited repeatedly across exponential paths, degrading to $\mathcal{O}((NM)!)$.
- **Q: How can we track elapsed time without an auxiliary 2D `time` array?**
  - *A*: Process the queue in levels by capturing `sz = q.size()`. Increment `minutes` only when at least one fresh person is successfully infected in that level. This eliminates extra distance matrix memory.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Multi-Source Level-by-Level BFS In-Place ($\mathcal{O}(NM)$ Time, $\mathcal{O}(NM)$ Space - Optimal)
```cpp
int minTimeToInfect(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    queue<pair<int, int>> q;
    int fresh = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 2) q.push({i, j});
            else if (grid[i][j] == 1) fresh++;
        }
    }

    if (fresh == 0) return 0;
    int minutes = 0;
    int dx[] = {0, 1, 0, -1}, dy[] = {1, 0, -1, 0};

    while (!q.empty()) {
        int sz = q.size();
        bool infected_any = false;

        for (int step = 0; step < sz; step++) {
            auto [x, y] = q.front();
            q.pop();

            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k], ny = y + dy[k];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1) {
                    grid[nx][ny] = 2;
                    fresh--;
                    infected_any = true;
                    q.push({nx, ny});
                }
            }
        }
        if (infected_any) minutes++;
    }

    return (fresh == 0) ? minutes : -1;
}
```

### Approach 2: Multi-Source BFS with Distance Matrix ($\mathcal{O}(NM)$ Time, $\mathcal{O}(NM)$ Space)
```cpp
// Explicitly maintains dist[N][M] matrix initialized to -1.
// Tracks max(dist[i][j]) among all infected cells at the end.
```

### Approach 3: Simulation Round-by-Round ($\mathcal{O}(NM \cdot \text{MaxTime})$ Time, $\mathcal{O}(NM)$ Space)
```cpp
// Repeatedly scans entire grid every minute to find newly infected cells.
// Inefficient: scans all N*M cells on every single tick.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | In-Place Grid | Best Use Case |
|---|---|---|---|---|
| **Multi-Source BFS (Level-by-Level)** | $\mathcal{O}(NM)$ | $\mathcal{O}(NM)$ (queue only) | Yes (modifies values `1` $\to$ `2`) | **FAANG Standard**: Optimal, clean |
| **Multi-Source BFS with Distance Matrix** | $\mathcal{O}(NM)$ | $\mathcal{O}(NM)$ (queue + matrix) | No (preserves input grid) | When input grid is read-only / immutable |
| **Multi-Source Dijkstra** | $\mathcal{O}(NM \log(NM))$ | $\mathcal{O}(NM)$ | Either | Weighted edge delays |
| **Brute Force Tick Scan** | $\mathcal{O}(NM \cdot T)$ | $\mathcal{O}(NM)$ | Yes | Trivial sanity checks |

---

## Pitfalls & Code Bugs to Avoid
1. **Unconditional Minute Increment**: Incrementing `minutes++` at every iteration of the `while(!q.empty())` loop causes an extra minute to be added after the final wave of infections when the queue empties. Only increment when new cells are infected.
2. **Missing `fresh_count == 0` Early Return**: If the grid has no fresh people initially (`fresh == 0`), failing to return `0` immediately can lead to returning incorrect values.
3. **Late Marking of Visited / Infected Nodes**: Marking `grid[nx][ny] = 2` upon popping from the queue rather than immediately upon pushing allows duplicate entries of the same cell into the queue, degrading time complexity.
4. **Boundary Checks**: Forgetting $0 \le nx < N$ and $0 \le ny < M$ checks before grid indexing.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$ — Every grid cell is visited and inserted into the BFS queue at most once.
- **Space Complexity**: $\mathcal{O}(N \times M)$ Auxiliary Space — In the worst-case scenario, the BFS queue holds $\mathcal{O}(N \times M)$ coordinates.
