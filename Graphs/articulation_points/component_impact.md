---
title: "Articulation Points — component impact visual walkthrough"
aliases:
  - "Articulation Points — subtree sizes, extras, and product limits"
type: approach
topic: graphs
patterns:
  - articulation_points
  - dfs_tree
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/articulation_points
approach: component_impact
parent_problem: "[[Graphs/articulation_points/problem]]"
note_read_min: 18
estimate_basis: "Trace two-pass subtree accounting, local versus global component counts, overlapping product factors, and disconnected-input coverage"
---

# Articulation Points — count the pieces left behind

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Articulation-point pattern](../../Patterns/articulation_points.md)

**Read and trace:** about 18 minutes. This is the component-impact extension of the same saved algorithm, not an independent cut-vertex solution. Hypothetical interview framing: Uber intersections, Meta communication relays, Google mesh nodes, or Amazon transfer stations.

**Sibling guide:** [Tarjan DFS and low-value intuition](./tarjan_dfs.md), about 20 minutes, O(V + E) time and O(V) auxiliary space excluding adjacency storage. Learn its escape-route test first. This extension adds a subtree pass and a product driver; `extras` remains linear, while the driver's product results are not generally correct and repeated AP entries can add work.

## 1. Count people in the rooms before removing a doorway

Let's start with a tree. Here there are no alternate corridors, so every child branch really is a separate room after its parent disappears.

![DFS subtree sizes on a six-vertex tree, then three disjoint pieces after removing vertex 2](./assets/component_impact_diagram1_subtree_sizes.svg)

For this first picture only, use edges `1—2`, `2—3`, `3—4`, `2—5`, `5—6` in that order. The labels `s=...` mean `subtree[vertex]`, including the vertex itself.

1. Leaves `4` and `6` each contribute one vertex.
2. Vertex `3` collects itself and `4`, so its subtree size is 2. Vertex `5` likewise collects itself and `6`.
3. Vertex `2` collects itself plus both size-2 branches: its size is 5. Vertex `1` collects all six vertices.
4. Remove `2`. The pieces have sizes 1 (`{1}`), 2 (`{3,4}`), and 2 (`{5,6}`). There are three pieces, and their size product is 4.

That is exactly what `subtreefinder` does: it marks a vertex visited, saves its parent, starts `st = 1`, recursively explores each unvisited neighbor, and adds the returning child's size. It does not remove vertices or modify the graph.

The actual driver calls `subtreefinder(1,0)` once, then **resets `vis`** before its second traversal. Without that reset, the Tarjan pass would skip already visited vertices. With fixed adjacency order and the same starting root, both passes choose the same DFS tree in vertex 1's component. Changing the order between passes would invalidate the reused subtree relationships.

## 2. `extras` counts local fragments, not the increase

Now return to the seven-vertex cyclic example from the [Tarjan guide](./tarjan_dfs.md). Its edges, in input order, are `1—2`, `2—3`, `3—4`, `4—2`, `4—5`, `2—6`, `6—7`.

![Deleting vertex 3 leaves one connected piece through edge 4-2, while deleting 2 leaves three pieces](./assets/component_impact_diagram2_local_fragments.svg)

On the left, delete `3`. The remaining edge `4—2` still connects `4` and `5` to the other vertices. All six surviving vertices belong to one connected piece. On the right, delete `2`: the remaining pieces are `{1}`, `{3,4,5}`, and `{6,7}`.

Notice what happened? A DFS subtree is not automatically a separate deletion component. It becomes separate only if its escape route cannot get above the removed vertex.

For a **non-root**, `extras` begins at 1. That one represents the surviving parent-side component. For each actual DFS child `ch`, the source increments it when `low[ch] >= tin[node]`. Children that can bypass the vertex join the parent-side piece.

For a **root**, there is no parent-side piece. The source overwrites `extras[root]` with its number of DFS children. An isolated root therefore gets zero, not one.

| Vertex in the seven-vertex example | Separated child branches | Parent-side piece | `extras` |
| --- | --- | --- | --- |
| 1 (root) | Its sole DFS child 2 | None | 1 |
| 2 | Child 3 and child 6 | `{1}` | 3 |
| 3 | None: child 4 can reach above 3 | All six survivors | 1 |
| 4 | Child 5 | `{1,2,3,6,7}` | 2 |
| 5 | None | All six survivors | 1 |
| 6 | Child 7 | `{1,2,3,4,5}` | 2 |
| 7 | None | All six survivors | 1 |

If the original graph has C connected components, deleting vertex `u` leaves **C − 1 + extras[u]** globally. We replace exactly one original component with its local surviving pieces. The increase is `extras[u] − 1`. That includes an isolated vertex: zero local pieces means the global component count decreases by one.

The code computes `totalCompo`, but it prints `extras` directly. It does not print the global deletion component counts.

## 3. The product needs disjoint pieces

The saved product loop multiplies neighboring subtree sizes. That works on a connected tree because non-parent neighbors are exactly its DFS children and none of them can bypass the deleted vertex. On a graph with cycles, neighbors can describe overlapping sets.

![The source multiplies overlapping subtrees of vertices 3 and 4, producing 12 instead of the correct product 6 after deleting vertex 2](./assets/component_impact_diagram3_product_overlap.svg)

At vertex `2` in the running example:

- `subtree[1] = 7`, `subtree[2] = 6`, so the source starts with the parent-side factor `7 − 6 = 1`.
- Its non-parent adjacency entries are `3`, `4`, and `6`.
- Their stored subtree sizes are 3, 2, and 2. The source therefore computes `1 × 3 × 2 × 2 = 12`.

Look at the nested rectangle in the picture: subtree `3` already contains `{3,4,5}`. Subtree `4` contains `{4,5}`, which is inside the first set. Multiplying both counts an overlapping set as another component. The actual pieces are `{1}`, `{3,4,5}`, `{6,7}`: **1 × 3 × 2 = 6**.

There is a second mismatch at vertex `4`. The source skips parent `3` but includes ancestor neighbor `2`, producing `(7 − 2) × subtree[2] × subtree[5] = 5 × 6 × 1 = 30`. Its true pieces have sizes 5 and 1, so the product is 5.

For correct reasoning within a connected component of size S, collect **only DFS children** satisfying the cut condition. Their subtree sizes are disjoint. For a non-root, the remaining piece has size:

`S − 1 − sum(sizes of the separated child subtrees)`.

That remainder includes ancestors **and any child branches that bypass the removed vertex**. It is not generally `S − subtree[u]`. For a root, every DFS-child subtree is a surviving piece, with no parent-side remainder. Multiply those nonempty piece sizes. This describes the correction conceptually; the preserved source has not been rewritten to implement it.

If the requested product covers the whole disconnected graph, the sizes of the untouched original components are additional factors. Clarify that scope before coding. Also clarify the empty-product convention for deleting the only vertex; the current driver initializes `prod` to `n − 1`, so it prints 0 there rather than the mathematical empty product 1.

## 4. Two passes, two different coverage guarantees

![Only vertices 1 and 2 get subtree sizes in pass one, while the Tarjan forest covers the separate 3-4-5 component as well](./assets/component_impact_diagram4_disconnected_coverage.svg)

Use this separate input for the picture:

```text
5 3
1 2
3 4
3 5
```

The first pass visits only the component containing `1`, so `subtree = [2,1,0,0,0]` for vertex IDs 1 through 5. The second pass loops over every vertex. It starts at `1`, then at `3`, producing two DFS trees and `totalCompo = 2`.

Deleting root `3` leaves two local pieces, `{4}` and `{5}`, so `extras[3] = 2`. The original component `{1,2}` is untouched. The global result therefore has **three** components. This is why the green leaves on the right are shown separately from `{1,2}`.

Detection correctly reports vertex `3`. The product pass cannot use its subtree sizes: they are zero because pass one never visited this component. In fact, the saved loop computes `prod[3] = 0`, although the local product should be 1 and the global product should be 2. It also treats `nn != 1` as “has a parent-side piece,” which is false for other DFS roots such as `3`.

For a future correction, record each vertex's component size and root, visit every component during subtree accounting, and use the actual root condition. For this documentation task, those are limitations to understand, not code edits.

## Why fragment counting works, and what the driver costs

Return to diagram 2. Separated child subtrees are disjoint, and no undirected DFS edge joins two sibling branches. Every nonseparated child subtree has a route into the ancestor side. Grouping all those bypassing branches with the ancestor side gives one remaining piece. This proves the `extras` formula; multiplying **disjoint pieces** would then give the intended product.

`subtreefinder` costs O(V₁ + E₁) for vertex 1's component. The Tarjan forest plus child-accounting loops cost O(V + E). Auxiliary arrays, both recursive passes, AP entries, and live child lists use O(V) space; adjacency storage adds O(V + E). Neither pass copies the entire graph.

The final product loop is different: its work is proportional to the sum of `degree(u)` **over entries of AP**, counting repeats. If `AP` were unique, that sum would be at most 2E. The saved guard can report a high-degree parent multiple times; repeated adjacency scans can make the complete driver superlinear. A center with k length-two arms is reported about k times and scanned at degree k, giving Θ(k²) product work on an O(k)-edge graph. Thus only the traversal and `extras` have an unconditional linear bound here.

All products use signed 64-bit integers because of the file's macro. Products can exceed that range; the source has no overflow or modulus guard. The driver also leaves default `prod[u] = n − 1` for non-AP vertices. That equals the surviving component size for a connected non-cut vertex, but is not a general global product on disconnected input.

## 30-second rapid revision

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Leaves contribute 1; branch sizes return upward | A subtree size includes its root | “I collect sizes on return, after all tree children are complete.” |
| 2 | Deleting 3 leaves one piece; deleting 2 leaves three | Only trapped child branches split | “extras is a local fragment count; globally I use C minus one plus extras.” |
| 3 | `{4,5}` sits inside `{3,4,5}` | Product factors must be disjoint | “I multiply separated DFS-child sizes and the remaining component, not every neighbor's subtree.” |
| 4 | Zero subtree values in a fully visited second component | Pass coverage must match | “Every component needs sizes and a component root before product accounting.” |

**Try from memory:** In the seven-vertex example, list the true pieces after deleting `4`, then explain why the source prints 30. On the disconnected example, explain why `extras[3] = 2` while the global component count is 3.

## Source implementation and reproducible trace

[Read the preserved complete implementation](./solution.cpp). This guide specifically covers `subtreefinder(int node, int par)`, the `extras` block inside `dfs`, and the `for(auto nn : AP)` product loop inside `solve`. It is the source implementation, including the limitations above; there is no second product implementation in this folder.

For the seven-vertex input, the source-level trace is:

| Printed section | Values in the source's order |
| --- | --- |
| APs | `4 2 6 2` |
| subtrees | `7 6 3 2 1 2 1` |
| Extras | `1 3 1 2 1 2 1` |
| Product of components | `6 12 6 30 6 5 6` |

Direct removal and component enumeration give the actual connected-component products `6 6 6 5 6 5 6`. These values demonstrate the mismatch without changing the source. Only visitation and accounting state mutate; the graph remains intact throughout both passes.
