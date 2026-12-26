---
title: "Gotham Rises (Roads and Libraries)"
aliases:
  - "Roads and Libraries"
  - "Gotham Rises"
  - "Minimum Cost Graph Connectivity"
  - "Connected Components Spanning Forest"
type: problem
topic: graphs
patterns:
  - connected_components
  - spanning_tree
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/connected_components
  - dsa/pattern/spanning_tree
note_read_min: 10
first_learn_min: 40
recall_min: 10
solve_min: 20
estimate_basis: "Connected component DFS/BFS traversal, spanning tree edge minimization (S - 1 edges), greedy threshold optimization (r > c vs r <= c), and 64-bit integer overflow protection"
status: unassessed
last_reviewed:
next_review:
---

# Gotham Rises (Roads and Libraries) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Connected components](../../Patterns/connected_components.md)

**Study budget (mentor estimate):** learn 40 min · recall 10 min · timed re-solve 20 min. **This file:** about 10 min to read, included in learning.

| Implemented approach and visual guide | Code reference | Time / auxiliary space, excluding graph storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [DFS Component Counting & Spanning Forest Optimization — visual guide](./dfs_components.md) | `dfs(node)`, `solve()` in [solution.cpp](./solution.cpp) | O(N + M) / O(N) | 15 min, included in learning |

The complete implementation is in [solution.cpp](./solution.cpp). The company stories below frame the problem in realistic distributed infrastructure and disaster-recovery contexts.

> **Source interpretation:** The problem is parameterized by $N$ cities, $M$ repairable bidirectional roads, facility (library/station) cost $c$, and road repair cost $r$. The code determines the size $S$ of each disconnected component using DFS. If $r > c$, it builds a facility in every city ($S \times c$); otherwise, it builds exactly 1 facility and repairs $S - 1$ spanning-tree edges ($c + (S - 1) \times r$). All intermediate arithmetic uses 64-bit integers (`long long`).

The implementation computes and prints this minimum cost; it does not output facility locations or repaired roads. It builds and traverses `adjL` in both price branches. The [visual guide](./dfs_components.md) traces its actual call stack and accumulator.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"Citizens need access to at least one facility, either directly in their city or via repaired roads. Disconnected components cannot share facilities, so every component needs at least one facility. If road repair cost $r \ge c$, building roads is a waste of money—we build a facility in every city for $N \times c$. If $r < c$, we build exactly 1 facility per component and connect its $S$ cities with a spanning tree of $S - 1$ roads, costing $c + (S - 1)r$ per component. A single $\mathcal{O}(N + M)$ DFS or DSU pass partitions the graph and sums the costs in 64-bit integers."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  The city of Gotham has $N$ towns (numbered $1$ to $N$) and $M$ bidirectional broken roads between pairs of towns. Citizens in town $i$ have access to emergency services if either town $i$ has an emergency facility (library/station/clinic) or town $i$ can reach another town with a facility via repaired roads.
  - Cost to build a facility in any town: $c$.
  - Cost to repair any existing road: $r$.
  
  Determine the minimum total cost to ensure citizens in all $N$ towns have access to a facility.

* **The Interviewer's Trap (Why Blindly Running Full MST / Kruskal's Fails or Is Wasteful)**:
  * 🗣️ **Interviewer**: *"This looks like a classic Minimum Spanning Tree (MST) problem since we want to connect cities at minimum cost. Should we run Kruskal's or Prim's algorithm?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"Running full Kruskal's or Prim's is unnecessary and can be a trap. Standard MST algorithms sort edges by individual weights, which takes $\mathcal{O}(M \log M)$ time. But here, all roads have the **exact same uniform cost** $r$!*
  * *More importantly, an MST assumes we must connect everything with roads. But what if roads are ridiculously expensive—say $r = 1000$ and $c = 1$? In that case, building even a single road is an anti-pattern! We should repair zero roads and simply place a facility in every city.*
  * *The problem reduces to a clean **threshold-based greedy decision** per connected component, solved in linear $\mathcal{O}(N + M)$ time without any edge sorting."*

* **The Core Mental Leap (Component Partition & Spanning Forest)**:
  * **Invariant 1: Disconnected Components Cannot Share Facilities**:
    Since no roads exist between two disjoint connected components $C_A$ and $C_B$, citizens in $C_A$ can never reach a facility in $C_B$. Therefore, **every connected component must host at least one facility**.
  * **Invariant 2: Intra-Component Optimization**:
    Consider a connected component with $S$ cities. We have two extreme strategies:
    1. **Zero Roads Strategy**: Build a facility in all $S$ cities. Total cost $= S \times c$.
    2. **One Facility Strategy**: Build $1$ facility in any city, and repair a spanning tree of $S - 1$ roads to connect the other $S - 1$ cities. Total cost $= c + (S - 1) \times r$.
  * **Invariant 3: What about 2, 3, or $k$ facilities in the same component?**:
    Suppose we split the component into $k$ subtrees, building $k$ facilities. The number of repaired roads needed is $S - k$.
    $$\text{Cost} = k \cdot c + (S - k) \cdot r = S \cdot r + k \cdot (c - r)$$
    - If $r > c$, then $(c - r) < 0$. To minimize cost, we maximize $k$, setting $k = S$ (every city gets a facility, 0 roads).
    - If $r \le c$, then $(c - r) \ge 0$. To minimize cost, we minimize $k$, setting $k = 1$ (exactly 1 facility, $S - 1$ roads).
    An endpoint is always optimal. When $r = c$, every $k$ from $1$ to $S$ ties, including intermediate facility counts. The implementation chooses $k = 1$ at equality because it tests `r > c`.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Disaster-Recovery Autonomous Fleet Charging Hubs)**:
  > *"Following severe flash floods across a metro region, roads between suburban zones are damaged. An autonomous ride-hailing fleet needs recharge access: a zone either needs its own micro-charging depot ($c$) or needs to reach another depot via cleared road corridors ($r$). Given high equipment procurement costs vs street debris removal, determine the minimum capital expenditure to restore 100% operational fleet coverage."*

* 🏢 **Meta (Edge Point-of-Presence vs Dark Fiber Lease Restoration)**:
  > *"During an offshore telecommunications cable outage, regional cache clusters are severed into isolated metropolitan subgraphs. Meta can either deploy an on-prem edge caching appliance ($c$) in each data closet or repair high-capacity terrestrial dark fiber strands ($r$) between closets. If fiber repair is costlier than a commodity rack server, avoid repairs entirely; otherwise, construct minimal spanning trees per regional island."*

* 🔍 **Google (Sovereign Cloud Micro-Region Isolation & WAN Leases)**:
  > *"In a multi-tenant sovereign cloud deployment, sensitive health data clusters must access a key management service (KMS). We can either stand up an air-gapped hardware security module (HSM) cluster ($c$) in a zone or establish an encrypted low-latency private interconnect ($r$) to a neighboring zone's HSM. Minimize the total provisioning budget across all partitioned global availability zones."*

* 📦 **Amazon (Automated Fulfillment Center Micro-Sortation Hubs)**:
  > *"In a multi-building logistics park, packages must reach an automated barcode scanning terminal. Amazon can either install a dedicated optical scanning rig ($c$) inside each warehouse unit or commission automated electric tow-tractors on outdoor asphalt lanes ($r$) connecting the units. Find the optimal deployment strategy under dynamic equipment pricing."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Road Cost Exceeds Facility Cost ($r \ge c$)**:
   - *Verbal Script*: *"If road repair cost $r \ge c$, repairing any road is strictly suboptimal (or cost-neutral). We should immediately short-circuit or compute total cost as $N \times c$, repairing zero roads. We never pay more to connect a city via road than it costs to build a facility locally."*
2. **Disconnected Graph & Isolated Vertices ($M = 0$ or isolated nodes)**:
   - *Verbal Script*: *"If $M = 0$ or certain vertices have degree 0 (no incident roads), each isolated vertex forms a component of size $S = 1$. The formula $c + (1 - 1)r = c$ naturally builds a facility in that city without repairing any edges."*
3. **Graph Already Connected ($1$ Single Component of size $N$)**:
   - *Verbal Script*: *"If the graph is already fully connected and $r < c$, the minimum cost is simply $c + (N - 1)r$—exactly 1 facility for the entire nation and $N - 1$ roads."*
4. **64-bit Integer Overflow**:
   - *Verbal Script*: *"With constraints $N, M, c, r \le 10^5$, the maximum cost can reach $N \times c = 10^5 \times 10^5 = 10^{10}$. This strictly exceeds standard 32-bit signed integer limits ($2.14 \times 10^9$). We must use 64-bit integers (`long long` in C++) for all accumulators and cost products."*
5. **Dense / Cyclic Components ($M \gg N - 1$)**:
   - *Verbal Script*: *"A component of size $S$ may have cycles and up to $\binom{S}{2}$ roads. We only need $S - 1$ edges to form a spanning tree. All extra redundant edges cost zero because we leave them unrepaired."*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: Why not run Kruskal's or Prim's algorithm?
* 🗣️ **Interviewer**: *"You're building a spanning tree of $S - 1$ edges. Why not use Kruskal's algorithm with a disjoint set union?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Kruskal's algorithm is designed for graphs where edges have **different weights**, requiring an $\mathcal{O}(M \log M)$ edge sort. Here, every road costs the exact same value $r$.*
* *Because edge weights are uniform, **any arbitrary spanning tree** has the identical cost $(S - 1)r$. A simple DFS or BFS visits all reachable vertices and extracts the component size $S$ in $\mathcal{O}(N + M)$ linear time—strictly faster than Kruskal's $\mathcal{O}(M \log M)$ without any sorting overhead."*

### Dialogue 2: Can placing multiple libraries in one component ever be cheaper?
* 🗣️ **Interviewer**: *"What if a component has $1000$ cities? Can placing 2 or 3 libraries reduce the number of roads and save money?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"With uniform prices, adding facilities never strictly beats both endpoint strategies. Every additional facility replaces exactly one road edge:*
* *With 1 facility, we need $S - 1$ roads: $\text{Cost}_1 = c + (S - 1)r$.*
* *With 2 facilities, we need $S - 2$ roads: $\text{Cost}_2 = 2c + (S - 2)r$.*
* *The difference is $\text{Cost}_2 - \text{Cost}_1 = c - r$.*
* *If $r < c$, then $c - r > 0$, meaning every extra facility strictly increases the cost by $c - r$.*
* *If $r > c$, then $c - r < 0$, so we should replace ALL roads with facilities, reaching $S$ facilities.*
* *If $r = c$, then $c - r = 0$: every facility count ties, including 2 or 3 facilities when the component is large enough.*
* *Because the marginal trade-off $(c - r)$ is constant, the objective function is linear. The optimum always lies at an extreme point: either $1$ facility or $S$ facilities."*

### Dialogue 3: What if roads have different repair costs?
* 🗣️ **Interviewer**: *"Suppose each road $e$ has its own repair cost $w(e)$, but facility cost $c$ remains uniform. How does your solution adapt?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Now the uniform-edge property no longer holds. We can model this by adding a **virtual super-source vertex** $0$ representing 'Emergency Central':*
* *Add a virtual edge from $0$ to every city $i \in [1 \dots N]$ with weight $c$ (representing building a facility at $i$).*
* *Keep all original roads with their weights $w(u, v)$.*
* *Now run standard Kruskal's or Prim's MST on this augmented graph with $N + 1$ vertices. The MST will pick edges with $w(u, v) < c$ to connect cities, and will pick edges to $0$ (cost $c$) whenever a component needs its initial facility or when road costs exceed $c$! This solves the non-uniform variant in $\mathcal{O}(M \log M)$."*

### Dialogue 4: DFS vs DSU (Disjoint Set Union) — which is better in production?
* 🗣️ **Interviewer**: *"Would you prefer DFS or DSU in a production code review?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"For static batch input, DFS is simpler, requires no extra data structure classes, runs in clean $\mathcal{O}(N + M)$ time, and has zero overhead.*
* *However, in production systems where road availability or damage updates arrive as a **streaming feed of events**, DSU is far superior. DSU supports dynamic edge additions in near $\mathcal{O}(\alpha(N))$ time without having to re-traverse the entire graph from scratch. If the graph is static, use DFS; if the network is dynamic, use DSU."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Variable City Facility Costs ($c_i$ depends on city $i$)**:
  * *Interviewer Twist*: *"Now building a facility in city $i$ costs $c_i$, while road repairs still cost uniform $r$."*
  * *Solution*: In any connected component of size $S$, if we build 1 facility, we must place it at the city with the minimum cost: $\min_{u \in \text{comp}} c_u$.
  * The decision for that component becomes: $\min \left( \sum_{u \in \text{comp}} c_u, \min_{u \in \text{comp}} c_u + (S - 1)r \right)$.
  * We track the minimum facility cost within each component during the DFS traversal.

* 🎯 **Curveball 2: Limited Facility Capacity ($1$ facility can only serve at most $K$ cities)**:
  * *Interviewer Twist*: *"A library has limited capacity and can serve at most $K$ citizens/cities."*
  * *Solution*: In a component of size $S$, we need at least $\lceil S / K \rceil$ facilities. This becomes a **Capacitated Tree Partitioning / Facility Location** problem, solvable via tree DP or Min-Cost Max-Flow depending on whether the underlying graph is a general graph or a tree.

* 🎯 **Curveball 3: Maximum Budget Constraint with Penalty**:
  * *Interviewer Twist*: *"You only have a total budget $B$. If a city cannot access a facility, you pay a penalty $P_i$. Maximize covered population or minimize total expenditure plus penalties."*
  * *Solution*: This maps to the **Prize-Collecting Steiner Tree / Knapsack on Connected Components** problem, which is NP-hard in general, but solvable via dynamic programming when the components are trees or small graphs.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach: DFS Component Counting

```cpp
using namespace std;

// Returns the total number of vertices in the connected component
int dfs(int node, const vector<vector<int>>& adjL, vector<bool>& visited) {
    visited[node] = true;
    int component_size = 1;

    for (int nbr : adjL[node]) {
        if (!visited[nbr]) {
            component_size += dfs(nbr, adjL, visited);
        }
    }
    return component_size;
}

long long compute_min_cost(int n, int m, long long c_lib, long long c_road,
                           const vector<vector<int>>& adjL) {
    // If road repair is costlier than or equal to building a library,
    // build a library in every city (0 roads repaired)
    if (c_road >= c_lib) {
        return (long long)n * c_lib;
    }

    vector<bool> visited(n + 1, false);
    long long total_cost = 0;

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            long long comp_size = dfs(i, adjL, visited);
            // 1 library + (comp_size - 1) spanning tree roads
            total_cost += c_lib + (comp_size - 1) * c_road;
        }
    }

    return total_cost;
}
```

### Alternative Approach: Disjoint Set Union (DSU)

```cpp
using namespace std;

struct DSU {
    vector<int> parent, size;
    int num_components;

    DSU(int n) : parent(n + 1), size(n + 1, 1), num_components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }

    bool unite(int i, int j) {
        int root_i = find(i), root_j = find(j);
        if (root_i == root_j) return false;
        if (size[root_i] < size[root_j]) swap(root_i, root_j);
        parent[root_j] = root_i;
        size[root_i] += size[root_j];
        num_components--;
        return true;
    }
};

long long compute_min_cost_dsu(int n, int m, long long c_lib, long long c_road,
                               const vector<pair<int, int>>& edges) {
    if (c_road >= c_lib) {
        return (long long)n * c_lib;
    }

    DSU dsu(n);
    long long roads_built = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.first, edge.second)) {
            roads_built++;
        }
    }

    // Number of components = dsu.num_components
    // Each component gets 1 library, remaining connected nodes use roads_built
    long long libraries_built = dsu.num_components;
    return libraries_built * c_lib + roads_built * c_road;
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **DFS Component Traversal (Saved Code)** | $\mathcal{O}(N + M)$ | $\mathcal{O}(N + M)$ (Graph + Recursion) | Low | **Recommended**. Cleanest, minimal lines of code, optimal linear time. |
| **BFS Component Traversal** | $\mathcal{O}(N + M)$ | $\mathcal{O}(N + M)$ (Graph + Queue) | Low | Excellent if graph depth can be large ($N = 10^5$) and stack overflow is a risk. |
| **Disjoint Set Union (DSU)** | $\mathcal{O}(N + M \cdot \alpha(N))$ | $\mathcal{O}(N)$ (No graph adjacency needed!) | Moderate | Best when input is given directly as an edge list, saving adjacency list memory. |
| **Kruskal's MST with Super-Source** | $\mathcal{O}(M \log M)$ | $\mathcal{O}(N + M)$ | High | Overkill for uniform weights, but necessary if edges have varying weights. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **32-Bit Integer Overflow**:
   * *Bug*: Writing `int total_cost = 0;` or computing `comp_size * c` with 32-bit `int`.
   * *Consequence*: With $N = 10^5$ and $c = 10^5$, total cost is $10^{10}$, causing arithmetic overflow into negative values and Wrong Answer (WA). Always use 64-bit integers (`long long`).
2. **Multiple Test Case State Leakage**:
   * *Bug*: Reusing global `visited` or `adjL` across test cases without clearing.
   * *Consequence*: Old road edges and visited states persist into subsequent test cases, causing incorrect component counts. In C++, use `adjL.assign(N + 1, vi())` and `visited.assign(N + 1, 0)` inside each test case.
3. **1-Based vs 0-Based Indexing**:
   * *Bug*: Allocating vectors of size $N$ instead of $N + 1$ while vertices are numbered $1 \dots N$.
   * *Consequence*: Accessing `adjL[N]` or `visited[N]` causes out-of-bounds segmentation faults (SIGSEGV).
4. **Paying for Redundant Roads**:
   * *Bug*: Adding all $M$ edges in the component: `res += comp_size * c + M_comp * r`.
   * *Consequence*: Cycles in the road network mean many edges are unnecessary. Only $S - 1$ edges are needed to connect $S$ cities in a tree. Never pay for cycle edges!

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **Graph Construction**: Reading $M$ edges and inserting them into adjacency list takes $\mathcal{O}(M)$ operations.
  * **DFS Traversal**: Each vertex $1 \dots N$ is visited exactly once; each undirected edge is traversed twice (once from each endpoint). Total traversal work is $\mathcal{O}(N + M)$.
  * **Threshold Check & Accumulation**: $\mathcal{O}(1)$ math per connected component.
  * **Total Time**: $\mathcal{O}(N + M)$ per test case. With $N, M \le 10^5$, this executes in $\approx 25\text{ ms}$, comfortably within standard $1.0\text{ s}$ execution limits.

* **Space Complexity**:
  * **Adjacency List (`adjL`)**: Stores $N + 1$ vectors with $2M$ total integers: $\approx 2 \times 10^5 \times 8\text{ bytes} \approx 1.6\text{ MB}$.
  * **Visited Array (`visited`)**: Size $N + 1$: $\approx 10^5 \times 8\text{ bytes} \approx 0.8\text{ MB}$.
  * **Recursion Call Stack**: In the worst case of a degenerate line graph ($1 - 2 - \dots - N$), the DFS call stack reaches depth $N$: $\approx 10^5$ stack frames $\approx 3.2\text{ MB}$.
  * **Total Auxiliary Space**: $\mathcal{O}(N + M)$ total RAM ($\approx 5.6\text{ MB}$), well within typical $256\text{ MB}$ memory limits.
