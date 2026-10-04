# Merge K Sorted Lists — Keep One Front Ticket Per Queue

**Difficulty:** Hard · **Pattern:** min-heap frontier + balanced pairwise merging

**Interview practice:** Uber, Meta, Google, Amazon

**Symbols:** `N` = total nodes, `K` = input vector length, `H` = initially nonempty lists (`H ≤ K`).

Let's break this down together. Imagine several people holding sorted stacks of numbered tickets. You want one sorted stack, but you can only take the front ticket from each person. The smallest front ticket is always safe to take next.

These notes follow [your solution.cpp](./solution.cpp): the default `mergeKLists` uses a min-heap; the other implementations merge pairs recursively or by doubling an interval. The diagrams use your sample `A = [1,4,5]`, `B = [1,3,4]`, `C = [2,6]`.

## 1. The aha moment: only the front ticket can win

![Diagram 1: Sorted chains contribute just their current heads to the minimum contest](./assets/diagram1_head_frontier.svg)

Read the picture from left to right:

1. Each blue candidate represents the **first unmerged node** of one chain.
2. In A, the hidden `4` and `5` cannot be smaller than its current `1`. The same reasoning applies to every list.
3. Compare just `1A`, `1B`, and `2C`. Either `1` can win this tie.
4. Once we take `1A`, A's next candidate becomes `4A`. B and C keep their candidates.

Here, `1A` means “the node with value 1 from list A”; A is a teaching label, not a field in the code.

**Why this greedy choice is correct:** every unmerged node belongs to a sorted suffix, so its value is at least that suffix's head. The minimum of those heads is therefore a global minimum of all unmerged nodes. Repeat this argument after each pop.

Scanning all heads after every output node is correct, but can cost O(NK). A min-heap keeps the same contest organized with O(log(H+1)) work per update and at most H pointers.

Flattening and sorting is also a valid solution when extra storage is acceptable. It costs O(N log N), uses O(N) storage, and misses the opportunity to exploit already sorted chains.

## 2. The heap loop: pop, attach, advance, reveal

![Diagram 2: Four heap pops reveal successors and grow the committed output prefix](./assets/diagram2_heap_pointer_trace.svg)

Think of the heap as a receptionist holding one front ticket for each unfinished queue. When a queue wins, only that queue hands over its next ticket.

### Walk through the four steps

1. **Pop `1A`.** Append it, then push `4A`. Candidates are now `1B, 2C, 4A`.
2. **Pop `1B`.** Append it, then push `3B`. Candidates are `2C, 3B, 4A`.
3. **Pop `2C`.** Append it, then push `6C`. Candidates are `3B, 4A, 6C`.
4. **Pop `3B`.** Append it, then push `4B`. Candidates are `4A, 4B, 6C`.

The diagram writes heap contents in increasing value order for readability; the internal heap array is not fully sorted. The comparator does not specify whether A or B wins equal values, so the picture shows **one valid execution**.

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

![Diagram 3: A max-heap produces an unsorted counterexample while sequential merging repeatedly processes a growing prefix](./assets/diagram3_ordering_and_repeated_work.svg)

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

The red bars show merge sizes, not measured pointer operations. A two-way merge can attach a remaining suffix in O(1), so actual work depends on the values. Balanced merging limits the number of rounds containing any node to O(log K).

### Stories to make the idea stick

These are practice analogies, not claims about company implementations:

- **Uber:** merge regional candidate lists already ordered by ETA. After one region supplies a candidate, only that region advances.
- **Meta:** merge chronological post streams. For newest-first output, reverse both the input ordering and the priority rule.
- **Google:** imagine merging sorted search-result runs using one visible candidate per run.
- **Amazon:** merge packaging queues ordered by departure time, always choosing the earliest visible package.

For asynchronous streams, an empty buffer is not necessarily an exhausted stream. Before emitting a candidate, you need a head, end-of-stream signal, or trustworthy lower bound from every other stream. An unseen late arrival could otherwise belong earlier in the output.

## 4. Pairwise merging: the interval is your round clock

![Diagram 4: Five lists merge into blocks with intervals 1, 2, and 4, carrying an unmatched list forward](./assets/diagram4_pairwise_tournament.svg)

Think of teammates pairing up to combine their sorted stacks. In the next round, pairs become teams of four. Nobody needs a central heap.

The five-list example shows why an odd K is safe:

1. **`interval = 1`:** merge indices 0 with 1, and 2 with 3. Index 4 waits.
2. **`interval = 2`:** merge the run at 0 with the run at 2. Index 4 waits again.
3. **`interval = 4`:** merge the run at 0 with the run at 4. Index 0 now holds the entire result.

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

![Diagram 5: Head candidates converge on a minimum, which is appended before its successor re-enters the contest](./assets/diagram5_interview_flashcard.svg)

Follow the blue convergence arrows to the minimum, the green arrow to the output, and the purple loop back to the head frontier. One output node creates at most one replacement candidate.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Front ticket of each queue | Sorted suffixes hide no smaller candidate | “The next global minimum is among the current heads.” |
| 2 | Growing output timeline | Pop, attach, advance, reveal | “I append the minimum node and push only its non-null successor.” |
| 3 | Two separate `1` tickets | Keep every node | “Equal values are retained; cross-list tie order is unspecified.” |
| 4 | Red priority counterexample | Comparator direction matters | “`a->val > b->val` puts the smallest node at the top.” |
| 5 | Teams of 2, 4, 8 | Balanced rounds bound repeated work | “Pairwise merging takes O(N) node work per level and O(log K) levels.” |
| 6 | Heap capacity / copied heads | Count actual allocations | “The heap stores at most K pointers; O(1) iterative space requires reusing the head vector.” |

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

[Return to interviewer Q&A](./problem.md) · [Read the heap and pairwise implementations](./solution.cpp)
