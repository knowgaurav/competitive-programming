---
title: "Group hub graph reduction"
aliases:
  - "Auxiliary hub nodes"
  - "Group transition compression"
type: pattern
topic: graphs
patterns:
  - state_reduction
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/state_reduction
note_read_min: 2
estimate_basis: "Recognize identical group transitions and preserve path costs through directional auxiliary hubs"
---

# Group hub graph reduction

[Home](../Study_Home.md) · [Graphs](../topics/graphs/README.md)

**Read:** 2 minutes. When every member of one group has the same-cost connection to every member of another, share those edges through auxiliary vertices.

For departure group A and arrival group B, replace each city-pair edge with `city_A → A_out → B_in → city_B`. The first and last edges cost zero; the middle edge carries the original pair cost.

Keep arrival and departure hubs separate when using one hub would invent free movement within a group. Connect an arrival hub to its actual members, which can then enter their departure hub. An empty group cannot support a transfer.

Check both directions of correctness: each original edge has an equal-cost compressed path, and each compressed path expands into legal original moves.

| Problem | Decision to remember |
| --- | --- |
| [Three-Tier Transit](../topics/graphs/three-tier-transit/problem.md) | Six hubs replace quadratic flight edges without adding free same-tier flights. |
