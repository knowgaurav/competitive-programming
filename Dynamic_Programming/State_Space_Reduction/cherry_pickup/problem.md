# Cherry Pickup (LeetCode 741) — Interview Field Notes

> **Quick Pitch**: *"Never simulate a round trip! Treat it as two synchronized friends walking together from Start to Finish. Use their step count to drop a 4D problem down to 3D."*

---

## 1. Problem Summary & The "Aha!" Moment

* **The Problem in Plain English**:
  You start at `(0, 0)` in an $N \times N$ grid. You walk to `(N-1, N-1)` moving only **Right** and **Down** picking cherries (`1`). Then you turn around and walk back to `(0, 0)` moving only **Left** and **Up** picking remaining cherries. Thorns (`-1`) kill you. You can't pick the same cherry twice. Find the maximum cherries you can bring home.

* **The Interviewer's Trap (Why Greedy / 2-Pass DP Fails)**:
  * 🗣️ *"Can't we just run DP once from start to finish, turn collected cherries to 0, and run DP back?"*
  * 🧑‍💻 *"No, that's being greedy and shooting your future self in the foot! Taking 5 cherries on the first trip might block your return path and leave you with 0 cherries on the way back (Total = 5). Taking a slightly worse path of 4 cherries might leave another path of 4 cherries wide open (Total = 8). The two trips are coupled and must be solved together."*

* **The Core Mental Leap (The Clone Trick)**:
  * Walking **backward** from Finish to Start using `[Up, Left]` is mathematically identical to a **second person** walking **forward** from Start to Finish using `[Down, Right]`.
  * So we spawn **two friends (Person 1 and Person 2)** at `(0, 0)` and walk them to `(N-1, N-1)` together in lockstep!

* **The 5-Second Math Trick (4D $\to$ 3D)**:
  * Naive state needs 4 coordinates: `(r1, c1, r2, c2)` $\implies \mathcal{O}(N^4)$ (Memory Limit Exceeded!).
  * But both friends take **1 step per second**:
    $$r_1 + c_1 = r_2 + c_2 = \text{seconds elapsed}$$
  * That means column $c_2$ is already decided for you:
    $$\mathbf{c_2 = r_1 + c_1 - r_2}$$
  * You drop $c_2$ from your DP table entirely! State space collapses from $\mathcal{O}(N^4)$ to $\mathcal{O}(N^3)$ (98% memory saved).

---

## 2. Big Tech Interviewer Phrasings (Real-World Scenarios)

* 🚗 **Uber (Commuter Round-Trip Pooling)**:
  > *"An Uber driver leaves the depot at `(0,0)`, drives across a city grid picking up morning commuters (`cherries = 1`) to the tech campus at `(N-1, N-1)` moving only East and South. Road closures (`-1`) are impassable. In the evening, the driver heads back to `(0,0)` moving West and North picking up evening commuters. A passenger picked up in the morning is gone. How do we maximize total fares collected across the entire round trip?"*

* 🏢 **Meta (Dual Web Crawler Ingestion)**:
  > *"Two scraper bots traverse a directed dependency graph from root `(0,0)` to terminal `(N-1, N-1)` moving only Right and Down. Nodes have indexing signals (`1`) or dead hosts (`-1`). If both bots hit the same node, we deduplicate so the doc is parsed only once. Maximize unique documents indexed."*

* 🔍 **Google (Autonomous Underwater Submersibles)**:
  > *"Two autonomous ocean submersibles launch from dock `(0,0)` to deep-sea buoy `(N-1, N-1)` moving only East and Down. Environmental sensors (`1`) broadcast data packets; underwater volcanic vents (`-1`) crush submersibles. If both subs pass the same sensor, only one packet is collected. Find the coordinated path maximizing recovered data."*

* 📦 **Amazon (Kiva Robotics Dual Fulfillment Loop)**:
  > *"An automated Kiva robot leaves the packing station `(0,0)` to storage bay `(N-1, N-1)` picking items moving Right/Down, then loops back to `(0,0)` moving Left/Up picking more items. Once a bin is emptied, it stays empty. Maximize total items picked on the round trip."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Blocked at the Front Door (`grid[0][0] == -1` or `grid[N-1][N-1] == -1`)**:
   - You can't even start or finish! Return `0` immediately before doing any work.
2. **Total Grid Isolation (No Path Exists)**:
   - When thorn walls completely cut off the grid, all paths fail. Your helper must return $-\infty$ (`-1e9`), and the main function clamps: `max(0, result)`.
3. **Single Cell Grid ($N = 1$)**:
   - Both start and end on the same square. If it has a cherry, you get `1` (not `2`). If it's a thorn, return `0`.
4. **Collision on the Same Tile ($r_1 == r_2$)**:
   - Since $c_2 = r_1 + c_1 - r_2$, if rows are equal, columns are automatically equal. You must only add the cherry **once**!
5. **Completely Empty Grid (All `0`s)**:
   - No cherries anywhere. If a valid route exists, cleanly return `0`.

---

## 4. Common Cross-Questions & Probing Q&A

* **Q: Why does returning `-1` for invalid paths cause a fatal bug?**
  * *A*: *"Because of basic addition! If an invalid path returns `-1`, and the current tile has a cherry (`+1`), then `1 + (-1) = 0`. The DP `max()` thinks, 'Oh cool, a valid path that collected 0 cherries!' and cheerfully walks straight into a brick wall. Returning `-10^9` ensures bad paths stay so deeply negative that `max()` never picks them."*

* **Q: How do you know both walkers collided without checking columns?**
  * *A*: *"Because both walkers move at 1 step per tick, $r_1 + c_1 = r_2 + c_2$. If $r_1 = r_2$, subtracting equal rows from both sides leaves $c_1 = c_2$. So checking `r1 == r2` is 100% sufficient!"*

* **Q: Why is Top-Down memoization often faster than Bottom-Up tabulation here?**
  * *A*: *"Top-Down only explores states that can actually be reached. On grids riddled with thorn walls (`-1`), huge chunks of the 3D grid are completely unreachable and get skipped immediately. Bottom-Up stubbornly loops through all $N^3$ states."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Follow-Up 1: Can we reduce memory further from $\mathcal{O}(N^3)$ to $\mathcal{O}(N^2)$?**
  * *Answer*: *"Yes! Notice that step $k$ only depends on step $k-1$. If we iterate by step count $k \in [0, 2N-2]$ from the outside, we only need a 2D table `dp[r1][r2]` storing the previous step's answers. Space drops to $\mathcal{O}(N^2)$."*

* 🎯 **Follow-Up 2: What if we have $K$ simultaneous agents (e.g., 10 Amazon robots)?**
  * *Answer*: *"Our DP blows up to $\mathcal{O}(N^{K+1})$ and becomes unusable. This is a classic signal to pivot to **Min-Cost Max-Flow (MCMF)**:*
    * *Split every cell $u \to (u_{\text{in}}, u_{\text{out}})$.*
    * *Add an edge with capacity 1 and cost `-grid[u]` (first robot gets the cherry).*
    * *Add a parallel edge with capacity $K-1$ and cost `0` (other robots can pass through without cherries).*
    * *Push a flow of $K$. Runs in polynomial time $\mathcal{O}(K \cdot E \log V)$!"*

* 🎯 **Follow-Up 3: How does this differ from Cherry Pickup II (LeetCode 1463)?**
  * *Answer*: *"In Cherry Pickup II, both robots start at opposite top corners and move strictly DOWN every step. Their row is always identical ($r_1 = r_2 = r$), so the state is `(r, c1, c2)` with $3 \times 3 = 9$ move combinations per step instead of 4."*

---

## 6. Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-Down Memoization (The Clean Interview Choice)
```cpp
int dp[51][51][51];
int helper(int r1, int c1, int r2, vector<vector<int>>& grid) {
    int n = grid.size();
    int c2 = r1 + c1 - r2;
    
    // 1. Out of bounds or lethal thorn
    if (r1 >= n || c1 >= n || r2 >= n || c2 < 0 || c2 >= n || 
        grid[r1][c1] == -1 || grid[r2][c2] == -1) return -1e9;
    
    // 2. Both reached the bottom-right corner
    if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];

    if (dp[r1][c1][r2] != -1) return dp[r1][c1][r2];

    // 3. Cherry scoring (credit once if on same tile)
    int cherries = (r1 == r2) ? grid[r1][c1] : grid[r1][c1] + grid[r2][c2];

    // 4. Explore all 4 joint moves
    int best_next = max({
        helper(r1 + 1, c1,     r2 + 1, grid), // Down, Down
        helper(r1 + 1, c1,     r2,     grid), // Down, Right
        helper(r1,     c1 + 1, r2 + 1, grid), // Right, Down
        helper(r1,     c1 + 1, r2,     grid)  // Right, Right
    });

    return dp[r1][c1][r2] = cherries + best_next;
}
```

### Trade-off Matrix
| Approach | Time | Space | Mental Complexity | When to Pick in an Interview |
| :--- | :---: | :---: | :---: | :--- |
| **Top-Down 3D DP (Recommended)** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^3)$ | **Low & Intuitive** | **Default choice:** Fast to write, automatically skips blocked paths. |
| **Bottom-Up 3D DP** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^3)$ | Medium | Pick if interviewer bans recursion/call stack. |
| **Rolling 2D DP** | $\mathcal{O}(N^3)$ | $\mathcal{O}(N^2)$ | Medium-High | Pick if interviewer specifically pushes for space optimization. |
| **Min-Cost Max-Flow** | $\mathcal{O}(K \cdot E \log V)$ | $\mathcal{O}(V + E)$ | High | When $K > 3$ agents are moving simultaneously. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The Boundary Check Order**:
   Always compute `c2 = r1 + c1 - r2` **before** checking bounds, and remember to check `c2 < 0 || c2 >= n`! If you forget `c2 < 0`, you'll get a segmentation fault.
2. ⚠️ **The Double Cherry Trap**:
   Never write `cherries = grid[r1][c1] + grid[r2][c2]` without checking `r1 == r2` first.
3. ⚠️ **The $-1$ vs $-10^9$ Sentinel**:
   Never use `-1` as the failure return. Always use a deep sentinel like `-1e9`.
4. ⚠️ **Clamping Final Answer**:
   If the whole grid is blocked, `helper()` returns negative infinity. Wrap your final call: `return max(0, helper(0, 0, 0, grid));`.

---

## 8. Complexity in Plain English

* **Time**: $\mathcal{O}(N^3)$
  * Person 1 has $N \times N$ positions, Person 2's row has $N$ positions, and column 2 is free.
  * Total states: $50 \times 50 \times 50 = 125,000$.
  * At each state we check 4 branches $\implies 500,000$ operations. Runs in **$< 15$ ms** (lightning fast!).
* **Space**: $\mathcal{O}(N^3)$
  * `dp[51][51][51]` takes about **500 KB** of RAM. Ultra lightweight.
