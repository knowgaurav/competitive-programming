---
type: support
title: Merge K Sorted Lists — Notes
parent_problem: '[[topics/linked-lists/merge-k-sorted-lists/problem]]'
topic: linked_list
---

# Merge K Sorted Lists — Keep One Front Ticket Per Queue

[Merge K Sorted Lists](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Hard · **Pattern:** min-heap frontier + balanced pairwise merging

**Interview practice:** Uber, Meta, Google, Amazon

**Symbols:** `N` = total nodes, `K` = input vector length, `H` = initially nonempty lists (`H ≤ K`).

Let's break this down together. Imagine several people holding sorted stacks of numbered tickets. You want one sorted stack, but you can only take the front ticket from each person. The smallest front ticket is always safe to take next.

These notes follow [your solution.cpp](solution.cpp): the default `mergeKLists` uses a min-heap; the other implementations merge pairs recursively or by doubling an interval. The heap diagrams use your sample `A = [1,4,5]`, `B = [1,3,4]`, `C = [2,6]`. The comparator diagram uses two shorter lists, and the tournament uses five lists so you can see the unmatched-list guard at work.

**Read the drawings:** each rectangular node has a value field and a `next` field. A dot represents a pointer; `∅` means `nullptr`. Labels such as `A0` identify the original node objects. Purple heap entries show `value | node identity`: they hold pointers to those objects, not copied list nodes. Green links belong to the output being built; red marks a replaced link or a sorting violation.

## 1. The aha moment: only the front ticket can win

![Diagram 1: Eight original nodes contribute three head pointers to a min-heap; the minimum pointer selects the next node](assets/diagram1_head_frontier.svg)

Read the picture from left to right:

1. The blue vertical line picks out the **first unmerged node** of each chain: A0, B0, and C0.
2. The two compartments let you follow the actual `next` links. A1 and A2 hold `4` and `5`; neither can precede A0's `1`. The same reasoning applies to B and C.
3. The heap on the right holds pointers to A0, B0, and C0. Its root is a minimum; siblings need not be ordered. Either value-1 node may win this tie.
4. The orange A0 is one valid winner. The green `pop()` route selects that original object for appending. Next, replace its heap candidacy with A1, whose value is `4`.

Here, A0 is the first object in list A, A1 is the second, and so on. When the prose says `1A`, it means “the value-1 node from A.” These identities are teaching labels, not fields in the code. The second drawing of A0 near `pop()` is a close-up of the same object, not an allocation.

**Why this greedy choice is correct:** every unmerged node belongs to a sorted suffix, so its value is at least that suffix's head. The minimum of those heads is therefore a global minimum of all unmerged nodes. Repeat this argument after each pop.

Scanning all heads after every output node is correct, but can cost O(NK). A min-heap keeps the same contest organized with O(log(H+1)) work per update and at most H pointers.

Flattening and sorting is also a valid solution when extra storage is acceptable. It costs O(N log N), uses O(N) storage, and misses the opportunity to exploit already sorted chains.

## 2. The heap loop: pop, attach, advance, reveal

![Diagram 2: Before-and-after node snapshots show A0.next changing from A1 to B0, curr moving to B0, and B1 entering the heap](assets/diagram2_heap_pointer_trace.svg)

Think of the heap as a receptionist holding one front ticket for each unfinished queue. When a queue wins, only that queue hands over its next ticket.

### Follow the three numbered actions in the drawing

1. **Before rewiring:** A0 has already been appended, so `curr` points to A0. Its red `next` arrow still reaches A1, value `4`. Pop B0, value `1`; the heap now holds C0 and A1. B0's purple `next` arrow still reaches B1, value `3`.
2. **Replace the tail link:** `curr->next = smallest` replaces A0's red link with the green link to B0. Then `curr = curr->next` moves the tail to B0. The committed prefix is now `dummy, A0, B0`; both value-1 nodes survive.
3. **Reveal B's next candidate:** B0's own `next` link was not overwritten. Read it to push B1. The heap now holds C0 (`2`), B1 (`3`), and A1 (`4`). In this particular state they form the root and two children shown. The purple continuation after B1 remains unmerged.

### Continue the sample by hand

1. **Pop `1A`.** Append it, then push `4A`. Candidates are now `1B, 2C, 4A`.
2. **Pop `1B`.** Append it, then push `3B`. Candidates are `2C, 3B, 4A`.
3. **Pop `2C`.** Append it, then push `6C`. Candidates are `3B, 4A, 6C`.
4. **Pop `3B`.** Append it, then push `4B`. Candidates are `4A, 4B, 6C`.

The drawing shows valid heap trees, not a fully sorted array. Only a parent's value must be no larger than its children's. The comparator does not specify whether A or B wins equal values, so the pictures show **one valid execution**.

Your pointer updates are:

```cpp
curr->next = smallest; // Connect the previous output tail to this existing node.
curr = curr->next;     // This node becomes the new output tail.
if (smallest->next != nullptr) {
    pq.push(smallest->next); // Reveal only the winning list's successor.
}
```

Notice the order: the assignment changes the **old tail's** link, then `curr` moves. Reading `smallest->next` still reveals its original successor under the ordinary assumption that the input lists have distinct nodes.

**Committed prefix invariant:** nodes through `curr` are the output chosen so far, in nondecreasing order. In your implementation, `curr->next` can temporarily point into an unmerged suffix. That suffix is not part of the committed prefix yet; the next append overwrites the tail's link. At completion, the final node has a null successor.

### Duplicate values are tickets belonging to different people

Both `1A` and `1B` must appear in the result. This problem merges **all nodes**; it does not deduplicate values. The heap preserves each list's own order but does not promise a particular order across equal-valued nodes from different lists. If that order matters, add a list-index tie-breaker.

The two-list helper uses `<=`, so its left input wins ties. A balanced merge of contiguous list-index blocks can preserve that index order.

### Guards and the dummy node

Skip null heads before inserting them. Skip null successors after a pop. An empty vector or a vector of null heads leaves the heap empty, and `dummy.next` stays null.

`ListNode dummy(0)` is a stack sentinel that removes the special case for the first append. Its value is **never compared**, so negative values and `INT_MIN` work normally. Return `dummy.next`, not `&dummy`: the former points to an original data node; the latter would point to an expired local object. No numeric “impossible score” sentinel is needed for this problem.

## 3. Two traps: wrong priority and repeated prefix work

![Diagram 3: The same input nodes form either an unsorted max-head result or a sorted min-head result, above skewed and balanced merge trees](assets/diagram3_ordering_and_repeated_work.svg)

### Left side: the comparator controls which head wins

For `std::priority_queue`, use:

```cpp
return a->val > b->val;
```

This gives the larger value lower priority, so the minimum appears at `top()`. Use a strict comparison; `>=` is invalid for equal elements. Compare values directly instead of subtracting them, which could overflow.

The diagram's wrong comparator uses `<`. With `A = [1,4]`, `B = [2,3]`, it pops `2B`, then `3B`, then `1A`, then `4A`. The output `2,3,1,4` is unsorted. A largest-head heap cannot produce a descending merge of ascending input chains because larger values remain hidden behind smaller ones.

**Choosing the smallest head greedily is correct.** The failure here is choosing the wrong head.

### Right side: an early list keeps doing extra work

Suppose K lists each contain L nodes. Sequential merging combines an accumulated result with the next list. Merge sizes grow as `2L, 3L, …, KL`; interleaved values can force traversal of much of that growing prefix. The resulting worst-case bound is O(LK²) = O(NK).

Read the lower half of the diagram: the red staircase repeatedly grows one accumulated run from `2L` to `3L` to `4L`. The green tree first combines two independent pairs of size `2L`, then joins them into `4L`. Those labels show run sizes, not measured pointer operations. A two-way merge can attach a remaining suffix in O(1), so actual work depends on the values. Balanced merging limits the number of rounds containing any node to O(log K).

### Stories to make the idea stick

These are practice analogies, not claims about company implementations:

- **Uber:** merge regional candidate lists already ordered by ETA. After one region supplies a candidate, only that region advances.
- **Meta:** merge chronological post streams. For newest-first output, reverse both the input ordering and the priority rule.
- **Google:** imagine merging sorted search-result runs using one visible candidate per run.
- **Amazon:** merge packaging queues ordered by departure time, always choosing the earliest visible package.

For asynchronous streams, an empty buffer is not necessarily an exhausted stream. Before emitting a candidate, you need a head, end-of-stream signal, or trustworthy lower bound from every other stream. An unseen late arrival could otherwise belong earlier in the output.

## 4. Pairwise merging: the interval is your round clock

![Diagram 4: Concrete values from five sorted lists merge through intervals 1, 2, and 4, while the purple path carries L4 forward](assets/diagram4_pairwise_tournament.svg)

Think of teammates pairing up to combine their sorted stacks. In the next round, pairs become teams of four. Nobody needs a central heap.

The five-list example is `L0 = [1,9]`, `L1 = [2,8]`, `L2 = [3,7]`, `L3 = [4,6]`, `L4 = [5,10]`. The circles are a compact view of the node values; horizontal arrows still represent `next` links. Read every result row to see the sorting happen:

1. **`interval = 1`:** indices 0 and 1 become `[1,2,8,9]`; indices 2 and 3 become `[3,4,6,7]`. The purple path carries `[5,10]` forward at index 4.
2. **`interval = 2`:** the runs at 0 and 2 become `[1,2,3,4,6,7,8,9]`. Index 4 still holds `[5,10]`.
3. **`interval = 4`:** merge the run at 0 with the run at 4. Values `5` and `10` find their places; `lists[0]` points to the green final chain `[1,2,3,4,5,6,7,8,9,10]`.

At the start of a round, a block-start entry holds the merged run for up to `interval` original lists. After merging its partner, it holds up to `2 * interval` lists. The guard `i + interval < k` makes sure a partner actually exists.

### The five-second complexity proof

Each round involves disjoint groups of nodes. Their two-way merges require at most O(N) node work in total, and block bookkeeping across all rounds is O(K). Doubling the interval gives ceil(log₂ K) rounds when K ≥ 1. Thus the bound is O(K + N log(K+1)), commonly abbreviated O(N log K) for K ≥ 2 when the head-scan cost is understood.

**At most once per level**, rather than “every node is compared exactly once”: carried blocks and suffix splicing can avoid visits. That only improves the bound.

The recursive version expresses the same grouping by splitting `[left, right]` around `mid`. Its merge helper is iterative, so the recursion stack is O(log K), not O(N).

### The space detail hiding in your signatures

Your two divide-and-conquer wrappers take `vector<ListNode*> lists` **by value**. For an ordinary call with an lvalue vector, that creates a copy containing K pointers. It copies pointers, not the linked-list nodes, but still costs O(K) auxiliary storage.

| Implementation | Auxiliary space for the current code | If the head vector is accepted by reference |
| --- | --- | --- |
| Min-heap | O(H), at most O(K) | Already uses a reference |
| Recursive divide and conquer | O(K) copy + O(log K) stack | O(log K) stack |
| Iterative divide and conquer | O(K) copy + O(1) merge state | O(1), while modifying vector entries |

The O(1) iterative claim applies when you reuse the caller's vector. All versions reconnect original nodes, so even copying the head vector does not preserve the original chain links.

## 5. The 30-second rapid revision flashcard

![Diagram 5: Eight numbered output nodes retain their identities while heap occupancy drops from three pointers to zero as lists finish](assets/diagram5_interview_flashcard.svg)

Follow the eight numbered pops across the green output chain. A0 and B0 both carry `1`; A1 and B2 both carry `4`. Their identities stay distinct.

Now follow the purple staircase. The heap has three pointers initially and after the first five pops: each winning list still has a successor to offer. Pop #6 takes B2 and finishes B, so capacity in use drops to two. Pop #7 takes A2 and finishes A, leaving one. Pop #8 takes C1 and finishes C, leaving zero. The heap snapshot after pop #5 holds B2 (`4`), A2 (`5`), and C1 (`6`).

This makes the space bound visible: there is at most one candidate per unfinished list, even though the output contains all N nodes.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Three highlighted heads beside eight original nodes | Sorted suffixes hide no smaller candidate | “The next global minimum is among the current heads.” |
| 2 | Red A0→A1 link becomes green A0→B0 | Pop, attach, advance, reveal | “I append the minimum node and push only its non-null successor.” |
| 3 | A0 and B0 both appear in the final chain | Keep every node | “Equal values are retained; cross-list tie order is unspecified.” |
| 4 | Red bracket under the `3→1` drop | Comparator direction matters | “`a->val > b->val` puts the smallest node at the top.” |
| 5 | Actual runs merge while L4 follows the purple carry path | Balanced rounds bound repeated work | “Pairwise merging takes O(N) node work per level and O(log K) levels.” |
| 6 | Purple occupancy staircase: 3→2→1→0 | Count actual allocations | “The heap stores at most K pointers; O(1) iterative space requires reusing the head vector.” |

**Say this aloud:** “Because each list is sorted, the smallest remaining node must be one of its current heads. I keep those heads in a min-heap, repeatedly append the minimum, and insert its successor. I reuse the nodes, retain duplicates, and skip null pointers. That gives O(K + N log(K+1)) time and O(K) auxiliary space. Balanced pairwise merging gives the same time bound; accepting the head vector by reference makes its iterative form O(1) auxiliary space.”

### Edge cases to check before coding

- `[]` and `[nullptr, nullptr]`: return null; never dereference a null candidate.
- One nonempty list: the heap implementation still processes its N nodes, in O(N); it has no single-list early return.
- Mixed empty and nonempty lists: head scanning costs O(K), even when N is small.
- Duplicate, negative, and extreme values: keep every node and use direct comparisons.
- Uneven lengths: heap capacity shrinks as lists finish; the current heap code still pops every remaining node. The two-list helper can attach its remainder immediately.
- Input assumption: lists are sorted, acyclic, and have no shared physical nodes. Shared suffixes can enqueue the same node twice and lead to cycles after relinking.

## 6. Complete clean C++ implementation

The following implementation follows your heap approach. `ListNode` is included for standalone integration; omit its definition when the platform supplies it. No new data nodes are allocated by the merge.

```cpp
#include <queue>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int value, ListNode* successor = nullptr)
        : val(value), next(successor) {}
};

struct CompareNode {
    bool operator()(const ListNode* a, const ListNode* b) const {
        // A larger value has lower priority. Equal values remain valid ties.
        return a->val > b->val;
    }
};

class Solution {
public:
    ListNode* mergeKLists(std::vector<ListNode*>& lists) {
        std::priority_queue<ListNode*, std::vector<ListNode*>, CompareNode> pq;
        for (ListNode* head : lists) {
            if (head != nullptr) pq.push(head);
        }

        ListNode dummy(0);
        ListNode* curr = &dummy;

        while (!pq.empty()) {
            ListNode* smallest = pq.top();
            pq.pop();

            curr->next = smallest;
            curr = smallest;

            // The selected list alone contributes a replacement head.
            if (smallest->next != nullptr) pq.push(smallest->next);
        }

        return dummy.next;
    }
};
```

Initialization scans K entries and inserts H non-null heads with repeated `push` calls: O(K + H log(H+1)). It does not use a linear-time bulk heap construction. Since H ≤ N when H > 0, the overall bound is O(K + N log(H+1)), and therefore O(K + N log(K+1)). Each data node is inserted and removed exactly once.

Keep the original head pointers only if you understand that their `next` links are changed. In the standalone sample, free the final merged chain once; do not free each old input chain separately afterward.

[Return to interviewer Q&A](problem.md) · [Read the heap and pairwise implementations](solution.cpp)
