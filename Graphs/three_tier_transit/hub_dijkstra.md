---
title: "Three-Tier Transit — Split hubs and Dijkstra visual guide"
aliases:
  - "Three-Tier Transit — six auxiliary vertices"
type: approach
topic: graphs
patterns:
  - dijkstra
  - state_reduction
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
  - dsa/pattern/state_reduction
approach: hub_dijkstra
parent_problem: "[[Graphs/three_tier_transit/problem]]"
note_read_min: 4
estimate_basis: "Trace split hubs, competing road/flight routes, and three exact priority-queue snapshots from the saved demo"
---

# Three-Tier Transit — Split hubs and Dijkstra

[Home](../../Study_Home.md) · [Graphs](../../Topics/Graphs.md) · [Problem](./problem.md) · [Dijkstra](../../Patterns/dijkstra.md) · [Hub reduction](../../Patterns/state_reduction.md)

[Source](./solution.cpp): `findMinCostToTier1`.

**Main path:** read/trace in 4 minutes; included in the 6-minute problem review.

## Recognition

- **Concept:** Shared tier hubs represent identical flight choices.
- **Framework:** Uniform all-to-all flights → compress edges; unequal nonnegative costs → Dijkstra.
- **Form:** Split arrival/departure hubs; seed every Tier 1 city.

## Visual trace

### 1. Separate arrival from departure

Think of boarding and landing as different doors; watch the crossed connection.

![Single-hub shortcut versus separate arrival and departure nodes](./assets/hub_dijkstra_split_hubs.svg)

1. One Tier 2 hub invents `2 → T2 → 4` costing zero.
2. With `n = 5`, `t2_out = 9` and `t2_in = 8`; there is no `9 → 8` edge.

A flight must cross to another tier before landing.

### 2. Compare roads and transfers

Follow the demo's concrete routes from city `1`; purple rectangles show auxiliary IDs.

![Road route to city three and flight transfer to city five](./assets/hub_dijkstra_road_and_transfer.svg)

1. `1 → 7 → 8 → 4 → 3` costs `0 + 20 + 0 + 5 = 25`.
2. `4 → 9 → 10 → 5` extends the cost-20 arrival at `4` to `30`.

Arrival hubs can depart again only through an actual city; transfer tiers must contain one.

### 3. Keep improvements; reject old records

Watch `dist[3]` change while old queue entries remain.

![Sorted queue snapshots showing distance improvement and stale-entry rejection](./assets/hub_dijkstra_relax_and_skip.svg)

1. Popping `(20,2)` discovers city `3` through its cost-15 road: `35`.
2. Popping `(20,4)` improves it to `25`; `(35,3)` remains in `pq`.
3. Later, `35 > dist[3]` skips that stale record.

The picture sorts candidates for reading; it does not depict the heap's internal layout.

## Tactics & mistakes

- Bidirectional physical travel → Tier 1 outward distances answer the reverse question.
- No Tier 1 → all city outputs are `-1`; no roads still permits flights.
- Demo comment says city `3` costs `30`; the implementation computes `25`.

**Cost:** O((N + M) log(N + M)) time, O(N + M) auxiliary space, including adjacency and queued improvements.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why two hubs? | One hub creates free same-tier travel. |
| Why no hub-to-hub transfer? | An actual transfer city must exist. |
| Why keep stale entries? | The distance guard rejects them cheaply. |
