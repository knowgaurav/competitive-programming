---
type: support
title: Reorder List — Notes
parent_problem: '[[topics/linked-lists/reorder-list/problem]]'
topic: linked_list
---

# Reorder List — Make the Back Walk Forward

[Reorder List](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** Slow/fast pointers, in-place reversal, alternating merge.

**Interview practice:** Uber, Meta, Google, Amazon. The company scenario below is a hypothetical teaching analogy.

**Contract:** Reorder a finite, acyclic singly linked list by changing its `next` pointers. Keep the original nodes and their values. With **n nodes**, the target visits indices `0, n-1, 1, n-2, …`. The head stays the same; the function returns `void`.

**Goal:** O(n) time and O(1) auxiliary space.

## 1. The Aha Moment: Two Streams That Both Walk Forward

![Diagram 1: Split the list, reverse the back half, and alternate the two forward streams](assets/diagram1_two_forward_streams.svg)

Picture a zipper. One side supplies the next node from the front; the other supplies the next node from the back.

The trouble is that a singly linked list only lets us walk forward. Once we reach the last node, there is no link to its predecessor. Finding a new tail by scanning the remaining list each time costs O(n²) overall.

Now look at the requested order for `[1, 2, 3, 4, 5, 6]`: **`[1, 6, 2, 5, 3, 4]`**. Separate alternating positions:

- Front stream: `[1, 2, 3]`.
- Back stream: `[6, 5, 4]`.

Notice what happened? The back stream is just the second half reversed. After that reversal, **both streams can walk forward using ordinary `next` links**.

The whole problem becomes three familiar operations:

1. Find the end of the first half.
2. Cut the list and reverse the second half.
3. Weave one node from each half, repeatedly.

The blue and orange nodes in the diagram keep their original identities. We move links, never values.

> **Memory hook:** “Make the back walk forward, then zip the two streams.”

## 2. Pointer Transitions: Save, Rewire, Advance

![Diagram 2: Save both continuations before inserting a node from the reversed half](assets/diagram2_save_then_weave.svg)

Let's slow the mutation down. Every pointer update is easier to trust when you can name the path it would otherwise erase.

### First, find the split and detach it

The implementation starts `slow` and `fast` at `head`, then moves them one and two links at a time:

```cpp
while (fast->next && fast->next->next) {
    slow = slow->next;
    fast = fast->next->next;
}
```

On six nodes, `slow` finishes at node 3. Save the start of the back half **before cutting**:

```cpp
ListNode* prev = nullptr;
ListNode* curr = slow->next;
slow->next = nullptr;
```

We now own two separate chains. The first ends at `slow`; `curr` keeps the entire second chain reachable.

### Reverse: keep a handle on the unvisited suffix

For a back half `[4, 5, 6]`, the first iteration begins with `curr` at 4 and `prev` null:

| Operation | What it protects or changes |
|---|---|
| `nextTemp = curr->next` | Saves node 5 and the unvisited suffix. |
| `curr->next = prev` | Makes node 4 the end of the reversed prefix. |
| `prev = curr` | Moves the reversed-prefix head to node 4. |
| `curr = nextTemp` | Resumes at node 5 through the saved handle. |

Repeat for nodes 5 and 6. At the end, `curr` is null and `prev` heads `[6, 5, 4]`.

**Reversal invariant:** `prev` heads the already reversed prefix, and `curr` heads the untouched suffix. Together, these two handles keep every back-half node reachable.

### Weave: keep both routes before changing either link

In the diagram, `first` starts at 1 and `second` at 6. Before inserting 6, save the two continuation nodes:

```cpp
ListNode* temp1 = first->next;   // Node 2: next front node.
ListNode* temp2 = second->next;  // Node 5: next back node.

first->next = second;
second->next = temp1;

first = temp1;
second = temp2;
```

After this iteration, the chain from `head` begins `[1, 6, 2, 3]`. The remaining back chain is `[5, 4]`, still reachable through `second`. Next, insert 5 after 2, then 4 after 3.

**The rule for shared resources here is node ownership:** each node belongs to exactly one half after the cut. Each weave consumes one node from each half. There is no value-based deduplication; two nodes with the same value must both survive.

**The guard shield is about pointers.** The early return handles lists shorter than three nodes. Afterwards, `fast` starts non-null and only moves when two successors exist, so it remains non-null. The `&&` short-circuits: if `fast->next` is null, C++ does not evaluate `fast->next->next`.

> **Mutation habit:** Save the route you will need next, then change the link.

## 3. Why Tempting Shortcuts Go Wrong

![Diagram 3: A missing cut creates a cycle, while a detached first half keeps the final tail null](assets/diagram3_cut_and_pointer_traps.svg)

### Forgetting the cut leaves an old link alive

Take `[1, 2, 3, 4, 5]`. The split node is 3. If we omit `slow->next = nullptr`, **node 3 still points to node 4**, even after reversing the back half.

The weave eventually attaches node 4 to node 3. The stale link from 3 back to 4 now closes a cycle. Traversing the result never reaches null.

Cutting first makes node 3 a proper tail. When the weave attaches 4 before it, node 3 still ends at null. That one assignment is part of correctness, not just cleanup.

### Reading an overwritten link loses the original continuation

This looks close to the right merge, but it is wrong:

```cpp
first->next = second;
second->next = first->next;  // Now first->next IS second: self-loop!
```

The old route to the next front node is already gone. Save `temp1` and `temp2` before either write.

### The obvious alternatives have clear costs

| Approach | Time | Auxiliary space | What to say in an interview |
|---|---|---|---|
| Repeatedly find and detach the tail | O(n²) | O(1) | Each tail needs another forward scan. |
| Store node pointers in a vector | O(n) | O(n) | Correct and simple; indexed access supplies the back stream. |
| Use recursion to visit the back first | O(n) | O(n) call stack | The stack stores the return path; it is not constant space. |
| Split, reverse, weave | O(n) | O(1) | Reuse links to create the back stream without storing all nodes. |

For a hypothetical Uber dispatch exercise, imagine interleaving the earliest and latest entries in a batch of trip records. Rewiring a linked batch preserves the original record objects. Copying just their displayed IDs would not preserve record identity. The analogy explains the data constraint; it does not claim this ordering optimizes dispatch.

### A different middle guard is not automatically a bug

With both pointers starting at `head`, `while (fast && fast->next)` lands on the **second middle** for even n. For six nodes, cutting after node 4 gives halves of sizes 4 and 2. Reversing and weaving still yields `[1, 6, 2, 5, 3, 4]`: the last two front nodes are already in the required order.

The current guard chooses the **first middle** for even n. It gives balanced halves and a cleaner invariant: the front has either the same size as the back or one extra node. Keep the split convention and the merge proof consistent.

## 4. The Loop Clock: Parity, Correctness, and Constant Space

![Diagram 4: Odd and even lengths produce balanced halves and a safe second-pointer stopping rule](assets/diagram4_parity_and_merge_invariant.svg)

### The five-second middle proof

Use zero-based indices. After t middle-loop iterations:

- `slow` is at index t.
- `fast` is at index 2t.

This guard allows an iteration only when `fast` has **two** successors. It therefore runs `floor((n-1)/2)` times. `slow` ends at index `ceil(n/2)-1`, the final node of the first half.

| Length | Final `slow` | Final `fast` | First / second sizes |
|---|---|---|---|
| n = 5 | Node 3 | Node 5, the tail | 3 / 2 |
| n = 6 | Node 3 | Node 5, the penultimate node | 3 / 3 |

For odd n, `fast->next` is null. For even n, `fast->next` exists but `fast->next->next` is null. Both cases stop before another move.

### The weave clock counts completed pairs

Let A be the front half and B the reversed back half. After k completed weave iterations, the first k pairs are in the required alternating order. `first` and `second` point to the next unused nodes in A and B.

Each iteration saves both continuations, installs the next pair, and advances both handles. Since `|A| ≥ |B|`, **a non-null `second` always has a matching non-null `first`**. That is why `while (second)` is enough.

When B runs out:

- **Even n:** Both halves are exhausted. The last inserted back node receives a null `temp1`, so it becomes the tail.
- **Odd n:** One front node remains: the original middle. The last inserted back node already points to it, and the earlier cut left its `next` null.

This proves the target order and clean termination. The two disjoint halves and the saved continuation handles also ensure every original node appears exactly once.

### How the space disappears

The vector approach stores all node pointers to access them from the back. Reversal puts that access order directly into the existing links. The algorithm only needs a fixed number of pointer variables, independent of n.

Finding the middle, reversing the back, and weaving are three sequential linear passes: **O(n) total time**, not O(n²). There are no new nodes, growing buffers, or recursive calls: **O(1) auxiliary space**. The sample driver's input vector and list construction are outside the reorder routine's auxiliary-space bound.

## 5. Rapid Revision Flashcard

![Diagram 5: A connected interview pitch for find-middle, cut, reverse, and weave](assets/diagram5_interview_flashcard.svg)

| # | Visual anchor | Core human concept | 30-second interview delivery |
|---|---|---|---|
| 1 | Two forward streams | Reverse to make the back accessible. | “The target alternates the front half with the reversed back half.” |
| 2 | Saved `temp1` / `temp2` | Protect both routes before rewiring. | “I save both next pointers, insert one back node, then advance.” |
| 3 | Red cut and cycle | Remove the old bridge between halves. | “I detach at `slow`, so the eventual tail remains null.” |
| 4 | Odd/even split | The front never runs out before the back. | “Balanced halves let me merge while `second` exists.” |
| 5 | Connected pitch spine | Compose three standard list operations. | “Find middle, split and reverse, then weave: O(n) time, O(1) space.” |

**Say it out loud:**

> “A singly linked list cannot walk backward. I'll find the end of the first half with slow and fast pointers, detach and reverse the back half, then alternate the two chains. I save both continuation pointers before each weave. The front half is equal in length or one node longer, so I stop when the back half runs out. Every original node stays in the list, values remain unchanged, and the algorithm takes O(n) time and O(1) extra space.”

## 6. Edge Cases and Follow-up Questions

| Input | Expected values after reorder | What it checks |
|---|---|---|
| Empty list | Empty list | `head` guard; no dereference. |
| `[7]` | `[7]` | Single node remains the head and tail. |
| `[7, 8]` | `[7, 8]` | Two-node ordering is already correct. |
| `[1, 2, 3]` | `[1, 3, 2]` | Smallest list that changes. |
| `[1, 2, 3, 4]` | `[1, 4, 2, 3]` | Equal halves; final `temp1` is null. |
| `[1, 2, 3, 4, 5]` | `[1, 5, 2, 4, 3]` | Extra middle node remains at the tail. |
| `[9, 9, 9, 9]` | `[9, 9, 9, 9]` | Node identities reorder even though values look identical. |

For the last case, label the original nodes A, B, C, D. Their identity order becomes **A, D, B, C**. A value-only check cannot establish that the right nodes were preserved.

**“Why not merge while `first` exists?”** For odd n, the front has one extra node. The back runs out first, so a loop that blindly dereferences `second` while `first` remains would fail.

**“Can I use the same first two steps for a palindrome check?”** Yes. Reverse the second half, compare corresponding values, then reverse it again and reconnect it if the caller expects the original structure to be restored. A palindrome check compares; Reorder List weaves.

**“What if the links are immutable?”** The in-place algorithm no longer applies. A vector of node pointers can describe the visit order without changing links. For a forward-only stream, even emitting the last item second requires reaching it and retaining access to the items skipped along the way.

## 7. Complete Clean Implementation

The routine below follows the same guards, split convention, pointer names, and update order as [solution.cpp](solution.cpp). `ListNode` is included to make the algorithm self-contained; the existing solution also has a sample input/output driver and a vector alternative.

```cpp
struct ListNode {
    int val;
    ListNode* next;

    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

void reorderList(ListNode* head) {
    // Fewer than three nodes already have the required order.
    if (!head || !head->next || !head->next->next) {
        return;
    }

    // Stop at the first middle for even n: front size >= back size.
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    ListNode* prev = nullptr;
    ListNode* curr = slow->next;
    slow->next = nullptr;  // Detach before reversing: the front tail stays null.

    while (curr) {
        ListNode* nextTemp = curr->next;  // Preserve the untouched suffix.
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }

    ListNode* first = head;
    ListNode* second = prev;  // Head of the reversed back half.
    while (second) {
        // Save both continuations before overwriting either link.
        ListNode* temp1 = first->next;
        ListNode* temp2 = second->next;

        first->next = second;
        second->next = temp1;

        first = temp1;
        second = temp2;
    }
}
```
