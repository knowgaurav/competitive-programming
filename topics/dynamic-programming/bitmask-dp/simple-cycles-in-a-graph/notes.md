---
type: support
title: Simple Cycles in a Graph — Notes
parent_problem: '[[topics/dynamic-programming/bitmask-dp/simple-cycles-in-a-graph/problem]]'
topic: dynamic_programming
---

[Simple Cycles in a Graph](problem.md) · [Study home](../../../../Study_Home.md)

Consider a simple triangle graph with nodes 0, 1, and 2 and edges between every pair:

```
0 — 1
 \  /
  2
```

Without any ordering constraint, you could start from any node and discover the same cycle multiple times. For example, the cycle 0→1→2→0 could be discovered starting from 0, 1, or 2.

**How does the condition `child > startNode` help?**

1. **Fixing a Unique Start:**  
   By fixing `startNode` and only allowing moves to nodes that are greater than `startNode` (except when returning to the start), we ensure that every cycle is only counted once. In our example, if `startNode = 0`, then when exploring from node 0 you only consider neighbors 1 and 2 (both are greater than 0).

2. **Example Walkthrough:**

   - Start at node **0** (`startNode = 0`).
     - From **0**, you can go to **1** and **2** because both satisfy `child > 0`.
   - Suppose you choose to go from **0** to **1**.
     - At **1**, you check its neighbors. Node **0** is the start node, so you don't move there until a cycle is complete (i.e., path length > 2). The only valid move is to node **2** because 2 > 0.
   - Now at **2**, its neighbors include **0** and **1**.
     - **0** is allowed here because it's the `startNode` and it completes the cycle (and the path length is now 3).
     - Node **1** would not be considered because it’s already visited, and even if it weren’t, the ordering constraint is only applied to nodes other than the start.
   - The cycle 0→1→2→0 is now counted.

3. **Prevention of Duplicates:**
   - If you started with `startNode = 1`, the condition `child > startNode` would only allow moves to nodes greater than 1, i.e., only node 2. Thus, you wouldn’t explore a cycle like 1→0→2→1 because 0 is not greater than 1.
   - This ensures that every cycle is anchored at its smallest node, and you don’t count the same cycle from multiple starting points.

In summary, the condition `child > startNode` forces the DFS to only explore cycles in which the starting node is the smallest vertex in the cycle. This ordering effectively prevents multiple counts of the same cycle, as every cycle will be discovered only when started from its smallest node.
