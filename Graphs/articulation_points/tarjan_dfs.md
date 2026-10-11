---
title: "Articulation Points — Tarjan DFS visual walkthrough"
aliases:
  - "Articulation Points — discovery times and low values"
type: approach
topic: graphs
patterns:
  - articulation_points
  - dfs_tree
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/articulation_points
approach: tarjan_dfs
parent_problem: "[[Graphs/articulation_points/problem]]"
note_read_min: 20
estimate_basis: "Trace seven vertices, low-value returns, the root exception, and a source-specific duplicate-report counterexample"
---

# Articulation Points — Tarjan DFS at the whiteboard

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Articulation-point pattern](../../Patterns/articulation_points.md)

**Read and trace:** about 20 minutes. Pattern: undirected DFS and ancestor escape routes. Interview practice: Uber, Meta, Google, Amazon; these are hypothetical network exercises, not claims about their production systems. This is a subtle graph problem: allow time for the root rule and equality case.

**Sibling guide:** [Component impact and subtree accounting](./component_impact.md), about 18 minutes, explains the extension in the same implementation. Detection and `extras` take O(V + E) time and O(V) auxiliary space, excluding the graph. The product driver has additional correctness and repeated-work limitations described there. Brute-force deletion is a useful unimplemented baseline, not another saved solution.

## 1. The mental leap: can the child get around its parent?

Let's break this down together. Picture an intersection that connects three neighborhoods. Removing it destroys every road touching it. The question is whether the remaining roads still connect the neighborhoods.

![Removing vertex 2 creates the separate groups 1, 3-4-5, and 6-7](./assets/tarjan_dfs_diagram1_vertex_removal.svg)

Our running example has seven vertices. Insert these undirected edges **in this order** so the adjacency lists match the trace:

```text
7 7
1 2
2 3
3 4
4 2
4 5
2 6
6 7
```

Read the picture from left to right:

1. The red cross removes vertex `2` and all three incident edges. Purple marks the extra edge `4—2`; it also disappears.
2. The remaining pieces are `{1}`, `{3,4,5}`, and `{6,7}`. Each green group is internally connected, but there is no edge between groups.
3. The original graph had one component. The remaining graph has three. Vertex `2` is therefore an articulation point.

A deletion-and-search baseline repeats almost the same exploration V times. DFS instead asks each child branch a reusable question: **can anything below you reach an ancestor above me?** The standard non-root test is `low[child] >= tin[node]`; the DFS root needs a separate child-count test. [CP-Algorithms' cut-vertex derivation](https://cp-algorithms.com/graph/cutpoints.html) gives these conditions and the O(V + E) traversal bound.

## 2. Follow the timestamps home

`tin[node]` is the ticket issued when we first enter a vertex. `low[node]` is the earliest ticket reachable by going down tree edges and then taking at most one non-parent back edge. Start with `low[node] = tin[node]`; finding an escape route can only lower it.

![DFS tree and indexed tin and low arrays with three return updates](./assets/tarjan_dfs_diagram2_low_return_trace.svg)

The black edges form the DFS tree; the purple edge goes from `4` back to `2`. Starting at `1`, the entry order is `1,2,3,4,5,6,7`. The array indices in the picture are **vertex IDs**, not timestamps.

| Vertex | Parent | `tin` | Final `low` | What sets the final value |
| --- | --- | --- | --- | --- |
| 1 | 0 | 0 | 0 | Its own entry time |
| 2 | 1 | 1 | 1 | Returning children cannot reach vertex 1 |
| 3 | 2 | 2 | 1 | Child 4 carries the escape to vertex 2 |
| 4 | 3 | 3 | 1 | The direct extra edge to vertex 2 |
| 5 | 4 | 4 | 4 | No escape edge |
| 6 | 2 | 5 | 5 | Child 7 has no escape |
| 7 | 6 | 6 | 6 | No escape edge |

Follow the three numbered changes on the right. Each two-cell strip shows a register's **old → new value**, not two vertices:

1. At `4`, the visited neighbor `2` is not the parent. `tin[2] = 1`, so `low[4]` falls from `3` to `1`.
2. Child `5` returns without lowering `low[4]`. When `4` returns to `3`, its value lowers `low[3]` from `2` to `1`.
3. When `3` returns to `2`, the carried value is already `1`, so `low[2]` stays `1`.

Now compare the **child's** `low` with the **parent's** `tin`:

- For `3 → 4`, `1 < 2`. Vertex `4` can bypass `3` through `4—2`; deleting `3` does not isolate that branch.
- For `2 → 3`, `1 >= 1`. That escape only reaches `2` itself. Deleting `2` destroys it, so `{3,4,5}` splits off. **Equality matters.** Edge `2—3` is not a bridge because the cycle survives its deletion, but vertex `2` is a cut vertex.
- For `4 → 5`, `4 >= 3`. Vertex `4` is a cut vertex because `5` has nowhere else to go.
- For `6 → 7`, `6 >= 5`. Vertex `6` is a cut vertex too.

The exact source distinguishes two updates: a visited non-parent neighbor contributes `tin[v]`; an unvisited neighbor becomes a DFS child and later contributes `low[v]`. A visited descendant may be encountered when the traversal unwinds; its later `tin` cannot improve the current value. `if (v == par) continue;` skips the reverse of the tree edge. IDs start at 1, so parent `0` is a safe root sentinel.

## 3. The root has no upstairs escape

Think of the root as the entrance to the building. There is no floor above it, so asking whether a child can reach above it tells us nothing.

![A triangle root has one DFS child and survives removal, while a two-leaf root has two DFS children and splits](./assets/tarjan_dfs_diagram3_root_exception.svg)

On the left, vertex `1` has two graph neighbors, but DFS follows `1 → 2 → 3`. Neighbor `3` is already visited when root `1` resumes its loop. **Only `2` counts as a DFS child.** Removing `1` leaves edge `2—3`, so one piece remains.

On the right, there is no `2—3` edge. DFS explores `2`, returns to `1`, and then separately explores `3`. The root has two DFS children; removing it leaves two pieces. Root degree and root DFS-child count are different quantities.

An isolated root has zero children. Deleting it removes a whole component; it does not increase the total. A root with one child also is not an articulation point.

## 4. A source-specific trap: the AP vector can repeat vertices

The cut conditions in this implementation identify the right **set** of vertices for the usual undirected input. Its vector-reporting guard does not guarantee unique output.

![AP vector grows through 4, then 2, then 6, then a repeated 2](./assets/tarjan_dfs_diagram4_duplicate_reports.svg)

Walk down the four vector states:

1. Returning `5 → 4` reports `4`: `AP = [4]`.
2. Returning `3 → 2` reports `2`: `AP = [4,2]`.
3. Returning `7 → 6` reports `6`: `AP = [4,2,6]`.
4. Returning `6 → 2` wants to report `2` again. The last entry is now `6`, so `AP.back() != 2` is true. The result is `[4,2,6,2]`.

The distinct cut vertices are `{2,4,6}`. Checking only the vector's last element catches adjacent duplicates; a descendant can insert another vertex between reports of the same parent. In a fresh interview implementation, a per-vertex boolean marker or a deduplicated final collection addresses this. The saved code is preserved, and the diagram deliberately shows its actual output.

## 5. Why the test works, and what the traversal costs

Look back at the separate green pieces in diagram 1. A DFS child subtree with no route to a proper ancestor can only leave through its parent. Removing that parent therefore isolates it. Conversely, a child with a route above the parent reconnects through the ancestor side. Undirected DFS has no edge between separate sibling subtrees: the first explored side would have discovered the other endpoint through that edge. Those are the two directions of the argument.

For the root, all surviving vertices lie in its DFS-child subtrees. One child leaves one connected piece; multiple children leave multiple pieces. This is why the separate rule is necessary.

Each vertex is entered once. Each undirected edge occupies two adjacency entries, and `dfs` examines each entry once. The final `childnodes` loop visits tree children once more: there are V − C of those across a forest with C components. Detection and `extras` therefore take **O(V + E)** time.

The arrays, AP vector, recursion stack, and all simultaneously live `childnodes` vectors take **O(V)** auxiliary space. Each tree child enters exactly one such vector. The adjacency list adds O(V + E) storage. A chain can produce V recursive frames and exhaust a platform's stack; the source is recursive, not an iterative variant.

Parallel parent edges are all skipped by vertex ID. This does not change which vertices disconnect a graph when removed, but it makes the reported `low` values unsuitable for a bridge extension without edge identities. AP output can still repeat. The outer `solve` loop visits every unvisited vertex, so the detection pass covers disconnected graphs; the earlier subtree pass does not, as the sibling guide explains.

## 30-second rapid revision

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Three green groups after crossing out 2 | Removal destroys every incident edge | “I find vertices whose deletion increases the component count.” |
| 2 | Purple edge 4 → 2; low changes 3 → 1 | A branch carries its earliest escape home | “A visited neighbor contributes its entry time; a returning child contributes its low value.” |
| 3 | Triangle versus two leaves | Root children are traversal branches | “Non-root: some child has low at least my entry time. Root: at least two DFS children.” |
| 4 | Vector ending 4,2,6,2 | Reporting and detection are different | “I mark each cut vertex once; comparing only the previous report is insufficient.” |

**Try from memory:** Why is vertex `3` safe? Why is equality enough to cut vertex `2` but insufficient to cut edge `2—3`? Explain those two facts before reciting a formula.

## Source implementation

[Read the preserved complete implementation](./solution.cpp). This guide covers `dfs(int node, int par)` and the `solve()` loop that resets `vis` and starts a DFS from every unvisited vertex. `dfs` also computes `extras`; its product follow-up belongs to the sibling guide. No alternate implementation has been added.

The following is the exact reporting fragment, included so the duplicate trace can be checked against the source:

```cpp
using namespace std;

if(low[v] >= tin[node] && par != 0){
    if(AP.empty() || AP.back() != node)
        AP.push_back(node);
}
```

Only visitation, timestamps, result containers, and accounting arrays mutate. The adjacency lists keep their input order. The current driver calls `solve()` once; turning on repeated test cases would also require resetting `AP` and clearing the adjacency lists between cases.
