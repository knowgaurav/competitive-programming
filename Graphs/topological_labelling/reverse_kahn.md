---
title: "Topological Labelling — Reverse Kahn with a Max-Heap"
aliases:
  - "Topological Labelling — sink removal and backward labels"
  - "Minimal Labels — reverse Kahn visual walkthrough"
type: approach
topic: graphs
patterns:
  - topological_sort
  - graph_transposition
tags:
  - dsa/type/approach
  - dsa/topic/graphs
  - dsa/pattern/topological_sort
  - dsa/pattern/graph_transposition
parent_problem: "[[Graphs/topological_labelling/problem]]"
approach: reverse_kahn
note_read_min: 18
focus_recall_min: 5
estimate_basis: "Five concrete diagrams, a full heap/degree trace, inverse-permutation trap, and the sink exchange proof"
---

# Topological Labelling — Reverse Kahn with a Max-Heap

[Study home](../../Study_Home.md) · [Graphs roadmap](../../Topics/Graphs.md) · [Problem and interview Q&A](./problem.md) · [Topological sort](../../Patterns/topological_sort.md) · [Graph transposition](../../Patterns/graph_transposition.md)

**Read and trace:** about 18 minutes, included in the problem's 55-minute learning budget. **Optional focused recall:** 5 minutes to explain the greedy choice and reproduce the trace.

**Pattern:** remove sinks, choose the largest vertex ID, assign labels backwards. **Source:** `solve()` in [solution.cpp](./solution.cpp). **Cost:** O(M + N log N) time and O(N + M) auxiliary space, including the reversed graph. **Learning difficulty:** advanced greedy reasoning built on familiar Kahn processing. **Interview practice:** Uber, Meta, Google, Amazon; these are practice contexts, not claims about their interview questions or production systems.

This folder implements one approach. Forward min-heap Kahn appears below as a comparison to understand the objective; it has the same time and space bounds but optimizes the sequence of vertices rather than the label array.

The [original Minimal Labels statement](https://codeforces.com/problemset/problem/825/E) requires a permutation of labels respecting every directed edge; disconnected DAGs are allowed. Our diagrams use its five-vertex example. The implementation trusts the DAG promise and has no cycle-rejection branch.

## 1. The mental leap: reserve the expensive labels first

![Original graph, reversed graph, degree array, and the first max-heap selection](./assets/reverse_kahn_diagram1_edge_reversal.svg)

Let's break this down together. Think of a label as a position in a schedule. If `2 → 3`, vertex `2` must receive an earlier position than vertex `3`. But the answer is read by **vertex ID**: first the position assigned to vertex `1`, then vertex `2`, and so on.

That changes what a good choice looks like. We care most about keeping `labels[1]` small. A very large label is expensive for a small-ID vertex, so try allocating the large labels first to larger IDs whenever the dependency rules permit it.

**Who can safely receive the last available label?** A sink in the remaining original graph. It has no remaining outgoing edge, so no unlabelled successor still needs a larger number. An original source does not give us that guarantee.

Walk through the first picture:

1. On the left, the original edges are `2 → 3`, `3 → 1`, `2 → 1`, and `4 → 5`. Vertices `1` and `5` are sinks.
2. On the right, every arrow turns around. The code's `swap(u, v)` stores `1 → 3`, `3 → 2`, `1 → 2`, and `5 → 4` in `adjL`.
3. The array `[0, 2, 1, 1, 0]` is the reversed graph's in-degree array. Equivalently, it counts each vertex's **remaining outgoing edges in the original graph**.
4. The two zero entries belong to vertices `1` and `5`. Both go into `pq`; the actual max-heap has `5` at the root and `1` below it.
5. We pop vertex `5` and write `labels[5] = 5`. The lower array shows that write; the upper degree array is the initial state before relaxing `5 → 4` in the reversed graph.

**Keep three numbers separate:** vertex ID, degree count, and assigned label. The heap contains IDs. `curr_label` contains the next label to assign. The arrays are indexed by ID. The two `5`s in the first assignment happen to match; later vertex `1` receives label `3`.

The sentence “save small labels for small IDs” is useful intuition. The exchange argument in section 4 is what makes it a proof.

## 2. Watch every write and every unlock

![Five max-heap pops with post-update degree and label arrays](./assets/reverse_kahn_diagram2_heap_degree_trace.svg)

Each row shows the **heap before the pop** and the two arrays **after the label write and all degree updates**. Orange marks the selected heap root and changed array entries. Blue label cells still contain `-1`; green cells were committed earlier. Heap connections are parent/child links, not graph edges.

The arrow beside each heap means **vertex ID → assigned label**. The short arrow expressions below the degree array refer to reversed graph edges and their degree changes.

| Step | Heap IDs before pop | Assignment | Degree changes | Heap IDs afterwards |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `{1, 5}`, root `5` | `labels[5] = 5` | Reversed edge `5 → 4`: degree of `4`, `1 → 0` | `{1, 4}`, root `4` |
| 2 | `{1, 4}`, root `4` | `labels[4] = 4` | `adjL[4]` is empty | `{1}` |
| 3 | `{1}` | `labels[1] = 3` | Degree of `2`, `2 → 1`; degree of `3`, `1 → 0` | `{3}` |
| 4 | `{3}` | `labels[3] = 2` | Reversed edge `3 → 2`: degree of `2`, `1 → 0` | `{2}` |
| 5 | `{2}` | `labels[2] = 1` | `adjL[2]` is empty | `{}` |

The braces in the table denote a set of heap contents; they do not assert an internal heap-array order. The picture shows the actual heap shape needed here: at most a root and one child.

Notice the revealing moment in **step 3**. Removing vertex `1` consumes two reversed edges. Vertex `3` becomes ready, but vertex `2` still has degree `1` because its original edge to `3` remains unresolved. If we pushed vertex `2` after the first decrement, we could give it a label larger than vertex `3`, violating `2 → 3`.

The exact guard is `in_degree[neighbour] == 0`. It means **all remaining successors have been labelled**, not merely that one successor has finished.

Also notice step 2. Vertex `4` has no reversed neighbors because it had no original predecessors. A popped vertex may unlock nothing. That is normal.

The final array is `[3, 1, 2, 4, 5]`. Check every original edge with these labels:

| Original edge | Label comparison |
| :--- | :--- |
| `2 → 3` | `1 < 2` |
| `3 → 1` | `2 < 3` |
| `2 → 1` | `1 < 3` |
| `4 → 5` | `4 < 5` |

The arrays use indices `1..N`; index `0` exists in the code's `N+1` storage but is unused and omitted from the diagrams. `-1` is an unassigned marker, not a candidate label or an impossible-state score. It is overwritten for every vertex under the DAG guarantee.

## 3. The trap: an order and its label array are different objects

![Forward and reverse greedy on the same three-vertex input, with the first differing label highlighted](./assets/reverse_kahn_diagram3_forward_greedy_trap.svg)

Think of two ways to read the same schedule:

- **Topological order:** “Which vertex comes first, second, third?”
- **Label array:** “At what position does vertex `1` appear? What about vertex `2`?”

They are inverse permutations. If vertex `v` occupies position `k` in the order, then `labels[v] = k`. Minimizing one permutation lexicographically does not generally minimize its inverse.

Use just one edge, `3 → 1`, with vertex `2` isolated. Both columns in the diagram respect this edge.

**Forward min-heap column:** sources are `2` and `3`. We pop `2` first, then `3`, then the newly unlocked `1`, assigning labels `1, 2, 3`. The resulting order is `[2, 3, 1]`, and the label array is `[3, 1, 2]`.

**Reverse max-heap column:** original sinks are `1` and `2`. We pop `2` first and assign label `3`; then pop `1` for label `2`, unlocking `3` for label `1`. Reading those labels by vertex ID gives `[2, 3, 1]`. Its corresponding forward order is `[3, 1, 2]`.

Compare the highlighted first cells: `2 < 3`. The second array wins immediately, even though its label at vertex `2` is larger. Lexicographic comparison never reaches that second cell.

**The lesson:** forward min-heap Kahn is correct for the smallest topological order. It is unsuitable for this label-array objective. Ordinary FIFO Kahn and arbitrary DFS tie choices likewise produce valid orders without guaranteeing the requested label optimum.

As a practice analogy, imagine build targets whose numeric IDs specify a strict priority of attention. Dependencies determine which schedules are legal; comparing each target's assigned slot by ID determines which legal schedule we prefer. The analogy explains the objective without assuming any particular company's scheduler works this way.

## 4. Why the largest sink is the right choice

![A valid schedule moves sink 5 to the end, shifting vertices 3 and 1 earlier and improving the first label](./assets/reverse_kahn_diagram4_sink_exchange.svg)

Let's make the greedy reasoning precise. The picture reuses the five-vertex input. The numbers above **Order A** are schedule positions; the numbers above **labels A** are vertex IDs.

Start with the valid order `[2, 4, 5, 3, 1]`. The last vertex is sink `1`, even though sink `5` was available. Its label array is `[5, 1, 4, 2, 3]`.

Slide sink `5` from position `3` to the end. Vertices `3` and `1` each move one position earlier. We obtain the valid order `[2, 4, 3, 1, 5]`, whose label array is `[4, 1, 3, 2, 5]`.

Why does the move remain legal? Vertex `5` has no outgoing edge in this remaining graph. Moving it later cannot place it after a successor. Its predecessor `4` still comes before it. All other vertices retain their relative order.

Now look at the lower arrays. Vertex `5` gets a worse label, but vertices `1` and `3` get better labels. The **first changed vertex ID is `1`**, so the new array is smaller: `4 < 5` at that ID.

### The exchange argument you can say at the whiteboard

Consider any remaining DAG with `k` unlabelled vertices; the larger labels have already been fixed. Let `s` be its largest-ID sink. Every valid completion's final vertex `t` is also a sink, so `t ≤ s`.

If an allegedly optimal completion ends in `t ≠ s`, then `t < s`. Move `s` to the end of that completion. This is legal because `s` is a sink. Every vertex formerly after `s` moves one position earlier; only `s` moves later. That shifted group includes `t`, whose ID is smaller than `s`.

Therefore the smallest-ID vertex whose label changes belongs to the shifted group and gets a smaller label. The new completion is lexicographically better, contradicting optimality.

So an optimal completion must assign label `k` to `s`. Remove `s` and repeat the argument on the smaller remaining graph. This proves the full algorithm, including the heap tie-break.

**Five-second recall:** “If the largest sink is not last, slide it there. The old final sink has a smaller ID and moves earlier, so the first changed label improves.”

### Feasibility invariant and the real cost

Before each pop, `pq` contains exactly the unlabelled vertices with zero remaining original out-degree. Already removed vertices have the largest labels; the unlabelled vertices will get the smaller ones.

When a sink `v` is assigned, each original predecessor `u` is still unlabelled. Removing reversed edge `v → u` decreases `u`'s outstanding-successor count. Once `u` is eventually assigned, it receives a smaller label than `v`. That is how every original edge stays valid.

The worked trace exposes the total work:

- The reversed adjacency lists contain four entries here: `adjL[1] = [3, 2]`, `adjL[3] = [2]`, `adjL[5] = [4]`. Those four entries cause exactly four decrements over the entire execution. In general there are `M` such visits.
- There are five label writes, five pushes, and five pops here. Each vertex enters the heap once: either at initialization, or when its degree first becomes zero. Heap operations cost O(log N) each in the worst case.
- The initial vertex scan and the final output scan each touch `N` vertices. Thus total time is **O(M + N log N)**.
- Storage includes `N+1` adjacency-list headers and `M` edge entries, two arrays of `N+1` integers, and a heap of at most `N` IDs: **O(N + M)** auxiliary space. The heap peaks at two IDs in this example, but an edgeless DAG can put all `N` IDs in it at once.

No recursive call stack is used. The input edges are read and immediately reversed into `adjL`; the program does not keep a separate original graph.

## 5. A 30-second rapid revision flashcard

![Backward assignments, labelled original graph, and the output array read in vertex order](./assets/reverse_kahn_diagram5_interview_flashcard.svg)

Read the top two rows vertically: `curr_node` identifies the vertex, and `curr_label` is the value written into its array cell. Read each graph node as **vertex | label**. Its arrows are the **original** dependencies, so the right-hand label field must increase along each arrow. Finally, read the bottom array from vertex `1` through vertex `5`.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| :--- | :--- | :--- | :--- |
| 1 | Two orange sinks in diagram 1 | Safe recipients of late positions | “A sink can take the largest remaining label.” |
| 2 | Heap root above its child | Tie-break on vertex ID | “Among available sinks, take the largest ID.” |
| 3 | Vertex `2` waits through step 3 | Every successor must finish | “Push a predecessor only when its remaining out-degree reaches zero.” |
| 4 | Red `3` versus orange `2` at index 1 | Order differs from inverse order | “We minimize labels by vertex ID, so a forward min-heap targets a different objective.” |
| 5 | Sink `5` slides past `3` and `1` | The greedy exchange | “Sliding the largest sink to the end improves a smaller-ID vertex first.” |
| 6 | The final green array | Output uses vertex order | “Return `labels[1..N]`, not the heap pop sequence.” |

**Say it in one breath:** “I reverse the edges and count reversed in-degrees, which are original remaining out-degrees. I max-heap the zero-degree vertices, assign labels from N down to 1, and unlock predecessors when their counts hit zero. The largest-sink exchange proves lexicographic optimality. Each edge is visited once and each vertex is pushed and popped once, giving O(M + N log N) time and O(N + M) space.”

## 6. Implementation map and boundary checks

The complete runnable implementation is [solution.cpp](./solution.cpp), with `solve()` as its algorithm entry point and `main()` calling it once. It uses `using namespace std;`, `vi` for a vector of integers, `vvi` for nested vectors, and the existing integer macro for 64-bit storage. The diagrams follow this exact implementation.

| Source operation | What to picture |
| :--- | :--- |
| `swap(u, v)` followed by adjacency insertion | The same edge pointing backwards |
| `in_degree[v] += 1` after the swap | One more unresolved original successor of the original `u` |
| Initial scan for degree zero | All original sinks, across every connected component |
| `priority_queue<int> pq` | Largest vertex ID at the root |
| `labels[curr_node] = curr_label--` | One array write, then decrement the next available label |
| Neighbor decrement and equality-to-zero check | Remove one reversed edge; unlock only at zero |
| Final loop from `1` through `N` | Read assignments by ID |

**Disconnected components and isolated vertices:** all zero-degree vertices enter the same heap. The trace's `4 → 5` component competes with the `2 → 3 → 1` component. There is no separate label budget per component.

**A chain:** there is only one available sink at each step. Dependencies force the whole assignment; the heap tie-break does no extra work conceptually.

**No edges:** as an extension beyond the original statement's positive edge-count bound, the code accepts an edgeless DAG. It pops `N, N−1, …, 1`, assigns those same labels, and returns `[1, 2, …, N]`. This is also the heap's worst occupancy case.

**Cycles:** the source relies on acyclicity. Outside that contract, heap exhaustion can leave `-1` entries. A production adaptation accepting arbitrary directed graphs would count processed vertices and reject when fewer than `N` were processed; that adaptation is not present in this file.

**Duplicate edges and self-loops:** the original statement excludes them. Consistently counting and decrementing duplicate entries would still preserve the readiness count, but a self-loop violates the DAG promise.

**Common mistakes to catch aloud:** count original out-degree rather than original in-degree; retain the max-heap; start labels at `N`; wait for degree zero; and print the label array rather than pop order. Avoid trying to replace the degree check with a generic visited flag: it cannot tell you whether all successors have finished.

For a related use of edge reversal, revisit [SCC source counting](../no_of_sccs_with_indegree_zero_in_condensed_graph/problem.md). That problem counts sources in a condensed graph; here we remove original sinks and use a priority choice to optimize labels. The shared graph vocabulary helps, while the objectives differ.

## 7. Close the guide and try this

Trace the five-vertex example on paper with three separate areas: heap, degree array, and label array. Before every pop, predict the next root and the predecessor that will become ready. Then explain why `2` remains blocked after vertex `1` is removed.

Finally, reproduce the three-vertex counterexample and the sink exchange without looking. If you can explain the first changed label in both pictures, you have the key reasoning needed for this implementation. Record an actual review only after doing the practice; generating this guide does not mark the problem as learned.
