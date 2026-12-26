---
title: "Flight Details — Dijkstra with four path metrics"
aliases:
  - "Flight Details — Dijkstra visual walkthrough"
  - "Investigation — shortest route counts and flight extremes"
type: approach
topic: graphs
patterns:
  - dijkstra
  - shortest_path_dag
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
  - dsa/pattern/shortest_path_dag
parent_problem: "[[Graphs/flight_details/problem]]"
approach: dijkstra_path_metrics
note_read_min: 18
focus_recall_min: 6
estimate_basis: "Trace five numerical diagrams, four coupled array updates, positive-weight processing order, equal-cost queue behavior, and the saved implementation's stale scans"
---

# Flight Details — Dijkstra with four path metrics

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Shortest path DAG pattern](../../Patterns/shortest_path_dag.md)

**Read and trace:** about 18 minutes, included in the parent's learning budget. **Focused recall:** about 6 minutes. Review status and dates belong to the parent problem.

**Pattern:** Dijkstra + counting and minimum/maximum flight counts among cheapest routes. **Difficulty:** intermediate graph practice, a mentor estimate. **Practice company framing:** Uber, Meta, Google, Amazon; these are analogies, not claims about actual interview questions or internal systems.

**Source:** the complete implementation is [solution.cpp](./solution.cpp), entry function `solve()`. This folder has one implemented approach and no sibling guides. The stale-guard code in the parent's alternatives section is a suggested variant, not another saved implementation.

**Actual bounds:** O(N + M + (M+1) log(M+2) + R) time, where `R` counts all outgoing edge inspections, including stale pops; O(N+M) auxiliary space excluding graph storage, because the queue can contain O(M) records. `R` can be O(M²) in a directed multigraph. The familiar O(N+M+M log(M+2)) bound requires skipping stale records, a guard absent from the saved code.

The official problem has positive directed flight prices, `N ≤ 100000`, `M ≤ 200000`, and prices at most `1000000000`; it guarantees a route to the destination. The saved program additionally prints `-1` for unreachable input. [CSES Investigation statement](https://cses.fi/problemset/task/1202/).

## 1. The mental leap: keep four facts about the cheapest routes

Let's break this down together. Dijkstra already answers, “What is the cheapest price to reach this city?” We can attach three more facts to that same cheapest-price group: how many ways reach it, and the smallest and largest number of flights they use.

Think of a travel desk keeping all equally cheap offers. A cheaper offer replaces the old group. An equally cheap offer joins it. A more expensive offer contributes nothing.

![A directed five-city flight network has seven shortest-path edges and two excluded expensive flights; the final destination arrays contain ten, four, two, and three](./assets/dijkstra_path_metrics_diagram1_shortest_routes.svg)

Our running example has the following nine flights, in this input order:

| From | To | Price |
| --- | --- | --- |
| 1 | 5 | 12 |
| 1 | 2 | 2 |
| 1 | 3 | 4 |
| 1 | 4 | 9 |
| 2 | 4 | 3 |
| 2 | 5 | 8 |
| 3 | 4 | 1 |
| 3 | 5 | 6 |
| 4 | 5 | 5 |

Circle numbers are city identities; numbers next to arrows are flight prices. Green arrows are the flights that survive in the final shortest-path subgraph. The crossed red arrows `1→4` at price `9` and `1→5` at price `12` cannot belong to a cheapest route here. The code does not remove them from `adjL`; it simply rejects their worse candidates.

The four bottom cells refer to **city 5**, not four different cities:

| Array | Meaning | Final value |
| --- | --- | --- |
| `cost[5]` | Cheapest total price | 10 |
| `ways[5]` | Number of routes at that price, modulo `MOD` | 4 |
| `min_hops[5]` | Fewest flights among those routes | 2 |
| `max_hops[5]` | Most flights among those routes | 3 |

The two hop counts optimize **within the cheapest-price group**. The direct flight uses only one hop, but costs `12`, so it does not determine `min_hops[5]`.

## 2. Replace or merge: watch the exact arrays change

Each edge offers a candidate price `curr_cost + neighbour.S`. Remember that an adjacency pair stores **`(destination, weight)`**, while a queue pair stores **`(cost, city)`**. The same `.F` and `.S` aliases therefore mean different things in those two containers.

![Four successive valid queue pops replace the expensive city-four and city-five states, merge equal alternatives from city three, and propagate two paths from city four](./assets/dijkstra_path_metrics_diagram2_replace_and_merge.svg)

Every row of cells is ordered **`[cost, ways, min_hops, max_hops]`**. The snapshot is taken after all outgoing edges of the indicated city are processed.

**① Pop `(0,1)`.** The source has `[0,1,0,0]`: there is one empty route with zero flights. City `4` receives `[9,1,1,1]`; city `5` receives `[12,1,1,1]`. Cities `2` and `3` also receive `[2,1,1,1]` and `[4,1,1,1]`.

**② Pop `(2,2)`: strictly cheaper means replace.** Edge `2→4` offers `2+3=5`, beating `9`. City `4` becomes `[5,1,2,2]`. Edge `2→5` offers `2+8=10`, beating `12`, so city `5` becomes `[10,1,2,2]`.

All four fields change together. Keeping the old route count would wrongly preserve expensive offers. The new hop counts come from the predecessor plus one; the old one-flight minimum must also be discarded. Both improvements push new queue entries. The old `(9,4)` and `(12,5)` records remain in the heap.

**③ Pop `(4,3)`: equally cheap means merge.** Edge `3→4` offers `4+1=5`; edge `3→5` offers `4+6=10`. Both tie. City `4` becomes `[5,2,2,2]`; city `5` becomes `[10,2,2,2]`. There is **no new queue push** on either equality.

**④ Pop `(5,4)`: a predecessor can carry several routes.** City `4` already has two cheapest incoming routes. Edge `4→5` extends both of them. Its candidate price is `5+5=10`, so `ways[5]` changes from `2` to `2+2=4`. These new routes each have three flights. The minimum stays `2`, and the maximum becomes `3`.

The destination ends at **`[10,4,2,3]`**. In a larger example, every tie addition uses `(ways[v] + ways[u]) % MOD`; price and hop counts are not reduced modulo anything.

## 3. The actual heap: old prices are still waiting

Imagine a queue ticket showing an old quote. A cheaper quote does not erase that ticket from a binary heap. Your program inserts another record instead.

![A binary min-heap holds fresh and obsolete price-city pairs; city four is scanned at price five and again at the obsolete price nine, which cannot change the destination state](./assets/dijkstra_path_metrics_diagram3_stale_heap_scans.svg)

The upper drawing is a valid min-heap snapshot after city `2` is processed. Its parent-child structure obeys pair ordering: smaller price first, then smaller city ID on equal prices. It is one valid internal layout; the algorithm only relies on the next minimum, not a specific backing-array arrangement.

The red records `(9,4)` and `(12,5)` have become obsolete. City `3` is popped next and updates the counts. Then the lower drawing follows two expansions of city `4`:

1. **Fresh `(5,4)`** scans `4→5`, offers `10`, and merges its two routes. The destination becomes `[10,4,2,3]`.
2. **Stale `(9,4)`** still scans `4→5`, because the saved program has no stale-entry guard. Its candidate `14` is worse than `cost[5]=10`. Both update branches reject it; the four destination cells stay unchanged.

Later, `(10,5)` and the stale `(12,5)` are popped. City `5` has no outgoing flights in this example, so neither changes anything.

### Why stale scans preserve correctness here

For a stale `(D,u)`, `D > cost[u]`. The lower-cost record for `u` has already been processed, since the heap extracts smaller prices first. Each outgoing edge `u→v` has therefore already ensured `cost[v] ≤ cost[u]+w`. Its stale candidate satisfies `D+w > cost[u]+w ≥ cost[v]`, so it can neither improve nor tie `v`. That is why these records waste scans without adding routes under the positive-price assumptions.

### Why pushing again on equality is a different bug

Suppose city `3` pushed another `(5,4)` after its equal-cost update. The heap would now contain two **fresh records with the same price** for city `4`. Both would expand the full `ways[4]=2`. They would add `2` twice to city `5` and produce **6 ways instead of 4**. A stale-distance check would reject neither duplicate, because both prices equal `cost[4]`.

So the no-push equality rule prevents duplicate counting. The missing stale guard concerns runtime; it does not cause that counting bug in the saved program.

## 4. Why positive prices make the DP ready on time

Let's look at the cities on a price ruler. A flight on a cheapest route always moves from a smaller final price to a larger one. That is what lets a predecessor finish collecting its incoming routes before it passes them onward.

![Cities are positioned by final cost zero, two, four, five, and ten; all shortest-path arrows advance right, and route counts merge from cities two and three before city four contributes to city five](./assets/dijkstra_path_metrics_diagram4_distance_order.svg)

The top ruler records the final costs **`0,2,4,5,10`**. City identities are still **`1,2,3,4,5`**. Each green flight moves right because its price is positive.

City `2` at cost `2` and city `3` at cost `4` both reach city `4` at cost `5`. Thus both contributions are in place before `(5,4)` is popped. The bottom strip makes the counting visible: cities `2` and `3` each carry one route; their contributions merge into two at city `4`; city `5` receives one directly from each of them plus two through city `4`.

### The five-second proof

For a shortest-path predecessor `u` of `v`, `cost[v]=cost[u]+w` and `w>0`, so `cost[u]<cost[v]`. Dijkstra processes the valid lower-price record first. All cheapest incoming contributions to `v` are therefore collected before `v` is expanded.

On strict improvement, every previously known route to `v` costs more and must be discarded. On equality, extending the predecessor's routes contributes a disjoint group distinguished by its last flight, so counts add and hop extremes take minimum/maximum. This proves the four coupled updates. Strictly increasing cost also rules out a cycle within the shortest-path subgraph.

Equal-price **cities** may be popped in city-ID order, but a positive-price shortest-path edge cannot connect them. That tie-breaking cannot violate the predecessor order.

### What changes if a flight is free?

The proof depends on **strict** positivity. As a counterexample, allow flights `1→2(1), 1→3(1), 3→2(0), 2→4(1)`. Pair ordering pops city `2` before city `3` at price `1`. City `2` forwards one route to `4`; city `3` later adds the second route to `2`, which is not re-expanded. The program reports one route to `4`, although there are two, with hop counts two and three.

A zero-cost cycle on a cheapest source-to-destination walk can also make walk count and maximum hops unbounded. Minimum hops can still be finite. Counting simple paths is a different problem; condensing a cycle does not automatically preserve those counts or hop extremes. These cases are outside the saved algorithm's assumptions.

### What the saved implementation really costs

Let `p[u]` be the number of queue records popped for city `u`, including stale records, and let `outdegree(u)` be its number of stored outgoing flights. The actual edge inspection count is:

`R = sum over u of p[u] * outdegree(u)`.

There are at most `M` successful strict improvements, plus the initial source record. Stale scans cannot improve a distance. Thus total heap records are O(M+1), heap time is O((M+1) log(M+2)), and graph/array initialization costs O(N+M). The saved runtime is **O(N+M+(M+1) log(M+2)+R)**.

This extra work need not be a constant factor. Give city `1` parallel flights to city `2` at descending prices `p,p-1,…,1`, followed by `q` parallel flights `2→3`, each priced `1`. The source pushes `p` records for city `2`; without a guard, all `p` records inspect all `q` outgoing flights. That is `p*q` scans using only `M=p+q` input flights, yielding a quadratic worst case. A simple directed graph has the bound `R=O(N*M)` instead.

With a stale check before the neighbor loop, only a city's valid expansion scans its outgoing flights, and `R` becomes O(M). That yields **O(N+M+M log(M+2))** time. For simple graphs this is commonly written O((N+M) log N). The suggested guard in `problem.md` is not present in `solution.cpp`.

The four state vectors occupy O(N). A lazy heap can hold O(M) pending pairs even though there are only N cities. Hence **auxiliary space excluding `adjL` is O(N+M)**; including the graph it is still O(N+M). There is no recursion stack in this implementation.

## 5. Thirty-second rapid revision

![Four concrete flight chains all total ten: two use two flights and two use three; the four output cells are ten, four, two, and three](./assets/dijkstra_path_metrics_diagram5_interview_flashcard.svg)

Read each lane aloud. `1→2→5` costs `2+8=10`. `1→3→5` costs `4+6=10`. The other two lanes pass through city `4` and still cost `10`, but use three flights. You can now explain each output cell without relying on a memorized formula.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Expensive crossed flights | Optimize hops only among cheapest routes | “The one-hop direct flight costs more, so it is excluded.” |
| 2 | City-four state `9 → 5` | Replace the whole old group | “A cheaper candidate overwrites count and both hop extremes.” |
| 3 | City-five ways `2 → 4` | A predecessor can carry multiple routes | “A tie adds `ways[u]`, not just one.” |
| 4 | Price ruler `0,2,4,5,10` | Predecessors finish first | “Positive prices put every shortest predecessor earlier in the queue.” |
| 5 | Red `(9,4)` heap ticket | Old records still cost work | “The saved code rescans stale records; a stale guard is needed for the usual runtime bound.” |

**Say it in one breath:** “I use Dijkstra and keep cheapest price, route count, and minimum and maximum flight counts for each city. A cheaper candidate replaces all four fields; an equal candidate adds routes and merges hop extremes without another push. Positive prices ensure predecessor states are complete. The saved version omits a stale-entry guard, which affects its runtime.”

## 6. Read the preserved implementation with the drawings

The full source is [solution.cpp](./solution.cpp), especially `solve()` from graph input through its output branch. It is preserved exactly. The table below connects the code's details to the trace:

| Source detail | Why it matters |
| --- | --- |
| `adjL[u].push_back({v, w})` | Stores a directed flight; there is no reverse insertion. Parallel flight records remain distinct choices. |
| `cost` begins at `INF` | No route is known yet; `ways` and both hop vectors begin at zero. |
| `cost[1]=0`, `ways[1]=1` | The empty route seeds all downstream counts. Both source hop counts are zero. |
| `greater<pii>` | Makes the queue a min-heap of `(cost, city)` pairs. |
| `curr.S`, `curr.F` | Extract city and historical queue price, respectively. |
| `neighbour.F`, `neighbour.S` | Extract destination and weight, respectively. |
| The strict `if` branch | Replaces every state field and pushes the improved price. |
| The equal `else if` branch | Adds counts modulo `MOD`, merges extrema, and does not push. |
| No stale check before `for` | Every obsolete pop still scans that city's adjacency list. |
| `#define int long long` | State values, products/sums, edge weights, and queue values use 64-bit integers. |
| `int32_t main()` and commented test-count input | Processes one graph, rather than reading a leading test-case count. |
| `if(cost[N] == INF)` | Prints `-1` on unreachable input; otherwise prints the four metrics in their shown order. |

An unreachable city's zero hop values do not represent a valid route; check its cost sentinel first. When `N=1`, the result is `0 1 0 0` under the positive-price model. A positive self-loop cannot improve or tie a cheapest route. `INF=10^18` exceeds any minimum path sum under the official bounds; minimum routes cannot benefit from positive cycles.

For a practice analogy, a Google-style fare search can display the number of cheapest itineraries and their transfer extremes. An Uber-style street network, Meta-style packet network, or Amazon-style cargo network fits only if edge weights are positive and path identity is clearly defined. Flight timetables, capacity, and latency constraints require additional modeling; the four arrays alone do not handle them.

An unimplemented alternative is to compute distances first, retain edges satisfying `cost[v]=cost[u]+w`, then run a separate DP in topological order. It makes the two ideas explicit but requires an extra pass. Compare [topological labelling](../topological_labelling/problem.md): that problem explicitly constructs an order, while positive shortest-path distances supply the needed order here.

**Before closing:** reproduce `[10,4,2,3]`, explain why equality does not push, and identify the exact location where a stale guard would go. Revisit the parent after actual learning; generating this guide does not record a completed review.
