---
title: "Farthest Zero from Any 1 — Multi-source BFS visual guide"
aliases:
  - "Farthest Zero — source seeding and final BFS layer"
type: approach
topic: graphs
patterns:
  - multi_source_bfs
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/multi_source_bfs
approach: multi_source_bfs
parent_problem: "[[Graphs/farthest_zero_from_any_one/problem]]"
note_read_min: 3
estimate_basis: "Trace three scenes of the four-corner grid, exact queue order, mutation, and final distance increment"
---

# Farthest Zero — Multi-source BFS

[Home](../../Study_Home.md) · [Graphs](../../Topics/Graphs.md) · [Problem](./problem.md) · [Pattern](../../Patterns/multi_source_bfs.md)

[Source](./solution.cpp): `findFarthestZeroWithDetails`; `findFarthestZero` uses the same traversal without `currentDist`.

**Main path:** 3 minutes reading/tracing; included in the 6-minute problem review.

## Recognition

- **Concept:** BFS measures shortest distance from several sources together.
- **Framework:** Four directions, each costing one step → equal-cost paths → BFS.
- **Form:** Seed every original `1`; keep the latest discovered zero.

## Visual trace

### 1. Seed all sources

Watch the four blue corners enter `q` before expansion.

![Four corner ones seed the queue](./assets/multi_source_bfs_sources.svg)

1. The row-major scan queues `(0,0), (0,2), (2,0), (2,2)`.
2. `zeroCount = 5`; `currentDist = -1` becomes `0` when source processing starts.

All sources start at distance zero; first arrival gives nearest-source distance.

### 2. Claim each zero immediately

Watch the orange edge cells change from `0` to `1`.

![Four discoveries and a crossed repeat visit](./assets/multi_source_bfs_mark_on_push.svg)

1. The code checks **up, down, left, right**: `(0,0)` discovers `(1,0)`, then `(0,1)`.
2. `(0,2)` cannot queue `(0,1)` again: its value is already `1`.
3. After all four sources, `q` holds the pictured distance-one cells; `farthestZero = (2,1)`.

The flipped bit means “already discovered,” including cells still waiting in `q`.

### 3. Discover, then process

Watch the centre enter, then leave, `q`.

![Centre discovery and final distance increment](./assets/multi_source_bfs_final_layer.svg)

1. At `currentDist = 1`, `(1,0)` discovers `(1,1)` at distance two.
2. The final outer iteration increments `currentDist` to `2`, pops the centre, and discovers nothing.

The counter measures the layer being processed; completing the queue returns `{1,1,2}`.

## Tactics & mistakes

- Need original input later → copy it before calling; this traversal mutates zeros.
- Tied farthest cells → scan and neighbor order select the last discovery.
- Empty grid, empty first row, all zeros, or all ones → sentinel coordinates; details also return distance `-1`.

**Cost:** O(NM) time and auxiliary space; each cell is queued once, with four neighbor checks.

## 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why all sources together? | First arrival gives nearest-source distance. |
| Why flip before pushing? | Another parent cannot queue the same zero. |
| Why process the last layer? | `currentDist` reaches the returned distance then. |
