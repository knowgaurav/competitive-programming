---
type: support
title: Reorder List 2 — Iterative Reversal
parent_problem: '[[topics/linked-lists/reorder-list-2/problem]]'
topic: linked_list
---

# Reorder List II — extract, reverse, append

**Pattern:** linked-list pointer rewiring · **Practice level:** Medium · **Interview practice:** Uber, Meta, Google, Amazon

**Implemented path:** [`reorderList` + `reverseListIterative`](solution.cpp). **Time:** O(N). **Auxiliary space:** O(1). Nodes are reused and their values stay unchanged.

Also see the [recursive helper walkthrough](recursive-reversal.md): its reversal takes O(m) time and O(m) stack space for m nodes. That helper is implemented, but `reorderList` does **not** call it. The iterative path avoids recursion depth and keeps a fixed number of pointers. [Interview Q&A](problem.md) covers follow-ups; this guide follows the saved implementation.

## 1. The mental leap: two journeys, one list

![Extract odd positions, reverse even positions, then append](assets/iterative_reversal_diagram1_split_reverse_append.svg)

Let's break this down together. Imagine six stops recorded in alternating outbound and return order. Visit the outbound stops first, then work backward through the return stops. This is a teaching analogy for a dispatch interview, not a claim about Uber's routing system.

The recipe is small: **keep odd positions in order, reverse even positions, join the two groups**. Position means where a node appeared in the original list, starting at 1. It does not mean whether `val` is odd or even. For values `[10, 20, 30, 40, 50, 60]`, the first group contains 10, 30, 50.

Read the drawing top to bottom:

1. The original node identities are 1, 2, 3, 4, 5, 6. Here values happen to match positions.
2. The logical odd group contains 1, 3, 5; the logical even group contains 2, 4, 6.
3. Reversing the even group puts 6 at its head and 2 at its tail.
4. The final order is `[1, 3, 5, 6, 4, 2]`.

**The middle row shows logical groups, not every live pointer after extraction.** For even N, the odd tail still points to the final even node. The next drawing shows that actual link. No extra cut is present in your code.

This task differs from midpoint reversal and zipper merging: it partitions by original position and appends the reversed even group.

## 2. Extract: let the two pointers leapfrog

![Actual links and pointer values after two extraction iterations](assets/iterative_reversal_diagram2_extraction_trace.svg)

Think of `odd` and `even` as bookmarks at the ends of the groups we are building. `evenHead` is an anchor: it keeps node 2 reachable while `even` moves ahead. None of these variables copies a node.

For the six-node example, the first iteration executes four statements in this exact order:

| Statement | What it does |
| --- | --- |
| `odd->next = even->next` | Changes node 1's next link from node 2 to node 3. |
| `odd = odd->next` | Moves the odd bookmark to node 3. |
| `even->next = odd->next` | Changes node 2's next link from node 3 to node 4. |
| `even = even->next` | Moves the even bookmark to node 4. |

Notice the order: **node 3 still points to node 4** when the third statement reads `odd->next`. That old link tells us where the next even node lives.

The second iteration changes node 3's next link to node 5 and node 4's next link to node 6. Now `odd` is 5, `even` is 6, and `evenHead` is still 2. The loop stops because node 6's next link is null.

The red link in the last row is deliberate: **node 5 still points to node 6**. This is an existing valid link awaiting the final splice, not a dangling pointer. The even chain is reachable from `evenHead`, and the odd-position prefix is reachable from `head`.

For odd N = 5, the last iteration instead sets node 4's next link to null and moves `even` to null. Node 5 already has a null next link. Both lengths leave `odd` on the final odd-position node.

## 3. Reverse: save, flip, advance

![The reversed prefix grows as the unreversed even suffix shrinks](assets/iterative_reversal_diagram3_save_flip_advance.svg)

Focus only on the even chain now. Picture turning a road sign around: first remember where the road used to go, then change the sign.

The helper maintains two pieces: `prev` heads the reversed prefix, while `curr` heads the unreversed suffix. Before changing `curr->next`, `nextNode` saves the original successor.

| Completed iteration | Saved `nextNode` | Changed link | `prev` afterward | `curr` afterward |
| --- | --- | --- | --- | --- |
| Node 2 | Node 4 | Node 2's next becomes null | Node 2 | Node 4 |
| Node 4 | Node 6 | Node 4's next becomes node 2 | Node 4 | Node 6 |
| Node 6 | Null | Node 6's next becomes node 4 | Node 6 | Null |

Why save first? After `curr->next = prev`, following `curr->next` walks backward. Without the saved successor, the helper loses its route into the remaining even nodes. The original saved even head, node 2, becomes the null-terminated tail.

When `curr` becomes null, the helper returns `prev`, which is node 6. `reorderList` stores it in `reversedEvenHead`, then assigns `odd->next = reversedEvenHead`. For N = 6 that writes the same node-6 pointer the odd tail already held; for N = 5 it replaces the odd tail's null link with node 4.

## 4. The tiny input that catches the null bug

![A three-node list makes even null; the source guard avoids dereferencing it](assets/iterative_reversal_diagram4_null_guard.svg)

On `[1, 2, 3]`, one extraction iteration leaves `odd` at node 3 and `even` at null. Node 2 is a one-node even chain. It reverses to itself; the final splice produces `[1, 3, 2]`.

The drawing compares conditions evaluated **before that splice**:

- `odd->next && even->next` happens to stop on this particular acyclic input: node 3's next is null, so C++ short-circuits before evaluating `even->next`. It is **not** an example of a crash on this input.
- Reading `even->next` first, such as `even->next && odd->next`, dereferences null and is invalid.
- Your actual condition, `even != nullptr && even->next != nullptr`, directly guards the pointer it dereferences and expresses the needed condition: an even node and a following odd node exist.

Empty, one-node, and two-node lists return before initialization because of the short-circuit guard `!head || !head->next || !head->next->next`.

## 5. Why every node survives, and what the work costs

![Final node identities and the concrete counts of loop iterations](assets/iterative_reversal_diagram5_invariant_and_cost.svg)

The five-second proof is about reachability:

1. At each extraction loop boundary, the built odd-position prefix keeps its original order; the built even-position prefix also keeps its original order. `odd` and `even` identify their frontiers. The remaining suffix is still reachable; `head` and `evenHead` preserve the two starting points. If `even` is non-null, it is the original node immediately after the current odd frontier.
2. Each iteration connects the next odd node and the next even node to their own groups. Nodes are bypassed from one path while retained through the other path.
3. During reversal, the reversed prefix and unreversed suffix contain every even node exactly once between them. Saving `nextNode` preserves the suffix while one node moves to the prefix.
4. The final splice connects the last odd node to the returned even head. The reversed chain ends at the original first even node, whose next is null. The resulting traversal visits each original node once and terminates.

For N ≥ 3, extraction runs `floor((N - 1) / 2)` iterations. Reversal runs `floor(N / 2)` iterations, and the splice is one assignment. For N = 6, the drawing shows **2 + 3 + 1**. These are counts of iterations/actions, not counts of every pointer assignment: extraction writes two node links per iteration, reversal writes one, and the splice writes one.

Their sum is linear in N. The algorithm holds a fixed number of local pointers, with no recursive frames or auxiliary container: **O(N) time, O(1) auxiliary space**. `createList` allocates input nodes in the demonstration program; those allocations are separate from `reorderList`'s auxiliary storage.

Useful checks to say out loud:

| Original values | Expected values after reordering |
| --- | --- |
| `[]`, `[7]`, `[7, 8]` | Unchanged |
| `[1, 2, 3]` | `[1, 3, 2]` |
| `[1, 2, 3, 4, 5]` | `[1, 3, 5, 4, 2]` |
| `[10, 20, 30, 40, 50, 60]` | `[10, 30, 50, 60, 40, 20]` |
| `[7, 7, 7, 7]` | Same printed values; node identity order is positions 1, 3, 4, 2. |

The input contract is a finite, acyclic singly linked list. Existing cycles need separate handling; this implementation has no cycle detection.

## 6. 30-second rapid revision

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| --- | --- | --- | --- |
| 1 | Two logical groups | Partition by position | “I keep odd-position nodes in order and reverse the even-position chain.” |
| 2 | Leapfrogging bookmarks | Keep both starts reachable | “`evenHead` stays fixed while `odd` and `even` advance.” |
| 3 | Saved road ahead | Save before flipping | “I save `curr->next`, reverse the link, then advance using the saved pointer.” |
| 4 | Null even bookmark | Guard the dereference | “`even && even->next` safely handles both odd and even lengths.” |
| 5 | Every node appears once | Preserve identity, terminate | “I append at the odd tail; the original first even node becomes the null tail.” |
| 6 | Two loop counts + splice | Linear work, fixed storage | “Extraction and reversal are linear overall; auxiliary space is constant.” |

## 7. Complete algorithm from the saved source

The following two functions match the implementation in [solution.cpp](solution.cpp). The source also contains the node definition, recursive helper, and demonstration utilities. The solution file has not been edited for these notes.

```cpp
ListNode* reverseListIterative(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    return prev;
}

void reorderList(ListNode* head) {
    if (!head || !head->next || !head->next->next) {
        return;
    }

    ListNode* odd = head;
    ListNode* even = head->next;
    ListNode* evenHead = even;

    while (even != nullptr && even->next != nullptr) {
        odd->next = even->next;
        odd = odd->next;

        even->next = odd->next;
        even = even->next;
    }

    ListNode* reversedEvenHead = reverseListIterative(evenHead);
    odd->next = reversedEvenHead;
}
```

A push-front extraction can build the even chain in reverse order while scanning, but it is not implemented in `solution.cpp`. It shares O(N) time and O(1) space; it changes the pointer choreography rather than the asymptotic bounds.
