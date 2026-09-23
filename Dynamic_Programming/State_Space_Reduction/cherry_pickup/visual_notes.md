# Cherry Pickup — Visual Revision Notes

> **LeetCode 741 (Hard)** | **Pattern**: Dynamic Programming with State Space Reduction  
> **Target Companies**: Uber (Round-Trip Driver Pooling), Meta (Dual Web Crawler Indexing), Google (AUV Sensor Swarms), Amazon (Kiva Warehouse Routing)

---

## 1. The Core Mental Leap (Two Friends Walking in Lockstep)

![Diagram 1: Core Mental Leap & State Space Reduction](./assets/diagram1_core_mental_leap.svg)

### 💡 The "Aha!" Intuition
1. **The Round-Trip Nightmare**:
   - Simulating 1 walker going $(0,0) \to (N-1, N-1)$ and then walking back $(N-1, N-1) \to (0,0)$ is a nightmare because **the forward trip mutates the board**. Eaten cherries turn to 0, which destroys the optimal substructure needed for Dynamic Programming.
2. **The Magic Twist (Time Reversal)**:
   - Walking **backward** from Finish to Start using `[Up, Left]` is physically identical to a **second friend** walking **forward** from Start to Finish using `[Down, Right]`.
3. **The Genius Model**:
   - Spawn **two friends (🔵 Friend A and 🟣 Friend B)** starting together at $(0,0)$ at time $t=0$.
   - Both advance side-by-side toward $(N-1, N-1)$ taking 1 step per second.
   - **The board NEVER changes!** Cherries stay where they are, and we solve the entire problem in a single, beautiful forward pass.

---

## 2. DP Transitions: 4 Joint Moves & The Cherry Rule

![Diagram 2: DP Transitions & 4 Joint Moves](./assets/diagram2_dp_transitions.svg)

### ⚡ 4 Simultaneous Combinations
At each clock tick, both friends take 1 step:
* Friend A has 2 choices: `[Down]` or `[Right]`
* Friend B has 2 choices: `[Down]` or `[Right]`
* Together, they create **$2 \times 2 = 4$ joint branches**:

| Branch | Friend A Move | Friend B Move | Next DP State Call |
| :---: | :---: | :---: | :--- |
| **#1** | **Down** (+1, 0) | **Down** (+1, 0) | `helper(r1 + 1, c1, r2 + 1, grid)` |
| **#2** | **Down** (+1, 0) | **Right** (0, +1) | `helper(r1 + 1, c1, r2, grid)` |
| **#3** | **Right** (0, +1) | **Down** (+1, 0) | `helper(r1, c1 + 1, r2 + 1, grid)` |
| **#4** | **Right** (0, +1) | **Right** (0, +1) | `helper(r1, c1 + 1, r2, grid)` |

$$\mathbf{best\_next = \max(Branch_1, Branch_2, Branch_3, Branch_4)}$$

### 🍒 The Cherry Sharing Rule
* **Different Cells ($r_1 \ne r_2$)**: Both friends collect their separate cherries:
  $$\text{cherries} = grid[r_1][c_1] + grid[r_2][c_2] \quad \implies \text{Collect 2 🍒}$$
* **Collision on Same Cell ($r_1 == r_2$)**: Only one cherry exists on the ground — you can't eat it twice:
  $$\text{cherries} = grid[r_1][c_1] \quad \implies \text{Collect 1 🍒}$$

### 🛑 Why the Thorn Sentinel MUST Be $-10^9$ (Never $-1$)
```cpp
if (r1 >= N || c1 >= M || r2 >= N || c2 < 0 || c2 >= M || 
    grid[r1][c1] == -1 || grid[r2][c2] == -1) {
    return -1e9; // Negative Infinity
}
```
* **The Coding Trap**: If an obstacle returns `-1`, picking a cherry ($+1$) yields:
  $$1 + (-1) = 0 \text{ cherries}$$
  The algorithm mistakenly thinks a lethal thorn is a valid path that safely collected 0 cherries!
* **The Fix**: Return $-\infty$ ($-10^9$). Any path touching a thorn is immediately incinerated by `max()`.

---

## 3. Why Greedy Fails (The Selfish Walker Trap)

![Diagram 3: Why Greedy Fails & Real-World Metaphors](./assets/diagram3_why_greedy_fails.svg)

### ❌ The Selfish Trap
* When you run a Greedy 2-pass algorithm, the first leg selfishly rushes down the center to grab the bait (5 cherries).
* But clearing those cells starves the return leg, and surrounding obstacles block alternative routes. The return leg yields 0. Total = **5 cherries (Suboptimal!)**.
* **How Simultaneous DP Wins**: The two friends cooperate. Friend A clears the top corridor (4 cherries) and Friend B clears the bottom corridor (4 cherries). They ignore the greedy bait and collect BOTH corridors for **$4 + 4 = 8$ cherries (Optimal Maximum!)**.

### 💼 Relatable Big Tech Storylines
* 🚗 **Uber (Commuter Round-Trip)**: A driver taking commuters downtown in the morning and returning to suburbs in the evening. A greedy outbound path leaves the return car completely empty.
* 🏢 **Meta (Dual Web Crawler)**: Two scraper bots traversing a link graph. Cooperative crawling ensures unique documents are indexed without wasting bandwidth re-downloading duplicate pages.

---

## 4. The Diagonal Clock (How 4D Collapses to 3D)

![Diagram 4: Wavefront Clock & Space Optimization](./assets/diagram4_wavefront_stepping.svg)

### ⏱️ The 5-Second Math Proof
1. **The Step Physics**: Every move is either `[Down]` (+1 row) or `[Right]` (+1 col).
2. **The Clock Invariant**: Therefore, after $k$ steps, row $+$ col is **ALWAYS** equal to $k$!
   $$r_1 + c_1 = k \quad \text{and} \quad r_2 + c_2 = k$$
3. **The Magic Formula**:
   $$r_1 + c_1 = r_2 + c_2 \implies \mathbf{c_2 = r_1 + c_1 - r_2}$$
4. **The Massive Payoff**:
   - Column $c_2$ is **NOT** an independent variable — it is mathematically locked by time.
   - We eliminate $c_2$ completely, reducing our state from 4D `dp[r1][c1][r2][c2]` ($6.25 \times 10^6$ operations) to 3D `dp[r1][c1][r2]` ($125,000$ operations).
   - **Result: 98% memory reduction and 15ms execution speed!**

---

## 5. Rapid Revision Flashcard (30-Second Interview Pitch)

![Flashcard: 30-Second Rapid Interview Pitch](./assets/diagram5_interview_flashcard.svg)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | 💡 **The Clone Trick** | Never simulate a round trip | *"A round trip mutates the board, so I model it as two synchronized walkers starting at $(0,0)$ walking together to the goal."* |
| **2** | ⏱️ **The Clock Lock** | $c_2 = r_1 + c_1 - r_2$ | *"Both take 1 step per tick, so $r_1 + c_1 = r_2 + c_2 = k$. Deriving $c_2$ on the fly compresses the 4D DP to 3D $\mathcal{O}(N^3)$."* |
| **3** | 🔀 **4 Joint Branches** | Explore all 4 combinations | *"At each step, we explore all 4 simultaneous move choices `(D,D)`, `(D,R)`, `(R,D)`, `(R,R)` and take the maximum."* |
| **4** | 🍒 **Collision Rule** | You can't eat a cherry twice | *"If $r_1 == r_2$ (which forces $c_1 == c_2$), they occupy the same square, so credit the cherry once. Otherwise add both."* |
| **5** | 🌵 **The $-10^9$ Shield** | Clamp lethal obstacles | *"Return $-10^9$ for obstacles/bounds. We never use $-1$ because $1 + (-1) = 0$ would trick DP into thinking a thorn is a safe path."* |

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
