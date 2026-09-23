# Cherry Pickup — Visual Revision Notes

> **LeetCode 741 (Hard)** | **Pattern**: Dynamic Programming with State Space Reduction  
> **Target Companies**: Uber (Ride Pooling/Round-Trip Dispatch), Meta (Dual Crawler Deduplication), Google (Subsea AUV Telemetry), Amazon (Kiva Warehouse)

---

## 1. The Core Mental Leap (Path Inversion & 4D $\to$ 3D Reduction)

![Diagram 1: Core Mental Leap & State Space Reduction](./assets/diagram1_core_mental_leap.svg)

### 📌 Core Intuitions
1. **Time-Inversion Symmetry**:
   - Walking from $(N-1, N-1) \to (0, 0)$ via `[Up, Left]` is mathematically identical to a **second agent** starting at $(0, 0)$ and walking to $(N-1, N-1)$ via `[Down, Right]` at the exact same time.
2. **Manhattan Wavefront Synchrony**:
   - Both agents start at $t=0$ at $(0, 0)$ and advance $1$ cell per clock tick $k$.
   - At step $k$, both must lie on diagonal $r + c = k$:
     $$r_1 + c_1 = r_2 + c_2 = k \implies \mathbf{c_2 = r_1 + c_1 - r_2}$$
3. **State Compression**:
   - Eliminating $c_2$ shrinks the state space from $\mathcal{O}(N^4)$ down to $\mathcal{O}(N^3)$ (`(r1, c1, r2)`).
4. **Collision Rule**:
   - If $r_1 == r_2 \implies c_1 == c_2$ (same cell!). Collect $grid[r_1][c_1]$ **once**.
   - If $r_1 \ne r_2$: Collect both $grid[r_1][c_1] + grid[r_2][c_2]$.

---

## 2. DP Transitions: 4 Joint Moves & Guard Sentinels

![Diagram 2: DP Transitions & 4 Joint Moves](./assets/diagram2_dp_transitions.svg)

### ⚡ 4 Simultaneous Branches
At each state `(r1, c1, r2)`:
```
Walker 1 Move    Walker 2 Move    Next Recursive Call
───────────────────────────────────────────────────────────────────────
Down (+1, 0)     Down (+1, 0)     helper(r1 + 1, c1,     r2 + 1, grid)
Down (+1, 0)     Right (0, +1)    helper(r1 + 1, c1,     r2,     grid)
Right (0, +1)    Down (+1, 0)     helper(r1,     c1 + 1, r2 + 1, grid)
Right (0, +1)    Right (0, +1)    helper(r1,     c1 + 1, r2,     grid)
```

### 🛑 Why the Guard Sentinel MUST Be $-10^9$ (Never $-1$)
```cpp
if (r1 >= N || c1 >= M || r2 >= N || c2 < 0 || c2 >= M || 
    grid[r1][c1] == -1 || grid[r2][c2] == -1) {
    return -1e9;
}
```
* **The Trap**: If an obstacle returns `-1`, picking a cherry on the current cell ($+1$) yields $1 + (-1) = 0$. The DP algorithm will mistake a dead-end/thorn for a valid path yielding 0 cherries!
* **The Fix**: Sentinel must be negative infinity ($-10^9$) so `max()` immediately suppresses invalid branches.

---

## 3. Why Greedy 2-Pass Fails & Interview Cheat Sheet

![Diagram 3: Why Greedy Fails & FAANG Interview Cheat Sheet](./assets/diagram3_why_greedy_fails.svg)

### ❌ The Greedy 2-Pass Trap
```
Pass 1 (Greedy):  (0,0) ======[picks 5 cherries]======> (N-1,N-1)
                                                               │
Pass 2 (Return):  (0,0) <======[starved/blocked = 0]<──────────┘
───────────────────────────────────────────────────────────────
Result: 5 + 0 = 5 cherries (SUBOPTIMAL)
```
* Taking the greedy optimal forward path clears cherries and blocks pathways needed for the return leg.
* The two legs are **coupled** — they must be solved **simultaneously** using cooperative dynamic programming to achieve the true global maximum ($4 + 4 = 8$).

---

## 4. Wavefront Diagonal Stepping (Mental Animation)

```
Step k = 0:    (0,0)
Step k = 1:          (0,1)  (1,0)
Step k = 2:                (0,2)  (1,1)  (2,0)
Step k = 3:                      (1,2)  (2,1)
Step k = 4:                            (2,2)
```

* Both walkers always share the exact same diagonal step $k$.
* Subproblems at step $k$ depend **strictly** on states at step $k + 1$ (memoization) or step $k - 1$ (space-optimized tabulation).

---

## 5. 30-Second Interview Elevator Pitch

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                       CHERRY PICKUP ELEVATOR PITCH                          │
├─────────────────────────────────────────────────────────────────────────────┤
│ 1. EQUIVALENCE: Round trip (0,0)->(N-1,N-1)->(0,0) is identical to TWO      │
│    walkers leaving (0,0) together and arriving at (N-1,N-1) simultaneously. │
│                                                                             │
│ 2. REDUCTION: Both take 1 step at a time, so r1 + c1 = r2 + c2 = k.         │
│    Deriving c2 = r1 + c1 - r2 collapses 4D states to 3D O(N^3).             │
│                                                                             │
│ 3. TRANSITIONS: 4 simultaneous joint moves: (D,D), (D,R), (R,D), (R,R).     │
│                                                                             │
│ 4. SCORING: If r1 == r2, they share cell -> add grid[r1][c1] ONCE.         │
│    Otherwise add grid[r1][c1] + grid[r2][c2].                               │
│                                                                             │
│ 5. SENTINEL: Return -1e9 on obstacles/bounds (never -1, avoids 1 + -1 = 0). │
│                                                                             │
│ 6. ESCALATION: For K > 2 walkers, DP blows up -> use Min-Cost Max-Flow.     │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 6. Complete Clean Implementation

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int dp[51][51][51];
    int N, M;

    int helper(int r1, int c1, int r2, vector<vector<int>>& grid) {
        int c2 = r1 + c1 - r2;
        
        // Guard 1: Out of bounds or thorn (-1)
        if (r1 >= N || c1 >= M || r2 >= N || c2 < 0 || c2 >= M || 
            grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return -1e9;
        }
        
        // Guard 2: Destination reached
        if (r1 == N - 1 && c1 == M - 1) {
            return grid[r1][c1];
        }

        if (dp[r1][c1][r2] != -1) return dp[r1][c1][r2];

        // Scoring: credit shared cell once
        int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];

        // 4 joint transitions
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
