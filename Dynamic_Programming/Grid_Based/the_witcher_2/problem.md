# The Witcher 2 (Dungeon Game / Minimum Initial Health)

## Problem Summary & Core Pattern
- **Problem**: Given an $N \times M$ grid containing health restoration ($>0$), damage ($<0$), and neutral ($0$) rooms, find the **minimum positive initial health** required at $(0, 0)$ to reach $(N-1, M-1)$ moving only Right and Down, such that health **never drops to $\le 0$ at any moment**.
- **Core Pattern**: **Bottom-Up Backward Dynamic Programming (Reverse Inductive DP / Post-State Min-Requirement)**.
  - **Why Forward DP Fails**: Moving forward creates two competing objectives: maximizing current health vs. minimizing the historical drop. A path with higher current health might have required more initial health earlier. Forward DP lacks optimal substructure.
  - **Why Backward DP Works**: Working backwards from destination $(N-1, M-1)$ to source $(0, 0)$, $dp[i][j]$ defines the exact minimum health required *upon entering* cell $(i, j)$ to survive to the destination.
  - **Recurrence**:
    $$dp[i][j] = \max(1, \min(dp[i+1][j], dp[i][j+1]) - grid[i][j])$$
  - **Base Case**:
    $$dp[N-1][M-1] = \max(1, 1 - grid[N-1][M-1])$$
  - **Result**: $dp[0][0]$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (EV Battery Charge & Regenerative Braking Route Planner)**: "An Uber autonomous electric vehicle (EV) travels from pickup depot $(0, 0)$ to drop-off station $(N-1, M-1)$ moving only East and South. Road segments consume battery on steep uphill climbs (`negative values`) or regenerate battery charge on downhill slopes (`positive values`). The battery must never completely drain to 0% capacity (blackout) at any point during the trip. What is the minimum initial charge (kWh) the vehicle must start with?"
- 🏢 **Meta (Microservice Buffer Pool & Burst Ingress Provisioning)**: "In Meta's streaming infrastructure, data packets traverse a Directed Acyclic Grid of worker nodes from ingress $(0, 0)$ to database sinks $(N-1, M-1)$. Processing steps cause heavy transient memory allocation bursts (`negative values`) or release cached buffers (`positive values`). If the memory buffer pool drops to $\le 0$ at any node, the task crashes with an Out-Of-Memory (OOM) error. Find the minimum initial buffer allocation required at ingress."
- 🔍 **Google (Subsea Optical Fiber Link Laser Power Budget)**: "Laser pulses travel through an $N \times M$ mesh of optical fiber segments and splitters from undersea entry $(0, 0)$ to shore terminal $(N-1, M-1)$. Each segment introduces optical attenuation / dB loss (`negative values`) or amplifies signal through erbium-doped fiber amplifiers (`positive values`). If optical power falls to $\le 0$ dBm anywhere, the signal is corrupted by thermal noise. Determine the minimum laser launch power required."
- 📦 **Amazon (Cold-Chain Drone Delivery Thermal Regulation)**: "An Amazon Prime Air drone delivers temperature-sensitive vaccines across a city grid from facility $(0, 0)$ to clinic $(N-1, M-1)$. Cold fronts and wind tunnels drain active heating elements (`negative values`), while solar exposure sections recharge them (`positive values`). To prevent vaccines from freezing (thermal safety margin $\le 0$), calculate the minimum initial battery charge for the heating pack."

---

## Key Edge Cases to Speak Out Loud
- **Destination Contains Large Health Bonus ($grid[N-1][M-1] > 0$)**: The hero must enter the room alive ($H \ge 1$), so entering requirement is $\max(1, 1 - grid[N-1][M-1]) = 1$. The bonus cannot retroactively save you from dying before entering.
- **Starting Room Contains Large Health Bonus ($grid[0][0] > 0$)**: Even if $grid[0][0] = +1000$, initial health cannot be $\le 0$; the hero must start with at least $1$ HP.
- **Entire Grid is Negative**: Damage compounds monotonically along the path; health required grows continuously with every step.
- **Single Row ($1 \times M$) or Single Column ($N \times 1$)**: Exactly one path exists; requires a clean suffix evaluation from the end.
- **Large Damage Magnitudes ($\pm 10^9$)**: Differences and sums can exceed 32-bit signed integers; using `long long` (`1LL`) prevents integer overflow.

---

## Follow-up Questions (Round 2)
1. **Can we optimize space from $\mathcal{O}(N \times M)$ to $\mathcal{O}(M)$ or $\mathcal{O}(1)$?**
   - *Answer*: Yes. Computing $dp[i][j]$ requires only the row below ($dp[i+1][j]$) and the cell to the right ($dp[i][j+1]$). We can compress to a single 1D array of size $M$ traversed from right to left in $\mathcal{O}(M)$ space. If mutating input is permitted, we can overwrite `grid[i][j]` in-place for $\mathcal{O}(1)$ space.
2. **Can this problem be solved using Binary Search on Answer?**
   - *Answer*: Yes. Initial health is strictly monotonic: if health $H$ allows reaching the destination alive, any $H' > H$ will also succeed. We can binary search $H \in [1, 10^{14}]$ and run a standard forward feasibility reachability check in $\mathcal{O}(N \times M)$ per step. Total time: $\mathcal{O}(N \times M \log(\text{Range}))$.
3. **What if the hero has a maximum health capacity $C$ that caps positive gains?**
   - *Answer*: If health is capped at $C$ ($H = \min(C, H + grid[i][j])$), the reverse additive transition breaks because $\min(C, x)$ is non-invertible. In this case, **Binary Search on Initial Health + Forward DP** (tracking max reachable health capped at $C$) is mandatory and runs in $\mathcal{O}(N \times M \log C)$.
4. **What if movement in all 4 directions is permitted?**
   - *Answer*: Grid DP breaks because paths can form cycles. We combine **Binary Search on Initial Health** with **Dijkstra's Algorithm / Modified BFS** to find if a valid survivable walk exists in $\mathcal{O}(N \cdot M \log(N \cdot M) \log(\text{Range}))$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does standard forward DP from $(0, 0)$ fail to have optimal substructure?**
  - *A*: At cell $(i, j)$, you would need to track two conflicting metrics: (1) cumulative health at $(i, j)$, and (2) minimum health dipped anywhere along the path. A path with high cumulative health might have had a severe initial dip requiring huge starting HP, whereas another path with lower current health had a smooth journey. Neither path strictly dominates the other, breaking the greedy/DP choice. Backward DP resolves this by evaluating only future survival requirements.
- **Q: Why is the transition clamped with $\max(1, \dots)$?**
  - *A*: If a cell has a large positive value ($grid[i][j] = +50$) and the subsequent step only requires $5$ HP, the arithmetic difference is $5 - 50 = -45$. However, the hero cannot exist with negative or zero health; they must enter cell $(i, j)$ with at least $1$ HP.
- **Q: In the boundary loops (last row and last column), why is there only one candidate neighbor?**
  - *A*: On the bottom boundary ($i = N-1$), the hero cannot move Down, only Right. On the right boundary ($j = M-1$), the hero cannot move Right, only Down. Treating them separately avoids out-of-bounds array lookups.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 2D Backward Dynamic Programming ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(N \times M)$ Space - Standard FAANG Solution)
```cpp
int calculateMinimumHP(vector<vector<int>>& dungeon) {
    int n = dungeon.size(), m = dungeon[0].size();
    vector<vector<int>> dp(n, vector<int>(m, 0));

    dp[n - 1][m - 1] = max(1, 1 - dungeon[n - 1][m - 1]);

    for (int i = n - 2; i >= 0; i--)
        dp[i][m - 1] = max(1, dp[i + 1][m - 1] - dungeon[i][m - 1]);
    for (int j = m - 2; j >= 0; j--)
        dp[n - 1][j] = max(1, dp[n - 1][j + 1] - dungeon[n - 1][j]);

    for (int i = n - 2; i >= 0; i--) {
        for (int j = m - 2; j >= 0; j--) {
            int next_min = min(dp[i + 1][j], dp[i][j + 1]);
            dp[i][j] = max(1, next_min - dungeon[i][j]);
        }
    }
    return dp[0][0];
}
```

### Approach 2: 1D Rolling Array Backward DP ($\mathcal{O}(N \times M)$ Time, $\mathcal{O}(M)$ Space - Space-Optimized)
```cpp
int calculateMinimumHPRolling(vector<vector<int>>& dungeon) {
    int n = dungeon.size(), m = dungeon[0].size();
    vector<int> dp(m + 1, 1e9);
    dp[m - 1] = 1;

    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            if (i == n - 1 && j == m - 1) {
                dp[j] = max(1, 1 - dungeon[i][j]);
            } else {
                int next_min = min(dp[j], dp[j + 1]); // dp[j] is bottom, dp[j+1] is right
                dp[j] = max(1, next_min - dungeon[i][j]);
            }
        }
    }
    return dp[0];
}
```

### Approach 3: Binary Search on Initial Health + Forward Reachability ($\mathcal{O}(N M \log(\text{Range}))$ Time, $\mathcal{O}(N M)$ Space)
```cpp
// 1. Binary search HP in range [1, 2e9].
// 2. Run forward DP: max_hp[i][j] = max health arriving at (i,j).
// 3. If max_hp[i][j] <= 0, mark unreachable.
// 4. Return true if max_hp[N-1][M-1] > 0.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Capped Capacity? | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **2D Backward DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(N \times M)$ | ❌ No | Low | **Standard FAANG Interview Solution** |
| **1D Rolling Backward DP** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(M)$ | ❌ No | Low | **Optimal Memory Constraints** |
| **In-Place Mutation** | $\mathcal{O}(N \times M)$ | $\mathcal{O}(1)$ | ❌ No | Low | Embedded systems (mutates input) |
| **Binary Search + Forward DP** | $\mathcal{O}(N M \log R)$ | $\mathcal{O}(N \times M)$ | ✅ **Yes** | Medium | Capped health / Max-capacity variants |

---

## Pitfalls & Code Bugs to Avoid
1. **Executing DP Forward Instead of Backward**:
   - Forward DP cannot determine whether a path requires more initial health or simply has extra accumulated health. Always run backwards from destination.
2. **Missing the `max(1LL, ...)` Floor**:
   - When a cell provides a massive potion boost, `next_cell - grid[i][j]` becomes negative. Entering a room requires at least 1 HP; dropping the floor causes non-positive initial health.
3. **Integer Underflow / Overflow**:
   - Accumulating large negative numbers across a grid can underflow 32-bit signed integers. Use 64-bit integers (`int long long` / `1LL`).
4. **Incorrect Boundary Initialization**:
   - The destination cell must be initialized as $\max(1, 1 - grid[N-1][M-1])$, NOT simply $1 - grid[N-1][M-1]$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \times M)$
  - Every cell in the $N \times M$ grid is processed exactly once with $\mathcal{O}(1)$ basic arithmetic and min/max operations.
- **Space Complexity**: $\mathcal{O}(N \times M)$ Auxiliary Space
  - Storing the 2D DP matrix (compressible to $\mathcal{O}(M)$ auxiliary space using 1D rolling array, or $\mathcal{O}(1)$ in-place).
