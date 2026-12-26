---
title: Farthest Zero from Any 1 (Multi-Source Wavefront)
aliases:
- Farthest Zero from Any One
- Find Farthest 0 from All 1s
- As Far from Land as Possible
type: problem
topic: graphs
patterns:
- multi_source_bfs
tags:
- dsa/type/problem
- dsa/topic/graphs
- dsa/pattern/multi_source_bfs
note_read_min: 3
first_learn_min: 35
recall_min: 6
solve_min: 20
estimate_basis: Multi-source BFS grid traversal, tracking final wavefront coordinates, max-min isolation invariant
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: a015afb9-0a49-580b-bceb-241a4564f213
---

# Farthest Zero from Any 1 — Revision Sheet

[Study home](../../../Study_Home.md) · [Graphs roadmap](../README.md) · [Multi-source BFS](../../../patterns/multi-source-bfs.md) · [Source implementation](solution.cpp)

**Revision budget:** 3 min read · 6 min recall (reading included). Timed re-solve: 20 min.

| Main approach | Time / auxiliary space | Read and trace |
| --- | --- | --- |
| [Multi-source BFS](multi-source-bfs.md) — both saved functions | O(NM) / O(NM) | 3 min |

**Core review:** problem/pitch, Concept and Mistakes (1 min), main guide (3 min), recall (2 min). Reading and tracing are included in these 6 minutes. First learning: 35 min.

**Problem + Quick pitch:**
Given a rectangular $N \times M$ binary grid, return a zero's coordinates maximizing its Manhattan distance to the closest `1`; missing either value returns `{-1, -1}`. `findFarthestZeroWithDetails` also returns distance, or `-1`.
*Quick pitch:* "Seed all ones together; BFS discovers zeros by nearest-source distance. The last discovery maximizes that distance in O(NM)."

### 1. Concept — what knowledge applies?
- **Multi-source BFS**: Expand together from all sources in an unweighted grid.
- **Set Distance (Max-Min)**: Distance to set $S$ is $\min_{s \in S} d(u, s)$.

### 2. Framework — how do I recognize it?
- Multiple sources, unit weights $\to$ BFS level order computes shortest paths without Dijkstra.
- Maximize distance to nearest source $\to$ Max-min; expand outward from all 1s concurrently.
- Need coordinates $\to$ track the final discovered zero.

**Hypothetical company stories:** Uber pickups, Meta caches, Google services, Amazon depots: find the location farthest from its nearest facility.

### 3. Form — which reusable solution shape?
- **Pattern**: Multi-source BFS wavefront.
- **Invariant**: First arrival gives nearest-`1` distance; the final zero discovery maximizes it.
- **Steps**:
  1. Enqueue all `1`s, count `0`s. If `q.empty() || zeroCount == 0`, return `{-1, -1}`.
  2. Process level by level (`sz = q.size()`), checking 4 cardinal neighbors.
  3. For unvisited `0` neighbors: flip to `1`, set `farthestZero = {nr, nc}`, and enqueue.
  4. Return `farthestZero`; the details version also returns `currentDist` after processing the final layer.

### 4. Tactics — what should I reuse elsewhere?
- **Mark visited on push**: Prevents duplicate queue entries and guarantees one discovery per cell.
- **Simultaneous $t=0$ seed**: Enqueues all sources at once ($\mathcal{O}(NM)$ total time vs $\mathcal{O}(K \cdot NM)$).
- **Track latest frontier cell**: Updating `farthestZero` on valid pushes retains a farthest cell when BFS finishes.

### 5. Mistakes & distinctions — what could go wrong?
- **$\max_0 \max_1$ trap** $\to$ pairing 0 with farthest 1 fails; a 0 bordering a 1 has distance 1 despite distant 1s. Always minimize to closest 1 first.
- **Edge cases to say aloud:** empty grid/first row, all zeros, or all ones return sentinel values; tied answers follow discovery order.
- **Late marking / input reuse** $\to$ duplicates or lost original zeros; flip on push and copy the grid when needed.
- **Layer counter offset** $\to$ initialize `currentDist = -1`, increment before each layer, and process the final queued cells.

**Complexity:** O(NM) time and auxiliary space: one enqueue per cell, four neighbor checks, and a queue that can initially hold nearly every cell.

**Round 2 / alternative trade-offs:** weights require shortest-path relaxation; obstacles require reachable path distance. Separate searches repeat work that multi-source BFS shares.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — max-min, final cell, and early marking: why?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. Nearest-source distance measures isolation; bordering a `1` means distance one despite distant sources.
2. BFS discoveries have non-decreasing nearest-source distances; the final discovered zero is farthest.
3. Flipping before enqueue prevents repeated discovery through another parent.
</details>
