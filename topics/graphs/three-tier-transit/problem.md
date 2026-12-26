---
title: Three-Tier Transit Network (6 Pseudo-Nodes Dijkstra)
aliases:
- Three-Tier Transit Network
- City Tiers Airways and Roadways
- Inter-Tier Flight Routing
- Multimodal City Routing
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
estimate_basis: Auxiliary graph reduction with 6 directional pseudo-nodes, preventing O(N^2) dense inter-tier edges and 0-cost intra-tier shortcuts, solved via multi-source Dijkstra
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: b8e667b4-e3d8-5dc9-9b73-3a20c7bb39ba
---

# Three-Tier Transit Network — Revision Sheet

[Home](../../../Study_Home.md) · [Graphs](../README.md) · [Dijkstra](../../../patterns/dijkstra.md) · [Hub reduction](../../../patterns/state-reduction.md) · [Source](solution.cpp)

**Budgets:** read 3 min · complete review 6 min · first learning 35 min · timed re-solve 20 min.

| Main approach | Time / auxiliary space | Read and trace |
| --- | --- | --- |
| [Split hubs + multi-source Dijkstra](hub-dijkstra.md) | O((N + M) log(N + M)) / O(N + M) | 4 min |

**Core review:** pitch, Concept and Mistakes (1 min), main guide (4 min), recall (1 min). Reading and diagram tracing are included in these 6 minutes.

**Problem in plain English:** Three city tiers share bidirectional roads and flights. Every cross-tier city pair can fly: `1↔2` costs `a`, `2↔3` costs `b`, `3↔1` costs `c`. Direct same-tier flights do not exist. Return each city's minimum cost to any Tier 1 city, or `-1`. Costs are nonnegative.

**Quick pitch:** “Compress flights with six directional hubs; seed Dijkstra with every Tier 1 city.”

### 1. Concept — what knowledge applies?

- **Group hub reduction:** Share identical flight choices rather than constructing every city pair.
- **Multi-source Dijkstra:** Nearest seeded city under nonnegative weights.

### 2. Framework — how do I recognize it?

- Uniform all-to-all tier costs → O(N²) naive flight edges → shared hubs.
- No direct same-tier flights → separate arrival and departure → no internal bridge.
- Symmetric travel → city-to-Tier 1 equals Tier 1-to-city distance. Auxiliary edges remain directed; no transpose is needed.

**Hypothetical company stories:** Uber shuttles, Meta caches, Google services, Amazon hubs: shared group transfers versus individual links.

### 3. Form — which reusable solution shape?

**Invariant:** Each compressed flight represents a legal inter-tier flight of equal cost; arriving and departing again requires a real city.

1. Keep both directions of every road. Allocate `t1_in/out`, `t2_in/out`, `t3_in/out` beyond `n`.
2. Add `city → tier_out` and `tier_in → city`, each costing zero.
3. For each tier pair, add reciprocal `out → other_in` arcs: e.g., `t1_out → t2_in` and `t2_out → t1_in` cost `a`.
4. Seed all Tier 1 cities at zero. Relax improving distances; skip popped records when `d > dist[u]`.
5. Return original-city distances, replacing `INF` with `-1`.

### 4. Tactics — what should I reuse elsewhere?

- Split hubs when shared entry/exit must not imply free within-group movement.
- Compare roads, direct flights and transfers together; no greedy choice of transportation mode.
- Use `long long`; finite path costs must remain below `INF = 1e18` without overflowing additions.

### 5. Mistakes & distinctions — what could go wrong?

- One hub or a zero-cost `out → in` bridge → invented same-tier shortcut.
- Empty transfer tier → no city connects its arrival and departure hubs; `a + b` may be unavailable.
- No Tier 1 → all outputs `-1`. With Tier 1 present and finite flight costs, even road-isolated cities can reach it. Tier 1 cities cost zero.
- **Demo comment mismatch:** city `3` costs **25**, via city `4`'s cost-5 road, rather than 30. Outputs: `[0,20,25,20,30]`.

**Complexity:** `N + 6` vertices and `2M + 2N + 6` directed edges. The lazy heap can store O(N + M) records: O((N + M) log(N + M)) time and O(N + M) auxiliary space including adjacency.

**Round 2 / alternative trade-offs:** Explicit same-tier flight cost `w` → add `out → in` costing `w`. Airports restricted to a subset → connect only those cities. One Dijkstra per city repeats work.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — why split, why these sources, and which demo route wins?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. One shared hub permits a zero-cost same-tier shortcut.
2. Physical travel is symmetric, so seeding all Tier 1 cities solves the nearest-target question.
3. Flight to city `4`, then its road to city `3`, costs `20 + 5 = 25`.
</details>
