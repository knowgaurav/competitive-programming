---
title: "Dijkstra shortest paths"
aliases:
  - "Nonnegative weighted shortest paths"
type: pattern
topic: graphs
patterns:
  - dijkstra
tags:
  - dsa/type/pattern
  - dsa/topic/graphs
  - dsa/pattern/dijkstra
note_read_min: 2
estimate_basis: "Recognize nonnegative weights, distance relaxation, and stale priority-queue records"
---

# Dijkstra shortest paths

[Home](../Study_Home.md) · [Graphs](../topics/graphs/README.md)

**Read:** 2 minutes. Use Dijkstra when edge costs are nonnegative and unequal; zero-cost edges are allowed.

Keep tentative distances and a min-priority queue. A current minimum-distance record can be processed safely: another unsettled route cannot become cheaper by adding nonnegative edges. Relax an edge only when it improves the destination distance. A lazy heap retains old records; skip them when their popped distance exceeds the current distance.

Seed several vertices at zero to find distance from the nearest source. To answer distance *to* a target set in a general directed graph, reverse the physical graph first. A symmetric travel network already has equal forward and reverse city distances.

| Problem | Decision to remember |
| --- | --- |
| [Three-Tier Transit](../topics/graphs/three-tier-transit/problem.md) | Compress flight choices, then seed every Tier 1 city. |
| [Flight Details](../topics/graphs/flight-details/problem.md) | Extend shortest paths with additional route statistics. |

Lazy heap cost: O((V + E) log(V + E)) time and O(V + E) auxiliary space including graph storage.
