---
type: support
title: Merge Sort On Linked List — Notes
parent_problem: '[[topics/linked-lists/merge-sort-on-linked-list/problem]]'
topic: linked_list
---

# Merge Sort on a Linked List — Split, Save, Cut, Reconnect

[Merge Sort On Linked List](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** divide and conquer + slow/fast pointers + sorted-list merge

**Interview practice:** Uber, Meta, Google, Amazon

**Sorting target:** O(n log n) time · O(log n) auxiliary space for this recursive implementation

Let's break this down together. A linked list is a chain of objects connected by `next` pointers. To sort it, we can keep every object and change the order of those connections.

These notes follow [your solution](solution.cpp): `helper(head, end)` uses an **inclusive end node**, and `merge` compares with `<`. Those two details determine the split boundaries and the behavior on ties.

## 1. The mental leap: make smaller chains easy

![Diagram 1: Recursion splits the chain into singletons and merges sorted runs back together](assets/diagram1_split_and_reconnect.svg)

Think of two friends each holding a sorted stack of numbered tickets. They only need to compare their front tickets to decide which ticket comes next. A linked list lets us do the same thing by reconnecting existing nodes.

Read the diagram from top to bottom:

1. The chain starts with values `4, 2, 1, 3`.
2. The blue branches split it into `4, 2` and `1, 3`.
3. Split again. Each one-node chain is already sorted.
4. The green arrows merge the singletons into `2, 4` and `1, 3`.
5. Merge those two sorted chains into `1, 2, 3, 4`.

The letters below the nodes are object identities: A carries `4`, B carries `2`, C carries `1`, and D carries `3`. The final chain is C, B, D, A. Notice how the values stay attached to their original objects while the links change.

The picture shows the dependency tree. Actual execution sorts the left half first, sorts the right half next, then merges their returned heads.

**The aha moment:** an array merge usually needs a buffer; a linked-list merge can attach the existing nodes directly. The sorting routine allocates no new data nodes. Its temporary dummy node only helps build the result.

Copying values into a vector and sorting is a valid alternative when O(n) extra storage is acceptable. Relinking is useful when each node also carries a record that must stay attached to its value.

## 2. The split: inclusive end, save before cutting

![Diagram 2: Slow and fast pointers locate the split, then the right head is saved before cutting](assets/diagram2_middle_save_cut.svg)

### Read the pointer positions

Both pointers begin at `start`. Each loop moves `slow` one link and `fast` two links:

```cpp
while (fast != end && fast->next != end) {
    slow = slow->next;
    fast = fast->next->next;
}
```

For the four-node example, one iteration puts `slow` at value `2` and `fast` at value `1`. The next node after `fast` is the inclusive `end`, value `3`, so the loop stops. The middle is value `2`: the left half owns two nodes, and the right half owns two nodes.

**Why the guard is safe:** `end` must be a reachable node in this nonempty segment. If `fast` is already `end`, short-circuit evaluation avoids reading `fast->next`. Otherwise, the second comparison stops a two-step jump from crossing the segment's tail. This is a boundary guard, not a numeric sentinel.

### Save, then cut

```cpp
ListNode* next_start = mid->next;
mid->next = nullptr;
```

Imagine unclipping two train carriages. Keep hold of the first carriage of the right train **before** unclipping it. If you cut first and then read `mid->next`, you get `nullptr` and lose your route to the right half.

After cutting:

- `helper(head, mid)` owns the left, null-terminated chain.
- `helper(next_start, end)` owns the right, null-terminated chain.
- The halves share no data nodes. Every original node belongs to exactly one half.

### Check the small sizes out loud

| Segment size | Slow's final position | Left / right sizes | Why it terminates |
|---|---|---|---|
| 1 | No middle search | Base case | `head == end` returns the singleton |
| 2 | First node | 1 / 1 | `fast->next == end` stops immediately |
| 3 | Second node | 2 / 1 | One jump lands `fast` on `end` |
| 4 | Second node | 2 / 2 | One jump puts `fast` just before `end` |
| 5 | Third node | 3 / 2 | Two jumps land `fast` on `end` |

Your convention chooses the first middle for even lengths. A common alternative starts `fast` at `head->next` and uses null-based guards. Both work with matching boundaries and base cases; avoid mixing the two recipes.

## 3. The merge: move one front pointer at a time

![Diagram 3: Two sorted input runs are rewired into a single chain, with the next links drawn as a weave](assets/diagram3_merge_pointer_timeline.svg)

Let's give the two friends the sorted runs `[2, 4]` and `[1, 3]`. The left side shows those original runs; the right side shows the new links as a weave. Follow the three numbered green arrows:

1. Compare `2` and `1`. Take node `1` from the right; move `l2` to `3`.
2. Compare `2` and `3`. Take node `2` from the left; move `l1` to `4`.
3. Compare `4` and `3`. Take node `3` from the right; `l2` becomes null.
4. The remaining left suffix `[4]` is already sorted. Attach it with one pointer assignment.

In the weave, node C (`1`) points upward to B (`2`), B points diagonally to D (`3`), and D points upward to A (`4`). The bottom row straightens that same chain so you can check the order. At the end, `curr` remains at D: attaching the leftover suffix does not advance `curr` again. The `l1` suffix pointer still identifies A.

After each choice, `curr` moves to the chosen node. The source pointer and the result tail have different jobs: `l1` / `l2` track the unconsumed runs; `curr` tracks the end of the chosen prefix.

**The invariant:** the chosen prefix is sorted, and `curr` is its last node. Its outgoing link can temporarily still point into an unconsumed suffix; the next attachment overwrites that link. The result is finalized when the remaining suffix is attached.

### Why choosing the smaller front is correct

Each run is sorted, so neither run hides a smaller value behind its front. The smaller of the two fronts is therefore a smallest remaining value overall. Append it and repeat. This local choice is safe because the recursive calls already sorted both runs.

### What the dummy node buys us

`dummy` acts like a spare coat hook: there is always somewhere to attach the first node. Start `curr` at `&dummy`, then use the same attachment logic for every choice.

Return `dummy.next`, not `&dummy`. The dummy is a local object that disappears when `merge` returns; its `next` points to an existing data node whose lifetime continues.

There is **no deduplication step**. Two equal-valued nodes are still two separate records and both must survive the merge. Merging runs of lengths `a` and `b` takes O(a + b) time and O(1) auxiliary space.

## 4. Tiny counterexamples: boundaries and stability

![Diagram 4: A two-node non-shrinking split and the different orders produced by tie comparisons](assets/diagram4_boundary_and_stability_traps.svg)

### Trap A: selecting the tail of a two-node segment

Look at `[2, 1]` in the top half. If an incompatible middle finder selects the last node, the left call receives the same two-node segment again. The size never decreases, so recursion cannot finish.

Your inclusive-end guard avoids this: `fast->next == end` is true before the first iteration, so `mid` stays at the first node. Cutting there produces two singleton calls.

Also keep the physical cut. These recursive merges walk until `nullptr`; they do not accept an `end` argument. Without the cut, the left half can still reach the right half, violating the disjoint-input assumption of `merge`.

### Trap B: sorted values do not guarantee stable records

The bottom half labels two distinct nodes `5A` and `5B`. Both have value `5`; A appeared first in the original list.

With your current comparison:

```cpp
if (l1->val < l2->val)
```

Equality takes the `else` branch. The right node B is attached before the left node A. Values are sorted, but their original order is reversed: **this implementation is not stable**.

If stability is required, use `<=` so the left node wins ties. Stable recursive halves plus a left-first tie rule preserve the original order of equal keys throughout the sort. This is an optional comparator change; the code block below documents your current `<` behavior.

### A company-style mental hook

Imagine an Uber dispatch practice scenario where two driver records have the same ETA. If earlier queue position breaks ties, a stable merge preserves that order. Likewise, two Meta feed records with equal timestamps may need an explicit secondary key or stable ordering. These are teaching scenarios, not claims about those companies' implementations.

### Where simpler alternatives cost more

- Repeatedly scanning the entire remaining chain for its minimum takes O(n²) time: `n + (n - 1) + ... + 1` visits.
- Insertion sort can take O(n²) time on unfavorable input, though it may be useful for small or nearly sorted lists.
- A vector-based sort takes O(n) extra storage. That trade-off can be reasonable when memory and node identity constraints allow it.

## 5. The halving invariant and the space bill

![Diagram 5: Eight nodes remain across each split level while one active path produces four live stack frames](assets/diagram5_interview_flashcard.svg)

Read the rows on the left: the same eight values appear at every depth. The brackets separate the runs, and the orange nodes identify one active call path. Follow its sizes: `8`, `4`, `2`, `1`. Each call roughly halves the number of nodes it owns. That gives O(log n) stack depth.

Now look at the stack on the right. At the singleton, `helper(1 node)` sits above its waiting ancestors for `2`, `4`, and `8` nodes. Four frames are live in this eight-node example. The blue sibling runs will be handled later; they do not all occupy the stack together.

**The five-second time proof:** at one recursion depth, the disjoint segments contain at most n nodes altogether. Finding their middles and merging their runs costs O(n) across that depth. There are O(log n) depths, so total sorting time is O(n log n). The initial scan to locate the tail adds O(n).

Equivalently, `T(n) = T(ceil(n/2)) + T(floor(n/2)) + O(n)`.

**The space bill:** each helper frame keeps a constant number of pointers. Only a path of O(log n) frames is live at once, plus constant merge storage. Relinking uses existing nodes, but recursion still uses auxiliary space: the recursive sort is O(log n), not O(1).

The standalone harness in `solution.cpp` also stores the input in a vector and allocates the input nodes. Its total storage is O(n); distinguish that from the sorting routine's auxiliary-space bound.

For the strict O(1) auxiliary-space follow-up, use iterative bottom-up merge sort. Merge runs of width `1`, then `2`, then `4`, and so on. Explicit run cuts and a pass tail replace the recursive stack while keeping O(n log n) time.

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
|---|---|---|---|
| 1 | Blue branches, green convergence | Small sorted runs are easy to combine | “Split recursively, then reconnect existing nodes in sorted order.” |
| 2 | Slow at `2`, end at `3` | Boundaries must agree | “My helper includes end; the guard selects the first middle for even lengths.” |
| 3 | Save, then red cut | Keep access to both halves | “Save mid's successor, then set mid->next to null.” |
| 4 | Green links weave C, B, D, A | Fronts reveal the next minimum | “Append the smaller front, advance that source and the tail, then attach the suffix.” |
| 5 | `5A` and `5B` | Equal values still have identity | “Less-than sorts values; less-than-or-equal makes left nodes win ties for stability.” |
| 6 | Eight nodes per row; four live frames | Halving controls depth | “O(n log n) time, O(log n) stack; bottom-up removes recursion.” |

Try saying this once without looking:

> “I find a balanced middle using slow and fast pointers, save the right head, and cut the chain. I recursively sort both halves and merge by relinking the smaller front node. Each level does linear work, with logarithmic depth. My recursive sort uses O(log n) stack space. If stability matters, the left node must win equal-value comparisons.”

## 6. Clean implementation of the sorting routine

This complete callable routine follows your inclusive-end approach. It assumes a finite, acyclic list and exclusive permission to change its links. The caller owns the data nodes before and after sorting.

```cpp
struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int value = 0, ListNode* successor = nullptr)
        : val(value), next(successor) {}
};

ListNode* get_middle(ListNode* start, ListNode* end) {
    ListNode* slow = start;
    ListNode* fast = start;

    // end belongs to this segment. Stop before fast crosses it.
    while (fast != end && fast->next != end) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

ListNode* merge(ListNode* l1, ListNode* l2) {
    ListNode dummy;
    ListNode* curr = &dummy;

    while (l1 && l2) {
        // Matches solution.cpp: the right node wins a tie.
        // Use <= instead of < if stable ordering is required.
        if (l1->val < l2->val) {
            curr->next = l1;
            l1 = l1->next;
        } else {
            curr->next = l2;
            l2 = l2->next;
        }
        curr = curr->next;
    }

    // The surviving suffix is already sorted.
    curr->next = l1 ? l1 : l2;
    return dummy.next;
}

ListNode* helper(ListNode* head, ListNode* end) {
    // Internal calls always receive a nonempty, null-terminated segment.
    if (head == end) return head;

    ListNode* mid = get_middle(head, end);
    ListNode* next_start = mid->next;  // Save the right entrance first.
    mid->next = nullptr;             // Give each half its own tail.

    ListNode* left = helper(head, mid);
    ListNode* right = helper(next_start, end);
    return merge(left, right);
}

ListNode* mergesort(ListNode* head) {
    // Empty input is handled before the nonempty helper is called.
    if (!head || !head->next) return head;

    ListNode* end = head;
    while (end->next) end = end->next;
    return helper(head, end);
}
```

### Final whiteboard checks

| Input / concern | What to check |
|---|---|
| Empty list | Top-level guard returns `nullptr` |
| One node | Same node is returned |
| Two nodes in reverse order | Split is 1 / 1, then values are ascending |
| Odd length | Extra node belongs to the left half |
| Already sorted / reverse sorted | Both still take O(n log n) time |
| Duplicate values | Every node survives; stability depends on the tie rule |
| Negative values | Ordinary signed comparisons work; dummy's value is never compared |
| Node identity | Same node objects and attached records remain in the result |
| Cyclic list | Outside this routine's contract; detect or remove the cycle first if required |

Keep the rhythm in your head: **split, save, cut, sort both, merge, return the new head**.
