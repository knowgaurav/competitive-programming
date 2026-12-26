---
type: support
title: Reorder List 2 — Recursive Reversal
parent_problem: '[[topics/linked-lists/reorder-list-2/problem]]'
topic: linked_list
---

# Reorder List II — the recursive reversal helper

[Reorder List 2](problem.md) · [Study home](../../../Study_Home.md)

**Pattern:** linked-list recursion and returning frames · **Practice level:** Medium · **Interview practice:** Uber, Meta, Google, Amazon

**Source:** [`reverseListRecursive`](solution.cpp). For a chain of m nodes: **O(m) time, O(m) auxiliary call-stack space**. It changes next links in place and returns the new head.

The [iterative reorder guide](iterative-reversal.md) covers the executed algorithm: O(N) time and O(1) auxiliary space. **`reorderList` currently calls `reverseListIterative`; the recursive helper is implemented but unused by that path.** This guide explains the helper independently, using the extracted even chain as a teaching input. It does not claim a second recursive reorder entry point exists.

## 1. Walk to the tail, leaving bookmarks behind

![Three recursive calls wait along the even chain](assets/recursive_reversal_diagram1_call_stack.svg)

Let's take this slowly. The iterative helper carries its reversed prefix in `prev`. Recursion instead says, “Reverse the smaller chain first; then tell me when you're done.” Each caller waits with its own `head` bookmark.

Using even nodes `[2, 4, 6]`:

1. The call with `head` at node 2 requests reversal beginning at node 4 and waits.
2. The call with `head` at node 4 requests reversal beginning at node 6 and waits.
3. Node 6 has no successor. The base case returns node 6 without changing a link.

The staircase represents **call frames, not copies of linked-list nodes**. All frames reference the same existing objects. At maximum depth, three frames are alive for this input. For m nodes, there can be m live frames.

Think of an interview analogy: teammates pass a route correction request down a chain, each keeping a bookmark until the last teammate answers. This illustrates the dependency; it is not a claim about any company's production implementation.

## 2. Return upward: the new head stays fixed

![Returning frames reverse their local links and return the same new head](assets/recursive_reversal_diagram2_unwind_trace.svg)

The important distinction is **local `head` versus returned `newHead`**. Local `head` differs in every frame. The returned new head is node 6 throughout the unwind.

Read the three rows:

1. **Base case:** node 6 returns itself. The earlier links are still unchanged at this instant.
2. **Back at node 4:** `head->next` still identifies node 6. `head->next->next = head` sets node 6's next link to node 4. Then `head->next = nullptr` clears node 4's old link to node 6. The reversed suffix now starts at node 6 and ends at node 4. Node 2 still points to node 4; this alias is shown in the middle row.
3. **Back at node 2:** `head->next` still identifies node 4, now the suffix tail. The first assignment sets node 4's next link to node 2. The second clears node 2's old link to node 4. Returning `newHead` returns node 6, with final order `[6, 4, 2]`.

This is why recursion does not require a local `prev` pointer: each waiting frame remembers the node to append. Its old `head->next` points to the tail of the already-reversed suffix.

The caller must retain the returned pointer. After `reverseListRecursive(evenHead)`, the original `evenHead` still identifies node 2, now the tail. It does not automatically become node 6. The existing reorder function demonstrates the correct returned-head pattern with its iterative helper.

## 3. A temporary cycle is real — and immediately removed

![The first recursive assignment creates a two-node cycle; the second clears it](assets/recursive_reversal_diagram3_clear_old_link.svg)

Zoom in on the node-4 frame. Before the changes, node 4 points to node 6, whose next is null.

1. `head->next->next = head` makes node 6 point back to node 4. For this brief intermediate state, the two arrows form a cycle.
2. `head->next = nullptr` removes node 4's old forward arrow. Now the reversed suffix ends at node 4.

The helper performs those assignments consecutively; it does not traverse the temporary cycle. If the second assignment were omitted, the cycle would remain. A printing loop or list cleanup could then fail to terminate or access freed nodes.

Do not clear `head->next` first either: the following expression needs that pointer to find the suffix tail. Assignment order is part of the algorithm.

## 4. The five-second proof and the actual cost

Start with the smallest case: an empty chain returns null; a one-node chain returns that node unchanged. No `head->next->next` expression is evaluated in either case because the base guard short-circuits.

For a longer acyclic chain, assume the recursive call reverses the successor chain and returns its new head. The current frame's original successor has become the tail of that reversed chain. Point that tail to the current `head`, then set the current head's next to null. The chain has grown by one node, still contains each original node once, and still terminates. Return the same new head.

The call staircase in diagram 1 supplies the space argument: m nodes can require m waiting/live frames. Returning frames each do constant work, giving **O(m) time and O(m) auxiliary space**. Relinking existing nodes does not remove the cost of the call stack.

If this helper were used to reverse the extracted even chain, m would be `floor(N / 2)`, so the full reorder would still take O(N) time but O(N) auxiliary space. That is a hypothetical integration, not the current call path. Large inputs may exhaust the stack; the exact limit depends on the compiler, frame size, and runtime environment.

| Helper input | Returned head and result | What to notice |
| --- | --- | --- |
| Empty | Null | The first guard prevents dereferencing null. |
| `[2]` | Node 2, unchanged | The second guard stops at the tail. |
| `[2, 4]` | Node 4, order `[4, 2]` | One returning frame performs two link writes. |
| `[2, 4, 6]` | Node 6, order `[6, 4, 2]` | Node 6 remains `newHead` throughout the unwind. |
| Two nodes with equal values | Original second node becomes the head | The algorithm operates on object identity, not values. |

The input must be a finite, acyclic chain. A pre-existing cycle prevents the recursion from reaching its tail base case.

## 5. 30-second rapid revision

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| --- | --- | --- | --- |
| 1 | Staircase of bookmarks | Calls hold their own `head` | “I recurse to the tail; each frame remembers one existing node.” |
| 2 | Orange tail node | Keep the returned new head | “The original tail is returned through every frame as `newHead`.” |
| 3 | Two red arrows | Clear the old forward link | “I point the suffix tail back to `head`, then clear `head->next`.” |
| 4 | Growing reversed suffix | Add exactly one node | “The reversed successor chain gains the current node at its tail.” |
| 5 | One frame per node | In-place links still cost stack | “Reversal takes linear time and linear auxiliary stack space.” |
| 6 | Iterative sibling guide | Identify the actual call path | “The saved reorder solution uses the iterative helper for constant space.” |

## 6. Complete implemented helper

This function matches [solution.cpp](solution.cpp); the source file remains unchanged.

```cpp
ListNode* reverseListRecursive(ListNode* head) {
    if (!head || !head->next) {
        return head;
    }

    ListNode* newHead = reverseListRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;

    return newHead;
}
```

For the complete executed reorder implementation and its extraction/splice traces, use the [iterative guide](iterative-reversal.md).
