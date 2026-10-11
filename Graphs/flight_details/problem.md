---
title: "Flight Details (CSES Investigation)"
aliases:
  - "Flight Details"
  - "Investigation"
  - "Dijkstra Multi-State DP"
  - "Shortest Path DAG Routing"
  - "Counting Shortest Paths and Extremal Hops"
type: problem
topic: graphs
patterns:
  - dijkstra
  - shortest_path_dag
tags:
  - dsa/type/problem
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
  - dsa/pattern/shortest_path_dag
note_read_min: 10
first_learn_min: 45
recall_min: 12
solve_min: 25
estimate_basis: "Dijkstra priority queue relaxation, Shortest Path DAG property under strictly positive weights, modulo arithmetic path counting, and simultaneous min/max hop dynamic programming transitions"
status: unassessed
last_reviewed:
next_review:
---

# Flight Details (CSES Investigation) — Big Tech Field Notes

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Shortest path DAG](../../Patterns/shortest_path_dag.md)

**Study budget (mentor estimate):** learn 45 min · recall 12 min · timed re-solve 25 min. **This file:** about 10 min to read, included in learning.

| Implemented approach and visual guide | Code reference | Time / auxiliary space, excluding graph storage | Read and trace |
| :--- | :--- | :--- | :--- |
| [Dijkstra Multi-State DP — visual guide](./dijkstra_path_metrics.md) | `solve()` in [solution.cpp](./solution.cpp) | O(N + M + M log(M + 2) + R) / O(N + M) | 18 min, included in learning |

Here `R` is the total number of outgoing edge inspections across all queue pops, including obsolete entries. The saved implementation has no stale-entry guard, so `R` can be O(M²) with parallel flights. The guarded variant below has the usual near-linear heap runtime; it is not the saved source. See the [heap trace and precise bounds](./dijkstra_path_metrics.md#3-the-actual-heap-old-prices-are-still-waiting).

The complete implementation is in [solution.cpp](./solution.cpp). The company stories below frame the problem in realistic distributed routing, multi-objective dispatch, and travel itinerary optimization contexts.

> **Source interpretation:** The problem is modeled on a directed network of $N$ cities and $M$ flight connections with positive integer costs. From source city $1$ to destination city $N$, we compute four metrics: the minimum cost, the number of minimum-cost paths modulo $10^9 + 7$, the minimum number of flights (hops) in an optimal path, and the maximum number of flights in an optimal path. If city $N$ is unreachable, the program outputs `-1`. Intermediate edge relaxations maintain all four state vectors simultaneously.

The [official CSES statement](https://cses.fi/problemset/task/1202/) guarantees destination reachability, with $N \le 10^5$, $M \le 2\cdot10^5$, and prices from $1$ to $10^9$. The `-1` branch is additional handling in the saved program. The guide's five-city network is a separate worked example.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this out loud before you code)**:
> *"Positive flight prices make every shortest-path edge increase distance, so the shortest-path subgraph is a DAG. Dijkstra's valid queue expansions process its predecessors first. I keep `cost`, `ways`, `min_hops`, and `max_hops`: a cheaper candidate replaces all four fields, while a tie adds counts and merges hop extremes without a new queue push. With a stale-entry guard, this takes O(N + M + M log(M + 2)) time. My saved version computes the same answers but also scans obsolete records, so its runtime includes that extra work."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  You are given a directed graph representing a flight network with $N$ cities (numbered $1$ to $N$) and $M$ flight routes. Each flight has a positive price $w$. You want to travel from city $1$ to city $N$.
  Find the following four values:
  1. The minimum price of a flight route from $1$ to $N$.
  2. The number of minimum-price routes from $1$ to $N$, modulo $10^9 + 7$.
  3. The minimum number of flights (edges/hops) in a minimum-price route.
  4. The maximum number of flights (edges/hops) in a minimum-price route.
  If no route exists from $1$ to $N$, output `-1`.

* **The Interviewer's Trap (Why Standard Dijkstra Alone is Not Enough & Naive DFS Blows Up)**:
  * 🗣️ **Interviewer**: *"Dijkstra finds the single shortest path. But here I'm asking you for the number of paths and min/max hops. Should we run Dijkstra once to find the shortest distance, and then run a recursive DFS from node 1 to count all paths matching that distance?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"A naive DFS across an arbitrary graph with multiple branching paths takes exponential $\mathcal{O}(2^N)$ time in the worst case! A diamond mesh can easily produce $2^{N/2}$ alternate paths.*
  * *The fundamental realization is that we do NOT need exponential backtracking because **the shortest path subgraph is strictly a DAG** (Directed Acyclic Graph). Every edge on a shortest path moves strictly from a lower distance to a higher distance ($cost[u] < cost[v]$).*
  * *On a DAG, path counting and longest/shortest paths are textbook dynamic programming problems that take linear time. Even better: because Dijkstra processes vertices in increasing order of distance, it processes vertices in **valid topological order** of that DAG! We don't even need a separate DFS pass—we can compute all four answers directly inside Dijkstra's relaxation loop."*

* **The Core Mental Leap (The Shortest Path DAG & The Two Relaxation Branches)**:
  * **Invariant 1: Positivity Prevents Cycles**:
    Every flight has cost $w \ge 1$. For any edge $(u, v)$ on a shortest path:
    $$cost[v] = cost[u] + w \implies cost[v] > cost[u]$$
    Because distances are strictly monotonically increasing along every edge, no shortest path can ever loop back to a previously visited vertex. The subgraph of all shortest paths is acyclic!
  * **Invariant 2: Branch 1 — Strictly Shorter Path Discovered ($cost[v] > cost[u] + w$)**:
    All previous routes discovered to $v$ were suboptimal and must be discarded immediately:
    - $cost[v] = cost[u] + w$
    - $ways[v] = ways[u]$ *(Inherit only $u$'s paths)*
    - $min\_hops[v] = min\_hops[u] + 1$
    - $max\_hops[v] = max\_hops[u] + 1$
    - Push $\{cost[v], v\}$ to the min-priority queue to propagate this new frontier.
  * **Invariant 3: Branch 2 — Alternate Equal-Cost Path Discovered ($cost[v] == cost[u] + w$)**:
    We have found a new, distinct collection of optimal routes reaching $v$ through $u$ with the exact same minimal cost:
    - $ways[v] = (ways[v] + ways[u]) \pmod{10^9 + 7}$ *(Merge disjoint path counts)*
    - $min\_hops[v] = \min(min\_hops[v], min\_hops[u] + 1)$
    - $max\_hops[v] = \max(max\_hops[v], max\_hops[u] + 1)$
    - **Do NOT push to the priority queue!** For a positive-weight shortest-path edge, $v$'s valid expansion is still pending: its distance is greater than $u$'s. Duplicate fresh entries would propagate its full route count repeatedly.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Multi-Objective Driver Dispatch & Route Redundancy)**:
  > *"When calculating trip routing between downtown and the airport during rush hour, Uber's dispatch engine identifies all routes achieving the absolute lowest expected toll/fare. To evaluate driver resilience against sudden street closures, calculate: (1) the minimum toll, (2) how many distinct street corridors match this lowest toll, (3) the fastest direct route with fewest turn intersections (min hops), and (4) the route maximizing scenic waypoint coverage (max hops) for pooled trips."*

* 🏢 **Meta (Global Edge CDN Backbone Routing & Hop Latency Budgets)**:
  > *"In Meta's global optical network, video chunks travel from origin servers to regional Points of Presence (PoPs). Fiber paths have millisecond transmission delays. Engineers need to: (1) find the lowest-latency delivery path, (2) count how many parallel multi-path TCP (MPTCP) routes exist to maximize bandwidth spraying, (3) identify the route crossing the fewest routing switches to minimize packet serialization jitter, and (4) identify the maximum allowable peering hops before TTL expiration."*

* 🔍 **Google (Google Flights Lowest-Fare Itinerary Search)**:
  > *"Given scheduled flight legs between international hubs, Google Flights must present travel options for price-sensitive passengers: find the absolute lowest airfare between JFK and NRT, count the total number of airline combinations delivering that price, find the non-stop or fewest-layover itinerary (min hops), and find the maximum-layover itinerary for mileage-run enthusiasts seeking maximum loyalty segments (max hops)."*

* 📦 **Amazon (Prime Air Cargo Multi-Leg Sortation Scheduling)**:
  > *"Amazon Air operates a dedicated fleet of cargo freighters across regional fulfillment airports. To route high-priority packages, compute the lowest-fuel-cost flight sequence, the number of redundant backup itineraries in case of weather cancellations, the most direct flight path to minimize tarmac transfer risks, and the maximum-hop flight chain to consolidate packages across intermediate distribution centers."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Destination Unreachable ($cost[N] == \text{INF}$)**:
   - *Verbal Script*: *"If no directed sequence of flights connects city 1 to city $N$, $cost[N]$ remains our infinity sentinel ($10^{18}$). We must check this condition and output `-1` instead of garbage values."*
2. **Single City or Source Equals Destination ($N = 1$)**:
   - *Verbal Script*: *"If $N = 1$, the traveler is already at the destination. The minimum cost is 0, there is 1 valid route (the empty route), 0 minimum hops, and 0 maximum hops. Our base initialization (`cost[1]=0, ways[1]=1, min_hops[1]=0, max_hops[1]=0`) handles this cleanly."*
3. **64-Bit Integer Cost Overflow**:
   - *Verbal Script*: *"A minimum route needs at most $N-1$ flights because all prices are positive. With $N \le 10^5$ and each price at most $10^9$, its sum can approach $10^{14}$, beyond signed 32-bit range. The saved integer macro makes costs and queue values 64-bit."*
4. **Modulo Arithmetic on Path Counts**:
   - *Verbal Script*: *"The number of minimum-cost paths can grow exponentially with graph depth. While $cost$, $min\_hops$, and $max\_hops$ are kept as exact integers, `ways` must be modulo-reduced by $10^9 + 7$ at every addition to prevent 64-bit integer overflow."*
5. **Multiple Parallel Flights Between the Same Pair of Cities**:
   - *Verbal Script*: *"Two flight options may exist from city $u$ to city $v$ with identical or different costs. Adjacency list representation handles multigraphs naturally without deduplication, and Dijkstra's relaxation evaluates each edge independently."*

---

## 4. Common Cross-Questions & Probing Q&A

### Dialogue 1: Why does accumulating `ways` inside Dijkstra guarantee correctness?
* 🗣️ **Interviewer**: *"In Dijkstra, you accumulate `ways[neighbour] += ways[curr_city]` whenever you discover an equal-cost edge. How do you know `ways[curr_city]` itself is final and won't increase later from some other path?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"That is the beauty of strictly positive edge weights ($w \ge 1$)!*
* *Suppose vertex $v$ has minimum distance $D$. Any predecessor $u$ on a shortest path into $v$ must have distance $cost[u] = D - w$. Since $w > 0$, we have $cost[u] < D$.*
* *Dijkstra’s priority queue extracts vertices in strictly non-decreasing order of cost. Therefore, **every possible predecessor $u$ with distance $D - w < D$ is popped and completely processed before $v$ can ever be popped or relax its own outgoing edges**!*
* *By the time $u$ relaxes edge $u \to v$, $ways[u]$ is already 100% complete and finalized. There is zero risk of $ways[u]$ changing later."*

### Dialogue 2: What happens if edge weights could be zero ($w = 0$)?
* 🗣️ **Interviewer**: *"What if some flights are free promotional legs with cost $w = 0$?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"If $w = 0$ is permitted, the algorithm completely breaks!*
* *First, if two nodes have an edge with $w = 0$, $cost[v] = cost[u] + 0 = cost[u]$. Dijkstra could pop them in arbitrary order, meaning $u$ might relax $v$ before $u$'s own paths are finalized.*
* *Second, a zero-cost cycle on a cheapest source-to-destination walk allows arbitrarily many repetitions. Walk count and maximum hops become unbounded; minimum hops can remain finite.*
* *If the shortest-path subgraph remains acyclic, an explicit topological DP handles zero-price edges. With cycles, we must first clarify walks versus simple paths; condensing a cycle alone does not preserve path counts or hop extremes."*

### Dialogue 3: Why don't you push to the priority queue when `cost[neighbour] == curr_cost + w`?
* 🗣️ **Interviewer**: *"In the `else if (cost[neighbour] == curr_cost + neighbour.S)` branch, you update `ways`, `min_hops`, and `max_hops`, but you don't push into the priority queue. Why not?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"Because the distance `cost[neighbour]` did NOT improve!*
* *The node `neighbour` was already inserted into the priority queue with this exact same minimum distance when the first optimal path reaching it was discovered.*
* *If we pushed it again, duplicate fresh entries would re-expand the vertex's complete route count. That can overcount its descendants: in the guide's example, two fresh entries for city 4 would report 6 cheapest routes to city 5 instead of 4. A stale-distance check would not remove those equal-key duplicates."*

### Dialogue 4: Should we skip stale entries with `if (curr_cost > cost[curr_city]) continue;`?
* 🗣️ **Interviewer**: *"In your priority queue loop, I don't see `if (curr_cost > cost[curr_city]) continue;`. Is that safe?"*
* 🧑‍💻 **The Real-Talk Pro Answer**: *"In standard Dijkstra, vertices can be pushed multiple times when shorter paths are discovered. Stale entries with `curr_cost > cost[curr_city]` will eventually pop. Adding `if (curr_cost > cost[curr_city]) continue;` is a vital optimization that prunes these dead entries in $\mathcal{O}(1)$ time.*
* *Without the check, a lower-cost record for the same city has already scanned every outgoing edge. Thus $cost[v] \le cost[u]+w < curr\_cost+w$, and the stale record can neither improve nor tie a neighbor.*
* *The extra work need not be a constant factor. Let $p_u$ count all records popped for city $u$: the program performs $R=\sum_u p_u\,outdegree(u)$ edge inspections. Descending-price parallel flights can make $R$ quadratic in $M$. The saved solution omits the guard; the recommended variant below includes it."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Path Reconstruction (Print the Optimal Route with Minimum Flights)**:
  * *Interviewer Twist*: *"Don't just print the integer hop count. Reconstruct and print the actual sequence of cities $1 \to c_2 \to \dots \to N$ that achieves the minimum price with the fewest flight hops."*
  * *Solution*: Maintain a `parent[v]` array. During relaxation:
    - If `cost[v] > cost[u] + w`: set `parent[v] = u`.
    - If `cost[v] == cost[u] + w` AND `min_hops[u] + 1 < min_hops[v]`: set `parent[v] = u`.
    After Dijkstra completes, trace backwards from $N$ to $1$ via `parent` and reverse the collected path.

* 🎯 **Curveball 2: Critical Flight Identification (Bottleneck / Bridge Edges)**:
  * *Interviewer Twist*: *"Identify all flight connections that appear in EVERY minimum-price route from $1$ to $N$ (i.e. if this flight is cancelled, the minimum price increases)."*
  * *Solution*: Run Dijkstra from source $1$ to get $dist_{1}[u]$ and from destination $N$ on the reversed graph to get $dist_{N}[u]$. An edge $u \to v$ is on a shortest path iff $dist_{1}[u] + w(u, v) + dist_{N}[v] == dist_{1}[N]$.
  * Count the number of shortest paths passing through edge $(u, v)$: $ways_{from\_1}[u] \times ways_{to\_N}[v]$.
  * If this product equals the total shortest paths $ways_{total}[N]$ (evaluated via two distinct prime modulos or BigInt to avoid false hash collisions), that flight is a **critical bridge** on all optimal itineraries!

* 🎯 **Curveball 3: Top-$K$ Shortest Routes (Yen's Algorithm / Eppstein's Algorithm)**:
  * *Interviewer Twist*: *"Instead of only the absolute cheapest price, return the $K$ cheapest routes from $1$ to $N$ (e.g. $K = 10$)."*
  * *Solution*: Maintain a min-heap tracking the top-$K$ distances at each node, or use Eppstein's Algorithm ($\mathcal{O}(M + N \log N + K)$) / Yen's Algorithm ($\mathcal{O}(K \cdot N (M + N \log N))$) to find deviations from prior shortest paths.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Approach: Single-Pass Dijkstra with Stale Guard

```cpp
using namespace std;

void solve_flight_details(int n, int m, const vector<vector<pair<int, int>>>& adjL) {
    const long long INF = 1e18;
    const int MOD = 1e9 + 7;

    vector<long long> cost(n + 1, INF);
    vector<long long> ways(n + 1, 0);
    vector<long long> min_hops(n + 1, 0);
    vector<long long> max_hops(n + 1, 0);

    // Min-priority queue: {current_cost, current_node}
    priority_queue<pair<long long, int>, 
                   vector<pair<long long, int>>, 
                   greater<pair<long long, int>>> pq;

    cost[1] = 0;
    ways[1] = 1;
    min_hops[1] = 0;
    max_hops[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [curr_cost, u] = pq.top();
        pq.pop();

        // Stale entry guard: skip if we've already found a strictly cheaper path
        if (curr_cost > cost[u]) continue;

        for (const auto& [v, weight] : adjL[u]) {
            long long new_cost = curr_cost + weight;

            if (cost[v] > new_cost) {
                // Strictly cheaper path found: overwrite all state
                cost[v] = new_cost;
                ways[v] = ways[u];
                min_hops[v] = min_hops[u] + 1;
                max_hops[v] = max_hops[u] + 1;
                pq.push({cost[v], v});
            } else if (cost[v] == new_cost) {
                // Alternate optimal path found: accumulate ways & update extrema
                ways[v] = (ways[v] + ways[u]) % MOD;
                min_hops[v] = min(min_hops[v], min_hops[u] + 1);
                max_hops[v] = max(max_hops[v], max_hops[u] + 1);
            }
        }
    }

    if (cost[n] == INF) {
        cout << -1 << "\n";
    } else {
        cout << cost[n] << " " << ways[n] << " " 
             << min_hops[n] << " " << max_hops[n] << "\n";
    }
}
```

### Alternative Approach: Two-Pass (Dijkstra + Explicit DAG DP)

```cpp
using namespace std;

// Pass 1: Standard Dijkstra computes distances
// Pass 2: Filter edges where cost[v] == cost[u] + w to form Shortest Path DAG
// Pass 3: Kahn's Algorithm / Topological Sort computes ways, min_hops, max_hops
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Single-Pass Dijkstra DP (Saved Code, no stale guard)** | O(N + M + M log(M + 2) + R) | O(N + M) | Low–Moderate | Preserved implementation; correct with positive weights but may rescan many obsolete records. |
| **Single-Pass Dijkstra DP with stale guard (suggested variant)** | O(N + M + M log(M + 2)) | O(N + M) | Low–Moderate | Same transitions, with obsolete records rejected before scanning outgoing edges. |
| **Two-Pass (guarded Dijkstra + DAG Kahn's DP)** | O(N + M + M log(M + 2)) | O(N + M) | Moderate | Useful when separating distances from path-count DP; not implemented in the saved source. |
| **SPFA / Bellman-Ford DP** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(N + M)$ | Low | Never recommended for graphs with all-positive weights; will TLE on $N = 10^5$. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Missing Modulo Operation on Path Counts**:
   * *Bug*: Writing `ways[v] += ways[u];` without `% MOD`.
   * *Consequence*: The number of shortest paths in dense graphs easily exceeds $2^{63} - 1$, causing integer overflow and incorrect output. Always compute `(ways[v] + ways[u]) % MOD`.
2. **Missing Stale Heap Entry Guard**:
   * *Bug*: Omitting `if (curr_cost > cost[u]) continue;`.
   * *Consequence*: Redundant vertex expansions occur for obsolete priority queue entries, increasing runtime on dense graphs with frequent edge relaxations.
3. **Pivoting on Base State ($1$ vs $0$ Initializations)**:
   * *Bug*: Setting `ways[1] = 0` or forgetting that `min_hops[1] = 0` and `max_hops[1] = 0`.
   * *Consequence*: Initializing `ways[1] = 0` causes all downstream path counts to remain 0. The source node must start with `ways[1] = 1`.
4. **32-Bit Arithmetic Overflow on Distance**:
   * *Bug*: Using ordinary 32-bit integers for costs or queue prices without the saved code's integer macro.
   * *Consequence*: A route sum can approach $10^{14}$. In this source, `#define int long long` makes `vector<int>` and `pii` use 64-bit values; a rewrite without that macro must choose 64-bit types explicitly.

---

## 8. Complexity in Plain English

* **Time for the saved source**:
  * Building `adjL` and initializing arrays costs O(N + M).
  * There are at most M strict distance improvements, plus the source record. A lazy heap can contain O(M) entries; total heap work is O((M + 1) log(M + 2)).
  * Let `p[u]` count every pop for city `u`, including obsolete records. The neighbor loop performs `R = sum(p[u] * outdegree(u))` inspections.
  * Total time is O(N + M + (M + 1) log(M + 2) + R). A directed multigraph can force R = O(M²); simple directed graphs give R = O(N*M).
  * Adding the suggested stale guard makes R = O(M), giving O(N + M + M log(M + 2)). No runtime benchmark is implied by these bounds.

* **Space for the saved source**:
  * `adjL` stores N + 1 vectors and M directed `(destination, weight)` pairs: O(N + M).
  * The four state vectors occupy O(N).
  * The priority queue can hold O(M) records, including obsolete prices.
  * Auxiliary space excluding `adjL` is therefore O(N + M); total space including it is also O(N + M). Container overhead and reserved capacity affect exact bytes.
