---
title: "Gotham Rises — DFS components and facility costs"
aliases:
  - "Gotham Rises — recursive DFS visual guide"
  - "Roads and Libraries — component cost walkthrough"
type: approach
topic: graphs
patterns:
  - connected_components
  - spanning_tree
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/connected_components
  - dsa/pattern/spanning_tree
parent_problem: "[[Graphs/gotham_rises/problem]]"
approach: dfs_components
note_read_min: 15
focus_recall_min: 5
estimate_basis: "Trace five worked drawings, DFS return counts, the road/facility exchange proof, equal-cost ties, and the actual implementation's graph and stack costs"
---

# Gotham Rises — DFS components and facility costs

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Connected components](../../Patterns/connected_components.md)

**Read and trace:** about 15 minutes, included in the parent problem's learning budget. **Focused recall:** about 5 minutes for this approach. The parent owns your review status and dates.

**Pattern:** undirected connected components + a spanning forest + a local price comparison. **Difficulty:** intermediate practice, a mentor estimate. **Interview framing:** Uber, Meta, Google, Amazon; these are practice analogies, not claims about their actual questions or systems.

**Implemented approach:** recursive `dfs(node)` returns a component size; `solve()` prices it. Time **O(N + M)** per test case; auxiliary space **O(N)** excluding adjacency storage; total space **O(N + M)**. This folder has one implemented approach, so there are no sibling guides. The complete original program is [solution.cpp](./solution.cpp).

## 1. The mental leap: each island pays its own bill

Let's break this down together. A facility does not have to sit in every city. It only has to be reachable from every city. Picture a group of towns sharing one emergency station through roads that you choose to repair.

The important boundary is an **existing connected component**: towns on separate islands cannot share a facility because there is no repairable road between them. DFS finds those islands. It does not decide where a facility sits, and it does not need to sort roads.

![Seven numbered cities split into components of sizes four, two, and one; a feasible repair forest gives each component a facility](./assets/dfs_components_diagram1_islands_and_forest.svg)

Read the picture from top to bottom:

1. The input has cities `1..7` and roads `(1,2), (2,3), (3,1), (3,4), (5,6)`. The circle labels are city identities. The triangle among `1,2,3` is a cycle; city `7` stands alone.
2. DFS finds sizes **4, 2, 1**. A square above a city represents a facility. Blue roads are available input roads; green roads are one feasible set of repaired roads.
3. With `c=5` and `r=2`, the four-city island needs one facility and three roads. The two-city island needs one facility and one road. City `7` needs its own facility and zero roads.
4. Road `(1,3)` is available but unnecessary in the pictured forest. Paying to repair that extra cycle edge cannot improve access.

The bottom picture is a **witness that the cost is achievable**. Your program outputs only the minimum cost, not those facility locations or repaired edges. The shown forest happens to match the DFS discovery edges for the listed input order, but the code does not store a forest.

## 2. Follow the actual DFS: count cities, not roads

Think of each DFS call as a person saying, “I'll count myself, then ask every unvisited neighbor how many new towns they found.” The answers flow back up the call stack.

![DFS descends through cities one, two, three, and four; visited flags stop the cycle and return counts grow from one to four](./assets/dfs_components_diagram2_stack_and_returns.svg)

Use the same edge insertion order as above. `adjL[1]` is `[2,3]`; `adjL[2]` is `[1,3]`; `adjL[3]` is `[2,1,4]`; `adjL[4]` is `[3]`.

**① Enter and mark.** `dfs(1)` sets `visited[1]=1` and starts `count=1`. It calls `dfs(2)`, which skips already visited city `1`, then calls `dfs(3)`. City `3` skips `2` and `1`, then calls `dfs(4)`. The red cross on the `3–1` road marks a skipped traversal, not deletion of that road from `adjL`.

At the deepest snapshot, `visited[1..7]` is **`[1,1,1,1,0,0,0]`**. The orange frame is the active top call, `dfs(4)`. All four frames have local `count=1` at this instant: parents have not yet received a child's return value.

**② Return and add.** City `4` has no unvisited neighbor and returns `1`. City `3` adds that answer to its own `1` and returns `2`. City `2` returns `3`. City `1` receives `3`, skips its now-visited neighbor `3`, and returns **`4`**.

**Continue the outer loop.** `i=2,3,4` are skipped. `i=5` starts a second DFS and returns `2`; `i=6` is skipped. `i=7` returns `1`. These are separate calls from the outer loop, not children of `dfs(1)`.

Why mark before exploring neighbors? The graph is undirected: every road appears in both endpoint lists, and cycles can lead back to earlier cities. An entry mark ensures that each city creates one DFS frame and contributes exactly one to its component's count. A self-loop or duplicate road, if allowed by the input, cannot count a city twice; it still adds adjacency work.

## 3. The price switch: a road replaces a facility

Once a component's size `S` is known, you can stop thinking about its exact shape. All roads cost the same `r`, and every facility costs the same `c`.

![The same three cities use one facility plus two roads or three facilities; cheap roads favor sharing, expensive roads favor local facilities, and equal prices tie](./assets/dfs_components_diagram3_cost_threshold.svg)

The left plan repairs two roads and builds one facility. The right plan builds three facilities and repairs none. Circles keep the same city identities in both plans; a square marks each facility. In row ②, the right plan leaves the existing roads unrepaired.

| Prices on the same three-city component | One facility, two roads | Three facilities, zero roads | Choice |
| --- | --- | --- | --- |
| `c=5, r=2` | `5+2+2=9` | `5+5+5=15` | Share one facility |
| `c=2, r=5` | `2+5+5=12` | `2+2+2=6` | Build in every city |
| `c=3, r=3` | `3+3+3=9` | `3+3+3=9` | Either plan is optimal |

The third row compares the totals for the two plans above. **Equality is a tie, not a strict saving.** In fact, an intermediate plan with two facilities and one road also costs `9`. Your code tests `r > c`, so equality takes the one-facility branch. That is correct.

For a component of size `S`, the code charges:

- If `r > c`: **`S*c`**.
- Otherwise: **`c + (S-1)*r`**.

**A concrete trap:** for the first input's four-city component, repairing all four available roads costs `5+4*2=13`. Three roads suffice and cost `11`. Counting roads instead of cities would overpay for the triangle.

**A practice story:** imagine an Uber-style recovery exercise in which each depot needs access to a charging station. A road repair costing `2` can let another depot share a station costing `5`. If those prices swap, each depot should get its own station. The same exercise can use Meta-style cache access, Google-style service access, or Amazon-style scanning stations; the uniform price and connectivity assumptions are what make this reasoning work.

## 4. Why it works: watch a tree split into smaller groups

Let's test the tempting middle ground: “What if I build two or three facilities?” Start with a four-city spanning tree. Cut one repaired road, then put a new facility in the group that lost access to the original one.

![A four-city chain loses one repaired road at each step and gains one facility, increasing cost from eleven to fourteen, seventeen, and twenty](./assets/dfs_components_diagram4_tree_cut_proof.svg)

The chain here is a separate small proof example: its available roads are `(1,2), (2,3), (3,4)`. It illustrates the exchange on any spanning tree. Red crosses mark roads left unrepaired; each newly separated group receives a square facility.

With `c=5, r=2`:

1. One facility + three roads costs **11**.
2. Cut `(3,4)` and build a facility at `4`: two facilities + two roads costs **14**.
3. Cut `(2,3)` and build at `3`: three facilities + one road costs **17**.
4. Cut `(1,2)` and build at `2`: four facilities + zero roads costs **20**.

Each step removes a cost of `2` and adds a cost of `5`, so the total rises by `3`. If `r > c`, that same exchange reduces the cost. If `r=c`, it leaves the cost unchanged.

### The five-second proof, expanded just enough

Within an original component of `S` cities, suppose the repaired roads form `k` connected groups. Every group needs a facility, and connecting those groups internally needs at least `S-k` roads in total. For nonnegative costs, extra facilities and cycle edges cannot improve the minimum. A spanning tree cut into `k` pieces achieves this bound:

`cost(k) = k*c + (S-k)*r = S*r + k*(c-r)`.

This changes by `c-r` for each added facility. Therefore an optimum occurs at `k=1` when `r<c`, at `k=S` when `r>c`, and at every `k` when prices tie. Components are disjoint, so their independently optimal costs add to the global optimum.

### What the actual implementation costs

Each undirected road is inserted twice, so all adjacency lists together hold **`2*M` entries**. DFS scans those entries once overall and enters each of the `N` cities once. The outer loop checks `N` flags. That gives **O(N+M) time**, including reading and building the graph.

`visited` uses O(N) space. A chain of `N` cities can produce `N` simultaneously active recursive calls, giving O(N) worst-case stack space. `adjL` stores O(N+M) data. Total space is **O(N+M)**, with **O(N) auxiliary space** when adjacency storage is excluded.

The branch for expensive roads is inside the component loop **after** `dfs(i)`. Your program still constructs the graph and traverses it when `r>c`. An alternative implementation could consume the input and compute `N*c` directly in that case; that optimization is not implemented here.

## 5. Thirty-second rapid revision

![The outer loop processes roots one, five, and seven; their component sizes four, two, and one advance the accumulator from zero to eleven, eighteen, and twenty-three](./assets/dfs_components_diagram5_interview_flashcard.svg)

Follow the arrows. Purple cells show returned `component_size`, not stored component IDs. Green cells show `res` after each component. The isolated city is the useful final check: `S=1` still pays `c`, with zero roads.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Three disconnected city groups | No road between islands | “Each original component must supply its own facility access.” |
| 2 | Four call frames, then returns `1,2,3,4` | Every city counts once | “I mark on entry and sum newly explored subtree sizes.” |
| 3 | One square vs three squares | Replace a road with a facility | “Compare `r` and `c`; equality permits multiple optimal plans.” |
| 4 | Tree cuts add `3` each | The marginal price stays constant | “For `k` groups the cost is `k*c+(S-k)*r`, so an endpoint is optimal.” |
| 5 | `res: 0 → 11 → 18 → 23` | Add independent bills | “I sum component costs in 64-bit arithmetic; runtime is O(N+M).” |

**Say it in one breath:** “DFS gives each connected component's size. If a road costs more than a facility, build locally in every city; otherwise one facility and a spanning tree suffice. Sum the independent component costs in 64-bit integers. The code takes O(N+M) time and O(N) auxiliary space.”

## 6. Source implementation and the guards to remember

The authoritative, complete program is [solution.cpp](./solution.cpp). Its graph logic is in **`dfs(int node)`** and **`solve()`**, with **`main()`** reading the test-case count. The original code has been preserved. Read those functions alongside the five drawings rather than treating a rewritten implementation as a second approach.

| Source detail | Why it matters |
| --- | --- |
| `cin >> N >> M >> c >> r` | Input reads facility cost before road cost, despite the variable declaration listing `r` before `c`. |
| `adjL.assign(N+1, vi())` | Reinitializes the graph for each test case; city indices are `1..N`. |
| Both `push_back` calls per road | Reachability is undirected. |
| `visited.assign(N+1, 0)` | Clears earlier test-case state. Index `0` is unused. |
| `visited[node] = 1`, then `count = 1` | Marks a city before following roads and counts itself. |
| `if(!visited[neighbour])` | Stops reverse-road and cycle revisits. |
| `count += dfs(neighbour)` | Adds only newly discovered cities. |
| `if(!visited[i])` in `solve()` | Prices each component once, including isolated cities. |
| `r > c` | Equality uses the spanning-tree cost; that branch remains optimal. |
| `#define int long long` | Counts, prices, products, and `res` use 64-bit arithmetic. |
| `int32_t main()` | Keeps `main`'s return type valid despite the integer macro. |

**Three checks before you close the guide:** Can you reproduce `23` from the seven-city example? Can you explain why a cycle adds no paid road? Can you name the valid tied plans when `c=r`?

For a worst-case chain, recursion depth grows with `N`; the recursive implementation has no explicit stack-depth guard. An iterative DFS or BFS can address that limitation, but neither is implemented in this folder. DSU is another unimplemented alternative: it can count merges without keeping an adjacency list, while the current code offers a direct recursive component trace.

An illustrative overflow check is `N=100000, c=100000`, giving `N*c=10000000000`, beyond signed 32-bit range. This is a numerical example, not a claim about statement constraints that were not provided.

For further recall, contrast this with [articulation points](../articulation_points/problem.md): both traverse an undirected DFS tree, but here we only need component sizes, while that problem tracks which vertex removals break connectivity.
