---
title: "Farthest Zero from Any 1 (Multi-Source Wavefront)"
aliases:
  - "Farthest Zero from Any One"
  - "Find Farthest 0 from All 1s"
  - "As Far from Land as Possible"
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
estimate_basis: "Multi-source BFS grid traversal, tracking final wavefront coordinates, max-min isolation invariant"
status: unassessed
last_reviewed:
next_review:
---

# Farthest Zero from Any 1 — Revision Sheet

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Source implementation](./solution.cpp)

**Revision budget:** 3 min read · 6 min recall (reading included). Timed re-solve: 20 min.

**Problem + Quick pitch:**
Given an $N \times M$ grid of `0`s (water) and `1`s (land), return coordinates $(r, c)$ of a `0` cell whose distance to its closest `1` is maximized (return `{-1, -1}` if missing either).
*Say out loud:* "Distance to a set is distance to the nearest element ($\min$), so we want $\arg\max_0 \min_1 d(0, 1)$. Multi-source BFS from all 1s reveals the most isolated 0 as the last reached cell in $\mathcal{O}(NM)$."

### 1. Concept — what knowledge applies?
- **Multi-Source BFS**: Concentric outward traversal from multiple simultaneous sources in an unweighted grid.
- **Set Distance (Max-Min)**: Distance to set $S$ is $\min_{s \in S} d(u, s)$.

### 2. Framework — how do I recognize it?
- Multiple sources, unit weights $\to$ BFS level order computes shortest paths without Dijkstra.
- Maximize distance to nearest source $\to$ Max-min; expand outward from all 1s concurrently.
- Locate target cell $(r, c)$ $\to$ Track the unvisited 0 reached in the final BFS layer.

### 3. Form — which reusable solution shape?
- **Pattern**: Multi-source BFS wavefront.
- **Key Invariant**: Cells are reached via shortest paths from their nearest `1`. The last cell enqueued has the maximum shortest-distance.
- **Steps**:
  1. Enqueue all `1`s, count `0`s. If `q.empty() || zeroCount == 0`, return `{-1, -1}`.
  2. Process level by level (`sz = q.size()`), checking 4 cardinal neighbors.
  3. For unvisited `0` neighbors: flip to `1`, set `lastZero = {nr, nc}`, and enqueue.
  4. Return `lastZero` and layer depth.

### 4. Tactics — what should I reuse elsewhere?
- **Mark visited on push**: Prevents adjacent cells from re-enqueuing the same neighbor, avoiding an $\mathcal{O}(4^{NM})$ queue explosion.
- **Simultaneous $t=0$ seed**: Enqueues all sources at once ($\mathcal{O}(NM)$ total time vs $\mathcal{O}(K \cdot NM)$).
- **Track latest frontier cell**: Updating `lastZero` on valid pushes guarantees holding the farthest cell when BFS finishes.

### 5. Mistakes & distinctions — what could go wrong?
- **$\max_0 \max_1$ trap** $\to$ pairing 0 with farthest 1 fails; a 0 bordering a 1 has distance 1 despite distant 1s. Always minimize to closest 1 first.
- **Degenerate grid** $\to$ all 0s or all 1s return `{-1, -1}`; guard with `q.empty() || zeroCount == 0`.
- **Late visited marking** $\to$ marking on pop causes duplicate enqueuing; flip `grid[nr][nc] = 1` immediately on push.
- **Layer counter offset** $\to$ starting at 0 causes an off-by-one; initialize `dist = -1` so layer 0 advances to 0.

**Complexity:** $\mathcal{O}(NM)$ time (each cell entered $\le 1$ time; $4NM$ transitions) and $\mathcal{O}(NM)$ auxiliary space (queue holding wavefront perimeter).

**Recall check:**
<details>
<summary>1. Why is this max-min rather than max-max?</summary>
Distance to "any 1" means distance to the closest 1; bordering a 1 means distance 1 regardless of distant 1s.
</details>

<details>
<summary>2. Why does the last pushed cell have maximum distance?</summary>
BFS explores in non-decreasing distance order. The last reached 0 belongs to the deepest layer.
</details>

<details>
<summary>3. Why mark visited on push instead of pop?</summary>
Shared neighbors are enqueued repeatedly if not marked immediately, causing MLE.
</details>
