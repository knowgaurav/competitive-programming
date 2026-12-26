---
type: support
title: Intersection of K Lists — Recursive Divide and Conquer
parent_problem: '[[topics/linked-lists/intersection-of-k-lists/problem]]'
topic: linked_list
---

# Intersection of K Lists — Recursive Divide-and-Conquer

**Pattern:** shared-suffix reduction + two-pointer head switching · **Study level:** medium · **Interview practice:** Uber, Meta, Google, Amazon.

**Source:** the second `getKIntersectionNode`, `mergeLists`, and `getTwoIntersectionNode` in [solution.cpp](solution.cpp). For K lists of maximum length N, this implementation uses **O(KN) worst-case time and O(log K) auxiliary stack space** for K ≥ 2. Its pointer comparisons work with duplicate values. It changes neither caller heads nor node links.

Compare [length alignment](length-alignment.md): O(KN) time, O(K) length storage, caller-head mutation, and value comparisons that depend on the special builder. Read [problem.md](problem.md) for the mock interview.

## 1. The mental leap: a whole group fits in one pointer

![A physical four-list graph reduces pairwise common suffixes P and X to the all-list answer X](assets/recursive_divide_and_conquer_diagram1_suffix_reduction.svg)

Let's break this down together. If two paths reach the same physical node P, they share every node after P. We can summarize their entire common part by returning **a pointer to P**. We do not need to copy the common nodes or collect them into a set.

In the picture, A and B first meet at P, value 7. C and D first meet at X, value 9. P's suffix includes X, but C and D do not include P. Therefore, intersecting the two group representatives P and X returns X.

This is a tournament where the thing passed upward is a shared suffix, rather than a winner's score:

1. `mergeLists(lists, 0, 3)` splits at `mid = 1`.
2. The left group, indices 0 and 1, returns P.
3. The right group, indices 2 and 3, returns X.
4. The root calls `getTwoIntersectionNode(P, X)` and returns X.

The arrows in the upper picture are real `next` links. P, X, and Y each appear once there because they are shared allocations. The lower arrows show results passed between calls; they do not create or change list links.

A useful Amazon interview analogy is several feeder paths joining a common conveyor suffix: summarize each group by its first shared junction, then compare those junction paths. This is a teaching story, not a claim about Amazon's software.

## 2. The two-list helper: swap routes when you hit null

![Exact pointer states for intersecting P-X-Y with X-Y, including null and head-switch ticks](assets/recursive_divide_and_conquer_diagram2_head_switch_trace.svg)

Think of two walkers borrowing each other's routes. One starts on the three-node path P, X, Y. The other starts on the two-node path X, Y. They initially reach X at different times. Switching starting routes absorbs that length difference.

| Loop updates so far | `l1` | `l2` | Next action |
|---|---|---|---|
| 0 | P | X | Both follow `next` |
| 1 | X | Y | Both follow `next` |
| 2 | Y | null | `l1` follows `next`; `l2` restarts at headA = P |
| 3 | null | P | `l1` restarts at headB = X; `l2` follows `next` |
| 4 | X | X | Equality ends the loop; return X |

Notice that the null position is a real intermediate state. The code checks whether the **current pointer** is null, not whether its `next` is null. Jumping directly from the last node to the other head changes this execution and can destroy termination on disjoint input.

For a nonempty shared suffix, let a and b be the private prefix lengths and c the shared suffix length. If a ≠ b, both pointers reach the first shared node after a + b + c + 1 loop updates: the +1 counts the null-to-other-head transition. Here a = 1, b = 0, c = 2, giving 4 updates. If a = b, they meet during their first traversal after a updates; there is no need to finish both routes.

With disjoint lengths A and B, equal lengths reach null together after A updates. Unequal lengths reach null together after A + B + 1 updates. These are loop-update counts, not counts of distinct node visits. In every case the bound is O(A + B + 1), with two local pointers and O(1) helper space.

## 3. A real trade-off: a null result does not prune this code

![Distinct equal-valued nodes yield null on the left, but the right subtree and null-versus-R helper still execute](assets/recursive_divide_and_conquer_diagram3_null_and_identity.svg)

The two one-node lists U and V both contain 42, but their addresses differ. The helper correctly returns null. The right subtree still runs and returns the two-node suffix R, S.

At the root, the source then calls `getTwoIntersectionNode(nullptr, R)`. It does not immediately return just because one group failed. The pictured trace takes three updates:

1. `l1` restarts at R while `l2` advances to S.
2. `l1` advances to S while `l2` advances to null.
3. Both become null; the helper returns null.

This is correct, but it performs avoidable work. A check before the combine could avoid that helper traversal. A check after the left recursive call and **before** the right recursive call could also avoid evaluating the right subtree. Neither check is present in the saved implementation. Those are possible improvements to discuss, not behavior assumed by these diagrams.

Similarly, the source runs its subtrees sequentially. A balanced tree exposes independent groups that could be evaluated concurrently with an appropriate runtime, but recursion alone does not make this code parallel.

## 4. The proof and the real recursion cost

![An eight-list reduction shows 4, 2, and 1 combines and a separate four-frame live descent](assets/recursive_divide_and_conquer_diagram4_tree_flashcard.svg)

**Five-second proof:** each leaf returns its input head. Assume each child correctly represents the nodes shared by its group. Their two-list intersection is exactly the suffix shared by both groups, so the parent returns the correct representative for their union. If either child has no shared node, the union has none. The root therefore represents all K lists.

The helper finds the first shared object because switching routes cancels the private-prefix length difference. No node can be shared and then diverge: the object's unique `next` determines its suffix. This proof assumes finite acyclic singly linked lists.

The tree has K leaves and K − 1 combines. Each combine handles suffixes no longer than N and costs O(N + 1), so total time is O(K(N + 1)); for N ≥ 1, the usual bound is O(KN). If all input heads are null, N = 0 but the recursive tree still costs O(K).

For K = 8, the levels contain 4, 2, and 1 helper calls. Adding the levels counts seven combines; it does not multiply K by the number of levels. When every list has a different one-node prefix followed by a long common suffix, the bottom-level pairs repeatedly walk that suffix, illustrating how the O(KN) worst case arises.

The total tree is not the live stack. A depth-first descent for K = 8 has four `mergeLists` frames: [0,7], [0,3], [0,1], and [0,0]. The longest descent has at most `ceil(log2 K) + 1` such frames, including the leaf. Helper frames add only constant depth. Thus auxiliary space is O(log K) for K ≥ 2, and O(1) for K = 0 or 1. No vector is copied: the source passes it by reference and keeps each child result in one pointer.

## 5. Edge cases and thirty-second revision

| Input | Actual behavior |
|---|---|
| Empty collection | Entry guard returns null |
| One list | Leaf returns its head, including null |
| Identical heads | Helpers immediately return that head |
| Distinct nodes with equal values | Remain distinct; comparisons use addresses |
| A null or disjoint list | Final result is null, with no subtree-pruning shortcut |
| Odd K | Inclusive ranges split into unequal groups; all indices still participate |
| A cycle | Outside the contract; the helper can fail to terminate |

For nonempty acyclic lists, full pairwise intersection does imply a common suffix: every intersecting pair has the same terminal object. However, merely returning the intersection of the first pair can return P when the all-list answer is later at X. The reduction locates the first **all-list** node, rather than just establishing that one exists.

| # | Visual anchor | Core human concept | 30-second interview delivery |
|---|---|---|---|
| 1 | P and X reducing to X | One pointer represents a group | “A group's intersection is a shared suffix, so I pass its head upward.” |
| 2 | Tick 2 and tick 3 null states | Borrow the other route | “Each pointer switches heads at null to cancel unequal prefix lengths.” |
| 3 | U and V containing 42 | Compare objects | “I compare node pointers, not integer values.” |
| 4 | 4 + 2 + 1 combines | Add work across the tree | “There are K − 1 linear-time combines: O(KN) overall.” |
| 5 | Four live range frames | Depth is space | “Only one descent is live: O(log K) auxiliary stack.” |

## 6. Source implementation

The following reproduces the **three algorithm functions from the second implementation**. They use the file's `ListNode` definition and do not include optional pruning guards.


```cpp
ListNode *getTwoIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode* l1 = headA, *l2 = headB;
    while(l1 != l2) {
        l1 = (l1 == NULL) ? headB : l1->next;
        l2 = (l2 == NULL) ? headA : l2->next;
    }
    return l1;
}

// Tournament-tree reduction across K lists
ListNode* mergeLists(vector<ListNode*>& lists, int l, int r) {
    if (l == r) {
        return lists[l];
    }

    int mid = (l + r) / 2;

    ListNode* head1 = mergeLists(lists, l, mid);
    ListNode* head2 = mergeLists(lists, mid + 1, r);

    return getTwoIntersectionNode(head1, head2);
}

// Entry point for K lists intersection using Divide and Conquer
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    if(lists.empty()) {
        return NULL;
    }

    return mergeLists(lists, 0, (int)lists.size() - 1);
}
```

**Source-file packaging:** `solution.cpp` currently contains two complete programs with repeated `ListNode`, entry-function, builder, and `main` definitions. It cannot compile as a single translation unit without separating or selecting those implementations. These guides document each independently and preserve the saved source.
