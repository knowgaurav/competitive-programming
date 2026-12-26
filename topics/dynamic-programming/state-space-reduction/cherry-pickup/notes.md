---
type: support
title: Cherry Pickup — Notes
parent_problem: '[[topics/dynamic-programming/state-space-reduction/cherry-pickup/problem]]'
topic: dynamic_programming
---

# Cherry Pickup — Teacher's Visual Masterclass

[Cherry Pickup](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Dynamic Programming with State Space Reduction (Simultaneous Walkers)  
> **Difficulty**: Hard (LeetCode 741)  
> **Key Companies**: Uber, Meta, Google, Amazon

---

## 👨‍🏫 A Quick Note From Your Mentor
*Welcome! If this problem looks intimidating at first glance, don't worry—almost everyone gets stuck when they first see it. The secret isn't complicated math; it's a single, beautiful visual trick. Let's walk through it together step by step, using our whiteboard diagrams below.*

---

## 1. The "Aha!" Moment: Two Friends Walking in Lockstep

![Diagram 1: Core Mental Leap & State Space Reduction](assets/diagram1_core_mental_leap.svg)

### 💡 Why the Obvious Idea Breaks Down
Imagine trying to simulate the problem literally:
1. Your first walker travels from Start `(0,0)` to Finish `(N-1, N-1)` picking cherries.
2. Every cherry they pick turns into an empty square (`0`).
3. Then they turn around and walk back from Finish to Start.

**Here's why that gives every programmer a massive headache:**
The forward trip **mutates the board**! Because the board changes under your feet, the return trip depends on the exact sequence of squares you visited. In Dynamic Programming, once your past choices scramble the environment, you lose the ability to cache subproblems!

### 🪄 The Teacher's Magic Trick: Time Reversal
Let me ask you a fun physics question:
> *If you record a movie of someone walking backward from the bottom-right corner to the top-left using only `[Up, Left]`, what does it look like when you play the tape forward?*

**It looks like someone starting at `(0,0)` and walking to `(N-1, N-1)` moving only `[Down, Right]`!**

So we throw away the round trip entirely:
* Picture **two friends (🔵 Friend A and 🟣 Friend B)** starting together at `(0,0)`.
* They walk **side-by-side** toward `(N-1, N-1)`, taking exactly 1 step per second.
* **The board NEVER changes!** Cherries stay right where they are. We can now solve the whole problem in a single, clean forward pass!

---

## 2. Taking Moves: 4 Combinations & The Cherry Rule

![Diagram 2: DP Transitions & 4 Joint Moves](assets/diagram2_dp_transitions.svg)

### ⚡ What Happens at Every Second?
At each clock tick, both friends take 1 step:
* Friend A can go `[Down]` or `[Right]` (2 choices).
* Friend B can go `[Down]` or `[Right]` (2 choices).
* Together, they have **$2 \times 2 = 4$ team moves**:

| Team Branch | Friend A Moves | Friend B Moves | Code Transition Call |
| :---: | :---: | :---: | :--- |
| **#1** | **Down** | **Down** | `helper(r1 + 1, c1,     r2 + 1, grid)` |
| **#2** | **Down** | **Right** | `helper(r1 + 1, c1,     r2,     grid)` |
| **#3** | **Right** | **Down** | `helper(r1,     c1 + 1, r2 + 1, grid)` |
| **#4** | **Right** | **Right** | `helper(r1,     c1 + 1, r2,     grid)` |

We simply take the best outcome among all 4 choices:
$$\mathbf{best\_next = \max(Branch_1, Branch_2, Branch_3, Branch_4)}$$

### 🍒 The Cherry Sharing Rule (Keep It Simple!)
* **They land on different tiles ($r_1 \ne r_2$):** Both friends pick their separate cherries:
  $$\text{cherries} = grid[r_1][c_1] + grid[r_2][c_2]$$
* **They land on the exact same tile ($r_1 == r_2$):** There is only 1 cherry on that tile—they can't both eat it!
  $$\text{cherries} = grid[r_1][c_1]$$

### 🛑 The Thorns Bug: Why We Return $-10^9$ (Never $-1$)
Look at this critical line of code:
```cpp
if (grid[r1][c1] == -1 || grid[r2][c2] == -1) return -1e9;
```
* **The Trap:** If an obstacle returned `-1`, and your current cell had a cherry (`+1`):
  $$+1 \text{ (cherry)} + (-1) \text{ (dead end)} = 0$$
  The `max()` function would think: *"0 cherries? That sounds like a legal path!"* and your code would casually walk through walls!
* **The Fix:** Returning $-10^9$ ensures any dead end stays deeply negative so `max()` completely ignores it.

---

## 3. Why Greedy Fails: Teamwork Beats Selfishness

![Diagram 3: Why Greedy Fails & Real-World Metaphors](assets/diagram3_why_greedy_fails.svg)

### ❌ Tracing the Greedy Trap
Let's see what happens if someone is selfish:
* A greedy walker dashes straight down the center to grab 5 cherries on the first leg.
* But look at the grid! In doing so, they clear out the only safe bridges, leaving the return leg stranded behind thorn walls with 0 cherries.
* **Greedy Total: $5 + 0 = 5$ cherries.**

### ✅ How Our Cooperative Team Wins
Now watch our two friends cooperate:
* Friend A takes the upper route (4 cherries).
* Friend B takes the lower route (4 cherries).
* They ignore the center bait, safely navigate around the thorns, and collect both corridors together!
* **Cooperative Total: $4 + 4 = 8$ cherries (Optimal Maximum!).**

---

## 4. The Diagonal Clock: How 4D Collapses to 3D

![Diagram 4: Wavefront Clock & Space Optimization](assets/diagram4_wavefront_stepping.svg)

### ⏱️ The 5-Second Watch Trick
Tracking two people on a grid naively needs 4 coordinates: `dp[r1][c1][r2][c2]`. That's $50^4 \approx 6.25 \times 10^6$ states—way too much memory!

*Here is the math trick that will make you smile:*
1. Both friends start at `(0, 0)` at time $t = 0$.
2. Every move is either `[Down]` (+1 row) or `[Right]` (+1 col).
3. That means after $k$ steps, **row $+$ col is always equal to $k$!**
   $$r_1 + c_1 = k \quad \text{and} \quad r_2 + c_2 = k$$
4. Since both equal $k$:
   $$r_1 + c_1 = r_2 + c_2 \implies \mathbf{c_2 = r_1 + c_1 - r_2}$$

**The Payoff:** Column $c_2$ is NOT an independent variable! You don't need to store it in your DP table. You can calculate it on the fly in 1 nanosecond.
* State drops from 4D `dp[r1][c1][r2][c2]` to 3D `dp[r1][c1][r2]`.
* **Result: 98% memory saved, running in $< 15$ ms!**

---

## 5. Rapid Revision Flashcard (Your 30-Second Cheat Sheet)

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | 💡 **The Clone Trick** | Never do a round trip | *"I model the round trip as two synchronized friends starting at $(0,0)$ walking to the goal together."* |
| **2** | ⏱️ **The Clock Lock** | $c_2 = r_1 + c_1 - r_2$ | *"Both take 1 step per tick, so $r_1 + c_1 = r_2 + c_2$. Calculating $c_2$ on the fly cuts the DP from 4D to 3D $O(N^3)$."* |
| **3** | 🔀 **4 Joint Moves** | Explore all combinations | *"At each step, we branch into 4 moves: (D,D), (D,R), (R,D), (R,R) and take the maximum."* |
| **4** | 🍒 **Collision Rule** | Don't eat cherries twice | *"If $r_1 == r_2$ (which guarantees $c_1 == c_2$), credit the cherry once. Otherwise add both."* |
| **5** | 🌵 **The $-10^9$ Shield** | Suppress dead ends | *"Dead ends return $-10^9$ to prevent additive cancellation with cherries."* |

---

## 6. Complete Clean Implementation (With Teacher's Notes)

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int dp[51][51][51];
    int N;

    int helper(int r1, int c1, int r2, vector<vector<int>>& grid) {
        // Teacher note: Calculate c2 instantly from the time invariant
        int c2 = r1 + c1 - r2;
        
        // Guard 1: Out of bounds or hit a thorn wall (-1)
        if (r1 >= N || c1 >= N || r2 >= N || c2 < 0 || c2 >= N || 
            grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return -1e9; // Negative infinity shield
        }
        
        // Guard 2: Destination reached (if Friend 1 is there, Friend 2 is too!)
        if (r1 == N - 1 && c1 == N - 1) {
            return grid[r1][c1];
        }

        // Cache hit
        if (dp[r1][c1][r2] != -1) return dp[r1][c1][r2];

        // Scoring: credit once if on the same square, else sum both
        int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];

        // Explore all 4 joint choices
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
        memset(dp, -1, sizeof(dp));
        // If start or destination is blocked, helper returns -1e9, so clamp to 0
        return max(0, helper(0, 0, 0, grid));
    }
};
```
