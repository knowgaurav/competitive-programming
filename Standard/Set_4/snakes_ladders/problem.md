# Snakes and Ladders (The Quickest Way Up)

## Problem Summary & Core Pattern
- **Problem**: Given a standard $10 \times 10$ board with squares numbered $1$ to $100$, a set of ladders (fast-forward jumps) and snakes (slide-backs), calculate the minimum number of 6-sided dice rolls required to reach square $100$ starting from square $1$. If square $100$ is unreachable, return `-1`.
- **Core Pattern**: **Breadth-First Search (BFS) for Shortest Path in an Unweighted Directed Graph**.
  - The board is modeled as a directed graph where each square $u$ has directed edges of unit weight ($1$ roll) to at most $6$ landing squares: $v = \text{destination}(u + d)$ for $d \in \{1, 2, \dots, 6\}$.
  - Standard BFS naturally visits nodes in increasing order of dice rolls, finding the optimal minimum rolls in $\mathcal{O}(V + E)$ time without getting trapped in snake-induced cycles.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Express Waypoint Dispatch & Obstacle Detours)**: "An autonomous delivery robot navigates a straight corridor with 100 checkpoints. At each timestamp, it can advance 1 to 6 checkpoints. Certain checkpoints trigger express pneumatic corridors (ladders) or mandatory security inspection detours (snakes). Compute the minimum dispatch steps to reach checkpoint 100."
- 🏢 **Meta (Gamified User Onboarding Funnel)**: "A new user progresses through 100 gamified profile milestones. Each completed onboarding task advances the user 1 to 6 levels. Specific milestone achievements grant instant multi-level tier upgrades (ladders) or trigger regression re-verification checks (snakes). Determine the minimum tasks required to achieve master tier (level 100)."
- 🔍 **Google (Bytecode Jump Optimization in JIT Compiler)**: "A JIT compiler traces through 100 instruction addresses in a basic block. An instruction can branch ahead by 1 to 6 offsets. Certain instructions contain unconditional direct jump targets forward or backward (trampolines/snakes). Determine the minimum branch executions to reach the program exit."
- 📦 **Amazon (Automated Warehouse Conveyor Chutes)**: "A sorting package moves across a 100-segment conveyor belt. Actuator arms advance the bin 1 to 6 segments per cycle. Express transfer chutes bypass segments forward, while defect-scan reject loops redirect bins backward. Find the minimum machine cycles to route a package to bin 100."

---

## Key Edge Cases to Speak Out Loud
- **Unreachable Goal**: A snake at square $99$ sliding all the way back or a dead-end board layout where square $100$ cannot be reached $\to$ must return `-1`.
- **Multiple Snakes / Snake Cycles**: Snakes can form backward loops (e.g., $50 \to 20 \to 10$). BFS visited tracking ensures we never process cyclic states redundantly or enter infinite loops.
- **No Chained (Nested) Jumps**: Standard game rules state landing on a ladder/snake transports you to destination $Y$, but if $Y$ is also the start of another snake/ladder, you do **not** take the second jump on the same roll.
- **Start and End Cell Invariants**: Cell $1$ (start) and Cell $100$ (end) will never contain the starting point of a ladder or snake.
- **Overshooting Cell 100**: Rolls that land beyond square $100$ ($curr + roll > 99$) are invalid and skipped.

---

## Follow-up Questions (Round 2)
1. **How do you reconstruct the exact path and sequence of dice rolls?**
   - *Answer*: Maintain a `parent[u]` and `dice_used[u]` table. When updating `dist[v] = dist[u] + 1`, record `parent[v] = u` and `dice_used[v] = roll`. Backtrack from square $99$ to $0$ to output the move trajectory.
2. **What if each dice roll outcome has a non-uniform cost (e.g., energy/fuel cost depends on the roll $1 \dots 6$)?**
   - *Answer*: Edges now have non-uniform positive weights $w \in [1, 6]$. Transition from BFS to **Dijkstra's Algorithm** with a min-priority queue ($\mathcal{O}(E \log V)$).
3. **What if dice rolls are random and we want the Expected Number of Rolls to reach 100?**
   - *Answer*: Model as a **Markov Decision Process (MDP) / Markov Chain**. Set up a linear equation for each square $u$: $E[u] = 1 + \frac{1}{6} \sum_{d=1}^6 E[\text{dest}(u+d)]$. Solve the resulting linear system using **Gauss-Jordan Elimination** or iterative Value Iteration.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does DFS fail or become inefficient for this problem?**
  - *A*: DFS explores paths depth-first and can fall into infinite recursion cycles caused by snakes if visited tracking is naive. Even with visited sets, finding the true shortest path requires exhaustive path exploration ($\mathcal{O}(6^V)$ exponential time), whereas BFS visits nodes layer-by-layer in $\mathcal{O}(V + E)$ linear time.
- **Q: Why should we mark a node as visited when pushing into the queue rather than when popping?**
  - *A*: Marking upon queue push prevents identical states from being added multiple times by different predecessors in the same BFS layer, preventing queue bloat and keeping memory bounded strictly to $\mathcal{O}(V)$.
- **Q: Can we use Bidirectional BFS here?**
  - *A*: Bidirectional BFS is complex on this directed graph because snakes and ladders create non-symmetric directed edges (e.g., you can jump from $X$ to $Y$, but you cannot step backward from $Y$ to $X$). Backward search requires inverting all ladder/snake jump mappings and roll transitions.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Breadth-First Search (BFS) with `dist` Array ($\mathcal{O}(V + E)$ - Optimal)
```cpp
int quickestWayUp(int n_ladders, const vector<pair<int, int>>& ladders,
                   int n_snakes, const vector<pair<int, int>>& snakes) {
    vector<int> go_direct(100);
    iota(go_direct.begin(), go_direct.end(), 0);
    for (auto& [u, v] : ladders) go_direct[u - 1] = v - 1;
    for (auto& [u, v] : snakes) go_direct[u - 1] = v - 1;

    vector<int> dist(100, -1);
    queue<int> q;
    q.push(0);
    dist[0] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == 99) return dist[99];

        for (int dice = 1; dice <= 6; dice++) {
            int next_sq = u + dice;
            if (next_sq > 99) continue;
            next_sq = go_direct[next_sq];
            if (dist[next_sq] == -1) {
                dist[next_sq] = dist[u] + 1;
                q.push(next_sq);
            }
        }
    }
    return -1;
}
```

### Approach 2: Dijkstra's Algorithm (Weighted / Generalized Transitions)
```cpp
int quickestWayUpDijkstra(const vector<int>& go_direct) {
    vector<int> dist(100, 1e9);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        if (u == 99) return d;

        for (int dice = 1; dice <= 6; dice++) {
            int v = u + dice;
            if (v > 99) continue;
            v = go_direct[v];
            if (dist[v] > dist[u] + 1) {
                dist[v] = dist[u] + 1;
                pq.push({dist[v], v});
            }
        }
    }
    return -1;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Cycles? | Best Use Case |
|---|---|---|---|---|
| **Standard BFS** | $\mathcal{O}(V + E) = \mathcal{O}(1)$ | $\mathcal{O}(V) = \mathcal{O}(1)$ | Yes | **Optimal / FAANG Standard**: Fastest, unit edge weights |
| **Dijkstra's Algorithm** | $\mathcal{O}(E \log V)$ | $\mathcal{O}(V)$ | Yes | Generalized boards where roll costs are variable |
| **Depth-First Search (DFS)** | $\mathcal{O}(6^V)$ (Worst Case) | $\mathcal{O}(V)$ stack | Needs cycle guards | Avoid: prone to TLE / suboptimal path discovery |

---

## Pitfalls & Code Bugs to Avoid
1. **0-based vs 1-based Index Off-by-One**: Input board squares are 1-indexed ($1 \dots 100$), whereas array indices are $0 \dots 99$. Forgetting `--X` and `--Y` shifts ladder targets out of alignment.
2. **Double Snake/Ladder Chaining**: Applying `go_direct` in a `while` loop (e.g. `while (go_direct[v] != v)`) violates standard game rules. Only 1 jump is applied per dice roll.
3. **Omitting `visited` Check on Queue Push**: Allowing already visited nodes to enter the queue causes exponential vertex duplication and memory overflow.
4. **Boundary Overflow**: Forgetting `if (next_sq > 99) continue;` leads to vector out-of-bounds segfaults.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(V + E)$ where $V = 100$ and $E \le 6 \times V = 600$. Since $V=100$ is constant, time is strictly $\mathcal{O}(1)$ (or $\mathcal{O}(N)$ for an arbitrary board with $N$ squares).
- **Space Complexity**: $\mathcal{O}(V) = \mathcal{O}(1)$ auxiliary space for `go_direct`, `dice_rolls_needed`, and BFS `queue`.
