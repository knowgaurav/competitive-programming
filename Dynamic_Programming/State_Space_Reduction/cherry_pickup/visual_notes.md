# Cherry Pickup — Visual Revision Notes

> **LeetCode 741 (Hard)** | **Pattern**: Dynamic Programming with State Space Reduction  
> **Target Companies**: Uber (Ride Pooling/Round-Trip Dispatch), Meta (Dual Crawler Deduplication), Google (Subsea AUV Telemetry), Amazon (Kiva Warehouse)

---

## 1. The Core Mental Leap (Path Inversion & 4D $\to$ 3D Reduction)

![Diagram 1: Core Mental Leap & State Space Reduction](./assets/diagram1_core_mental_leap.svg)

### 📌 Core Intuitions
1. **Time-Inversion Symmetry**:
   - Walking from $(N-1, N-1) \to (0, 0)$ via `[Up, Left]` is mathematically equivalent to a **second agent** starting at $(0, 0)$ and walking to $(N-1, N-1)$ via `[Down, Right]` at the exact same time.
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

| Walker 1 Move | Walker 2 Move | Next Recursive State |
| :--- | :--- | :--- |
| **Down** (+1, 0) | **Down** (+1, 0) | `helper(r1 + 1, c1, r2 + 1, grid)` |
| **Down** (+1, 0) | **Right** (0, +1) | `helper(r1 + 1, c1, r2, grid)` |
| **Right** (0, +1) | **Down** (+1, 0) | `helper(r1, c1 + 1, r2 + 1, grid)` |
| **Right** (0, +1) | **Right** (0, +1) | `helper(r1, c1 + 1, r2, grid)` |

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

## 3. Why Greedy 2-Pass Fails & FAANG Cheat Sheet

![Diagram 3: Why Greedy Fails & FAANG Interview Cheat Sheet](./assets/diagram3_why_greedy_fails.svg)

### ❌ The Greedy 2-Pass Failure Mode
* Taking the greedy optimal forward path clears cherries and blocks pathways needed for the return leg.
* The two legs are **coupled** — they must be solved **simultaneously** using cooperative dynamic programming to achieve the true global maximum.

### 💼 Big Tech Interview Storylines
* 🚗 **Uber**: Dual-shift commuter carpool picking up morning riders to financial center and evening riders returning to residential hub without double-crediting shared routes.
* 🏢 **Meta**: Parallel web scraper bots extracting unique ranking signals from a dependency DAG while deduplicating identical documents.
* 🔍 **Google**: Autonomous underwater submersibles (AUVs) coordinating to harvest telemetry nodes in hazardous volcanic vent fields.
* 📦 **Amazon**: Warehouse Kiva robot round-trip fulfillment route from dispatch dock to storage racks.

---

## 4. Wavefront Diagonal Stepping & Space Optimization

![Diagram 4: Wavefront Diagonal Stepping & Space Optimization](./assets/diagram4_wavefront_stepping.svg)

### 🌊 Diagonal Wavefront Execution
* Both walkers always share the exact same diagonal step $k \in [0, 2N - 2]$.
* **Subproblem Dependency**: Any cell at diagonal $k$ depends **strictly** on decisions at diagonal $k + 1$ (memoization) or diagonal $k - 1$ (tabulation).
* **Space Compression ($\mathcal{O}(N^3) \to \mathcal{O}(N^2)$)**:
  * Since step $k$ only needs values from step $k - 1$, the 3D table `dp[k][r1][r2]` compresses into a rolling 2D table `dp[r1][r2]`, reducing auxiliary space to $\mathcal{O}(N^2)$.

---

## 5. Rapid Revision Flashcard (30-Second Interview Pitch)

![Flashcard: 30-Second Rapid Interview Pitch](./assets/diagram5_interview_flashcard.svg)

| # | Pillar | Core Concept & Invariant | What to Say Out Loud to Interviewer |
| :-: | :--- | :--- | :--- |
| **1** | **Path Inversion** | Time-reversal symmetry | *"The round trip $(0,0) \to (N-1,N-1) \to (0,0)$ is mathematically identical to two walkers leaving $(0,0)$ simultaneously moving Right and Down."* |
| **2** | **State Space Reduction** | Manhattan distance invariant | *"Both take 1 step per clock tick, so $r_1 + c_1 = r_2 + c_2 = k$. Deriving $c_2 = r_1 + c_1 - r_2$ shrinks the 4D state space to 3D $\mathcal{O}(N^3)$."* |
| **3** | **Joint Transitions** | 4 coupled combinations | *"At each step, we explore 4 joint moves: `(D,D)`, `(D,R)`, `(R,D)`, `(R,R)` and take the maximum."* |
| **4** | **Collision Scoring** | Cell deduplication | *"If $r_1 == r_2$ (which forces $c_1 == c_2$), both occupy the same cell, so credit the cherry once. Otherwise add both."* |
| **5** | **Guard Sentinel** | $-\infty$ dead-end clamping | *"Return $-10^9$ for obstacles/bounds. We never use $-1$ because $1 + (-1) = 0$ would trick DP into thinking a thorn is a valid path with 0 cherries."* |
| **6** | **Escalation** | $K$-agents $\implies$ MCMF | *"For $K > 2$ simultaneous agents, DP blows up to $\mathcal{O}(N^{K+1})$, so we transform the grid into a Min-Cost Max-Flow (MCMF) network."* |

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
