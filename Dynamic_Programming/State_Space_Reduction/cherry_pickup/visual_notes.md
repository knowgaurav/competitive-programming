# Cherry Pickup — Visual Revision Notes & Excalidraw Diagrams

> **LeetCode 741 (Hard)** | **Topic**: Dynamic Programming with State Space Reduction  
> **Target Companies**: Uber (Ride Pooling/Round-Trip Dispatch), Meta (Dual Bot Deduplication), Google (Autonomous Submersibles), Amazon (Kiva Warehouse)

---

## 🎨 Interactive Excalidraw Canvas Links

The diagrams below were crafted directly using the Excalidraw MCP engine. You can click on each live link to open, pan, zoom, or copy into your personal Excalidraw board:

| Diagram | Focus | Direct Excalidraw Link |
| :--- | :--- | :--- |
| **Diagram 1** | **Core Mental Leap & State Space Reduction (4D $\to$ 3D)** | [Open in Excalidraw](https://excalidraw.com/#json=yIVnly3gVuarCAAVFo8lJ,gSipmCZcSycV0KKzJk79qQ) |
| **Diagram 2** | **4-Way Transition Matrix & DP State Machine** | [Open in Excalidraw](https://excalidraw.com/#json=pZjyBU2oUW0v6MPsF23rX,toDBMHni8MxGB-6Iwkse6g) |
| **Diagram 3** | **Why Greedy Fails & FAANG Interview Cheat Sheet** | [Open in Excalidraw](https://excalidraw.com/#json=MKpZB7dWYM07kOmkH-qgW,9cQutct21N8kUfBBt5EDsw) |

---

## 1. The Core Mental Leap (Path Inversion & State Reduction)

### 📌 Visual Architecture
```
Original Problem:
  Leg 1 (Forward): (0, 0) ------------[Right, Down]------------> (N-1, N-1)
  Leg 2 (Return) : (N-1, N-1) ---------[Left, Up]--------------> (0, 0)
                          ⬇ (Time Inversion Symmetry)
Equivalent Formulation:
  Walker 1:        (0, 0) ------------[Right, Down]------------> (N-1, N-1)
  Walker 2:        (0, 0) ------------[Right, Down]------------> (N-1, N-1)
                   (Both move simultaneously at step clock k)
```

🔗 **Interactive Board**: [View Diagram 1 on Excalidraw](https://excalidraw.com/#json=yIVnly3gVuarCAAVFo8lJ,gSipmCZcSycV0KKzJk79qQ)

```mermaid
flowchart TD
    subgraph S1["1. Path Inversion"]
        A["Round Trip: Forward (Down/Right) + Return (Up/Left)"] --> B["Reverse Return Direction: Two Walkers starting at (0,0)"]
    end

    subgraph S2["2. Manhattan Wavefront"]
        B --> C["Both take 1 step per clock tick k"]
        C --> D["r1 + c1 = k  AND  r2 + c2 = k"]
        D --> E["c2 = r1 + c1 - r2"]
    end

    subgraph S3["3. State Compression"]
        E --> F["4D State: (r1, c1, r2, c2) — O(N^4) TLE"]
        F --> G["3D State: (r1, c1, r2) — O(N^3) PASSES!"]
    end

    style S1 fill:#dbe4ff,stroke:#4a9eed
    style S2 fill:#fff3bf,stroke:#f59e0b
    style S3 fill:#d3f9d8,stroke:#22c55e
```

### 📐 The Mathematical Invariant
At any step $k \in [0, 2N - 2]$:
$$\text{Manhattan Distance from }(0,0) = k$$
$$r_1 + c_1 = k \quad \text{and} \quad r_2 + c_2 = k$$
$$r_1 + c_1 = r_2 + c_2 \implies \mathbf{c_2 = r_1 + c_1 - r_2}$$

* **Consequence 1**: We only need to store $3$ parameters: `(r1, c1, r2)`. Column $c_2$ is computed in $\mathcal{O}(1)$.
* **Consequence 2**: Collision condition is trivial:
  $$\text{If } r_1 = r_2 \implies c_1 = c_2 \text{ (They must be on the EXACT same cell!)}$$

---

## 2. DP Transitions & Collision Scoring Matrix

🔗 **Interactive Board**: [View Diagram 2 on Excalidraw](https://excalidraw.com/#json=pZjyBU2oUW0v6MPsF23rX,toDBMHni8MxGB-6Iwkse6g)

```
                       Current State: dp(r1, c1, r2)
                                     │
           ┌─────────────────────────┼─────────────────────────┐
           ▼                         ▼                         ▼                         ▼
      Branch 1: (D, D)          Branch 2: (D, R)          Branch 3: (R, D)          Branch 4: (R, R)
   (r1+1, c1, r2+1)          (r1+1, c1, r2)            (r1, c1+1, r2+1)          (r1, c1+1, r2)
           │                         │                         │                         │
           └─────────────────────────┼─────────────────────────┘
                                     ▼
                      best_next = max( B1, B2, B3, B4 )
                                     │
                                     ▼
                dp[r1][c1][r2] = cherries + best_next
```

### 🍒 Cherry Deduplication Rule
```cpp
int cherries = grid[r1][c1];
if (r1 != r2) {
    cherries += grid[r2][c2]; // Only add walker 2's cell if they are distinct!
}
```

### 🛑 Pruning & Guard Sentinels
- **Out of Bounds**: If any coordinate $r_1, c_1, r_2, c_2 \notin [0, N-1] \implies \text{return } -10^9$.
- **Thorns / Obstacles**: If $grid[r_1][c_1] == -1$ or $grid[r_2][c_2] == -1 \implies \text{return } -10^9$.
- **Why $-10^9$ and NOT $-1$?**
  > If an obstacle branch returned `-1`, picking a cherry on the current cell ($+1$) would produce $1 + (-1) = 0$. The DP algorithm would mistake an impassable death-trap for a valid path yielding 0 cherries! Sentinel must be strictly $< -2N$.

---

## 3. Why Greedy 2-Pass Fails (The Local Optimum Trap)

🔗 **Interactive Board**: [View Diagram 3 on Excalidraw](https://excalidraw.com/#json=MKpZB7dWYM07kOmkH-qgW,9cQutct21N8kUfBBt5EDsw)

### ❌ The Greedy Failure Mode
Consider a grid where Pass 1 greedily takes all cherries along a central diagonal:
```
  [Start] ──> (Picks 5 cherries greedily) ──> [Target]
                                                    │
  [Start] <── (Starved! Cherries wiped out = 0) <───┘
  ───────────────────────────────────────────────────
  Total Collected = 5 + 0 = 5  (SUBOPTIMAL)
```

### ✅ The Simultaneous DP Solution
Both paths coordinate to collect cherries across two disjoint branches:
```
  Path 1: [Start] ──(Upper Loop: 4 cherries)──> [Target]
  Path 2: [Start] ──(Lower Loop: 4 cherries)──> [Target]
  ───────────────────────────────────────────────────
  Total Collected = 4 + 4 = 8  (GLOBALLY OPTIMAL)
```

> **Takeaway**: Individual optimal substructure does not hold for sequentially decomposed paths. The choices are coupled. Simultaneous wavefront DP explores the complete joint state space.

---

## 4. Wavefront Diagonal Stepping (Mental Animation)

Visualize the grid advancing in synchronous diagonal wavefronts:

```
Step k = 0:    (0,0)
Step k = 1:          (0,1)  (1,0)
Step k = 2:                (0,2)  (1,1)  (2,0)
Step k = 3:                      (1,2)  (2,1)
Step k = 4:                            (2,2)
```

At step $k$:
- Walker 1 is on diagonal $r_1 + c_1 = k$
- Walker 2 is on diagonal $r_2 + c_2 = k$
- All subproblems at step $k$ depend **strictly** on states at step $k + 1$ (or step $k - 1$ in bottom-up tabulation).

---

## 5. Rapid Revision Flashcard (30-Second Interview Pitch)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                       CHERRY PICKUP ELEVATOR PITCH                          │
├─────────────────────────────────────────────────────────────────────────────┤
│ 1. EQUIVALENCE: Round trip (0,0)->(N-1,N-1)->(0,0) is identical to TWO      │
│    walkers leaving (0,0) together and arriving at (N-1,N-1) simultaneously. │
│                                                                             │
│ 2. REDUCTION: Since both take 1 step at a time, r1 + c1 = r2 + c2 = k.      │
│    This lets us derive c2 = r1 + c1 - r2, collapsing 4D states to 3D.      │
│                                                                             │
│ 3. TRANSITIONS: 4 simultaneous joint moves: (D,D), (D,R), (R,D), (R,R).     │
│                                                                             │
│ 4. SCORING: If r1 == r2, they share the cell -> add grid[r1][c1] ONCE.      │
│    Otherwise add grid[r1][c1] + grid[r2][c2].                               │
│                                                                             │
│ 5. GUARDS: Return -1e9 on obstacles/bounds so dead ends never propagate.    │
│                                                                             │
│ 6. COMPLEXITY: Time O(N^3), Space O(N^3) [Space optimizes to O(N^2)].       │
│                                                                             │
│ 7. ESCALATION: For K > 2 walkers, DP state explodes -> convert problem to    │
│    Minimum Cost Maximum Flow (MCMF).                                        │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 6. Implementation Reference

```cpp
class Solution {
public:
    int dp[51][51][51];
    int N, M;

    int helper(int r1, int c1, int r2, vector<vector<int>>& grid) {
        int c2 = r1 + c1 - r2;
        
        // Guard 1: Bounds & Obstacles
        if (r1 >= N || c1 >= M || r2 >= N || c2 < 0 || c2 >= M || 
            grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return -1e9;
        }
        
        // Guard 2: Destination Reached
        if (r1 == N - 1 && c1 == M - 1) {
            return grid[r1][c1];
        }

        if (dp[r1][c1][r2] != -1) return dp[r1][c1][r2];

        // Scoring: deduplicate when walkers collide
        int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];

        // 4 Joint Transitions
        int best_next = max({
            helper(r1 + 1, c1,     r2 + 1, grid), // Down,  Down
            helper(r1 + 1, c1,     r2,     grid), // Down,  Right
            helper(r1,     c1 + 1, r2 + 1, grid), // Right, Down
            helper(r1,     c1 + 1, r2,     grid)  // Right, Right
        });

        return dp[r1][c1][r2] = cherries + best_next;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        N = grid.size(); 
        M = grid[0].size();
        memset(dp, -1, sizeof(dp));
        return max(0, helper(0, 0, 0, grid));
    }
};
```
