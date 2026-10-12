---
title: "Three-Tier Transit Network (6 Pseudo-Nodes Dijkstra)"
aliases:
  - "Three-Tier Transit Network"
  - "City Tiers Airways and Roadways"
  - "Inter-Tier Flight Routing"
  - "Multimodal City Routing"
type: problem
topic: graphs
patterns:
  - dijkstra
  - state_reduction
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
  - dsa/pattern/state_reduction
note_read_min: 3
first_learn_min: 35
recall_min: 6
solve_min: 20
estimate_basis: "Auxiliary graph reduction with 6 directional pseudo-nodes, preventing O(N^2) dense inter-tier edges and 0-cost intra-tier shortcuts, solved via multi-source Dijkstra"
status: unassessed
last_reviewed:
next_review:
---

# Three-Tier Transit Network — Revision Sheet

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Dijkstra](../../Patterns/dijkstra.md) · [Source implementation](./solution.cpp)

**Revision budget:** 3 min read · 6 min recall (reading included). Timed re-solve: 20 min.

| Main approach | Time / auxiliary space | Read and trace |
| --- | --- | --- |
| [6 Pseudo-Nodes + Multi-Source Dijkstra](./solution.cpp) | O((N + M) log(N + M)) / O(N + M) | 3 min |

**Core review:** problem/pitch, Concept and Mistakes (1 min), Form and Tactics (1 min), recall (2 min). First learning: 35 min.

**Problem + Quick pitch:**
Given $N$ cities divided into three developmental tiers ($tier[u] \in \{1, 2, 3\}$), $M$ bidirectional road connections with non-negative weights, and inter-tier flight costs ($T1 \leftrightarrow T2$ is $a$, $T2 \leftrightarrow T3$ is $b$, $T3 \leftrightarrow T1$ is $c$), find the minimum cost for each city to reach *any* Tier 1 city (or `-1` if unreachable). Direct intra-tier flights do not exist.
*Quick pitch:* "Dense flight cliques between tiers cause $\mathcal{O}(N^2)$ explosion. We compress inter-tier flights using 6 directed pseudo-nodes ($Tk_{in}, Tk_{out}$), then run Multi-Source Dijkstra backward from all Tier 1 cities in $\mathcal{O}((N + M) \log(N + M))$."

### 1. Concept — what knowledge applies?
- **Dummy / Pseudo-Node Graph Reduction**: Compress all-to-all bipartite or tripartite transitions from $\mathcal{O}(N^2)$ edges into $\mathcal{O}(N)$ star connections.
- **Node Splitting ($In$ / $Out$)**: Decouple arrival from departure to block 0-cost intra-tier teleportation shortcuts.
- **Multi-Source Dijkstra**: Compute distances to a target set simultaneously by seeding the priority queue with all set members at distance 0.

### 2. Framework — how do I recognize it?
- All members of group $A$ connect to all members of group $B$ at uniform cost $\to$ add intermediate hub nodes instead of full pairwise edges.
- Flight cost applies across groups but not within groups $\to$ split hub into $Tk_{out}$ (departure) and $Tk_{in}$ (arrival); omit intra-tier bridge $Tk_{out} \to Tk_{in}$.
- Symmetrical undirected roads and flights $\to$ distance from $u$ to any Tier 1 city equals distance from Tier 1 set to $u$.

**Hypothetical company stories:** Uber airport-shuttle pooling, Meta data-center tier caching (Edge, Regional, Backbone), Google Spanner cross-zone transit routing, Amazon multi-tier fulfillment hubs.

### 3. Form — which reusable solution shape?
- **Pattern**: 6 Pseudo-Nodes graph transformation + Multi-Source Dijkstra.
- **Key Invariant**: A flight path must depart via $Tk_{out}$ and arrive via $Tj_{in}$ ($k \neq j$). No path can go $u \to Tk_{out} \to Tk_{in} \to v$ at cost 0.
- **Steps**:
  1. Allocate 6 auxiliary vertices: $T1_{in}, T1_{out}, T2_{in}, T2_{out}, T3_{in}, T3_{out}$.
  2. For each city $u$ in tier $k$: add directed $u \to Tk_{out}$ (weight 0) and $Tk_{in} \to u$ (weight 0).
  3. Add directed inter-tier airway edges: $T1_{out} \leftrightarrow T2_{in}$ (cost $a$), $T2_{out} \leftrightarrow T3_{in}$ (cost $b$), $T3_{out} \leftrightarrow T1_{in}$ (cost $c$).
  4. Seed priority queue with all Tier 1 cities at $dist = 0$.
  5. Run standard Dijkstra relaxation. Return $dist[1 \dots N]$ (replacing $\infty$ with `-1`).

### 4. Tactics — what should I reuse elsewhere?
- **Directional Hub Splitting**: When group entry and exit are free but within-group teleportation is forbidden, always create separate `in` and `out` super-nodes.
- **Transfer Handling**: Connecting through Tier 2 ($T3 \to T2 \to T1$ at cost $b + a$) is automatically explored if cheaper than direct $c$, because $T2_{in} \to \text{city } v \to T2_{out}$ costs $0 + 0 = 0$.
- **64-bit Accumulation**: Flight and road costs up to $10^9$ can sum to $> 2 \cdot 10^9$; use `long long` for all distance arrays and queue weights.

### 5. Mistakes & distinctions — what could go wrong?
- **Single dummy node trap** $\to$ using only 3 nodes ($T1, T2, T3$) allows $u \in T1 \to T1 \to v \in T1$ with cost $0$, destroying road graph fidelity. Must split into 6 nodes.
- **Connecting $Tk_{out} \to Tk_{in}$** $\to$ creates a 0-cost loop within tier $k$, allowing free flights between cities of the same tier.
- **Multiple single-source Dijkstra passes** $\to$ running Dijkstra for each city individually takes $\mathcal{O}(N(N + M) \log(N + M))$, which causes TLE. Multi-source Dijkstra takes $\mathcal{O}((N + M) \log(N + M))$ once.
- **Edge cases to say aloud:** no Tier 1 cities exist (return all `-1`); disconnected cities with no roads or airport access; direct airway $c$ being strictly worse than transfer $a + b$.

**Complexity:** $\mathcal{O}((N + M) \log(N + M))$ time and $\mathcal{O}(N + M)$ auxiliary space: graph has $N + 6$ vertices and $M + 2N + 6$ directed edges; each edge relaxed at most once.

**Round 2 / alternative trade-offs:** If intra-tier flights have an explicit non-zero cost $w_k$, add a directed edge $Tk_{out} \to Tk_{in}$ with weight $w_k$. If only a subset of cities have airports, only airport cities get edges to $Tk_{out}$ and from $Tk_{in}$.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — why 6 pseudo-nodes instead of 3, and why multi-source Dijkstra?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. If we used only 3 nodes, city $u$ could board $Tk$ and city $v$ could disembark from $Tk$ with total cost $0 + 0 = 0$, giving free intra-tier teleportation. Splitting into $Tk_{in}$ and $Tk_{out}$ without an internal edge forces every flight to pay an inter-tier crossing cost.
2. Because the network is bidirectional and symmetric, shortest path from $u$ to the Tier 1 set equals shortest path from the Tier 1 set to $u$. Seeding all Tier 1 cities at distance 0 solves all $N$ destinations in a single Dijkstra sweep.
</details>
