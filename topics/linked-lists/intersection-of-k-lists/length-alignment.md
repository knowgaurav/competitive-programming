---
type: support
title: Intersection of K Lists — Length Alignment
parent_problem: '[[topics/linked-lists/intersection-of-k-lists/problem]]'
topic: linked_list
---

# Intersection of K Lists — Length Alignment & Lockstep Scan

**Pattern:** equal distance to the tail · **Study level:** medium · **Interview practice:** Uber, Meta, Google, Amazon.

**Source:** the first `getKIntersectionNode` in [solution.cpp](approaches/length-alignment.cpp). Let **K** be the number of lists, **N** the maximum actual list length, and **m** the shortest length. The algorithm uses **O(KN) time and O(K) auxiliary space**. It advances entries in the caller's `lists` vector, without rewriting any node's `next` link.

Read [recursive divide-and-conquer](recursive-divide-and-conquer.md) for the other implemented approach: the same worst-case time, O(log K) stack space, pointer-identity comparisons, and unchanged caller heads. The mock interview lives in [problem.md](problem.md).

> **Read the implementation honestly:** this version compares `curr->val` with `lists[i]->val`. It works with this file's `GetList` builder because that builder treats values as unique node IDs. For arbitrary linked lists, equal values do not establish intersection. The empty-vector case is also unguarded. Both limitations are explained below; the source code is preserved.

## 1. The mental leap: line up the finish, not the start

![Right-aligned views show lengths 5, 4, and 3 and a common suffix X, Y](assets/length_alignment_diagram1_suffix_distance.svg)

Let's break this down together. Three walkers start at different places, but the useful clock is **how many nodes remain before the end**. If everybody reaches the same object X, everybody has exactly the same route after X: a singly linked node has only one `next` pointer.

In the picture, X has two nodes left, counting X itself. It cannot have two nodes left in one list and four in another. That gives us a way to synchronize the walkers before checking for a meeting.

The paths have lengths 5, 4, and 3. Their heads are A0, B0, and C0. Their common suffix begins at X, whose value is 9. P, whose value is 7, belongs to the first two lists only.

1. Measure the lengths: `len = {5, 4, 3}` and `min_len = 3`.
2. Skip `len[i] - min_len` nodes: respectively 2, 1, and 0.
3. The aligned frontiers are P, P, and C0. Each has three nodes remaining.

Repeated P, X, and Y labels are repeated **views of the same allocations**, not copies. The diagram separates paths to make their remaining distances easy to compare.

## 2. The exact scan: compare, advance, then decide

![A worked scan returns X while leaving the caller's heads at P, Y, and Y](assets/length_alignment_diagram2_mutated_heads.svg)

Notice the order inside the actual loop. The other vector entries move **before** `count == N` is tested. That matters if the caller tries to use the vector afterward.

| Moment | `curr` | `lists[0]` | `lists[1]` | `lists[2]` | What happens |
|---|---|---|---|---|---|
| After alignment | P | P | P | C0 | Remaining lengths are equal |
| First comparison | P | P | P | C0 | Values 7, 7, 4 give `count = 2` |
| End of first iteration | X | P | X | X | Other entries advance; local `curr` advances |
| Second comparison | X | P | X | X | Values 9, 9, 9 give `count = 3` |
| Return | X | P | Y | Y | Other entries already advanced; return X |

`lists[0]` stays at its aligned starting point P. After alignment, only the local `curr` walks down that first path. `lists[1]` and `lists[2]` keep moving in the caller's vector. The returned pointer is correct for this example even though the caller's entries no longer identify its original heads.

`count` starts at 1 because `curr` represents the first list. The inner loop checks the other K − 1 lists. The source calls the list count `N`; this guide uses K so it is distinct from the maximum node length.

## 3. The concrete trap: two 42s are still two objects

![Distinct U and V nodes both contain 42, producing a false positive from value comparison](assets/length_alignment_diagram3_value_identity.svg)

Think of two Uber trips that both visit a checkpoint named “42.” A matching label alone does not prove they reference the same shared route object. This is a practice analogy, not a description of Uber's implementation.

Give the function two independently allocated one-node lists U and V, both with value 42. Both lengths are 1. The code finds matching values, advances `lists[1]` to null, and returns U. But U and V have different addresses: the correct intersection is null.

Why might this bug stay hidden? `GetList` keeps a `map<int, ListNode*>`. On seeing a previously encountered value, it attaches the existing node and stops processing that row. In graphs built this way, the same value really does identify the same object. That is a special input construction rule, not a general linked-list property.

The general algorithm needs pointer equality at the aligned positions. That is a discussion point for the interview; it is not silently substituted into the preserved implementation below.

## 4. Why the clock works, and what it costs

![Remaining-distance columns identify X as the first common column and expose the length-vector cost](assets/length_alignment_diagram4_invariant_flashcard.svg)

**Five-second proof:** every shared node has the same remaining suffix length in every list. Alignment puts all frontiers at remaining length m. Moving them together visits every possible shared suffix start in order, so the first common object is the earliest intersection. With value comparisons, the proof additionally depends on values uniquely identifying objects.

The length pass visits `sum(len[i])` nodes. Alignment performs `sum(len[i] - m)` advances. The scan examines at most m positions, with up to K − 1 comparisons and advances per position. Altogether this is O(KN) for N ≥ 1, including repeated visits to a suffix shared by several heads. More precisely, the outer loops contribute O(K) even for all-null heads, giving O(K(N + 1)).

`len` stores K integers, so auxiliary space is O(K). The caller's input vector is reused for moving frontiers; the algorithm does not allocate another K-pointer vector. Builder allocations, its map, and the input arrays belong to input construction, not this bound.

### Edge cases to understand before speaking

| Input | Actual behavior |
|---|---|
| K = 0 | Accesses `lists[0]` out of bounds; no empty-input guard |
| K = 1, nonempty | Returns that head after measuring its length; `count` is already 1 |
| Any null head, K > 0 | m becomes 0; other heads advance to null; returns null |
| All heads identical | Returns that object, but advances `lists[1..K-1]` once if nonnull |
| Disjoint lists | Returns null unless equal values cause a false positive |
| Cyclic list | The length traversal may never terminate; finite acyclic input is required |

With K > 0 and finite acyclic lists, aligned remaining lengths also explain why the scan can dereference the other frontiers while `curr` is nonnull: they have not run out before it. That safety argument does not repair the K = 0 access.

## 5. Thirty-second revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
|---|---|---|---|
| 1 | Right-aligned ends | Synchronize remaining distance | “I measure every length and skip each excess prefix.” |
| 2 | P, P, C0 becoming X, X, X | Walk together | “The first common aligned object starts the shared tail.” |
| 3 | Separate U and V nodes | Identity matters | “Equal values are insufficient outside this special builder.” |
| 4 | P, Y, Y at return | Caller-visible state | “This implementation consumes head entries while scanning.” |
| 5 | K length cells | Count real storage | “Worst-case O(KN) time, O(K) auxiliary space.” |

## 6. Source implementation

The following reproduces the **first function from the saved source**, including its value comparison and missing empty-vector guard. It uses the file's `ListNode` definition. It is a source excerpt, not a corrected production version.


```cpp
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    // Complete the function
    int N = lists.size();
    vector<int> len(N, 0);
    int min_len = INT_MAX;

    // Step 1: Compute length of each list and identify the shortest list length
    for(int i=0; i<N; i++){
        ListNode* curr = lists[i];

        while(curr){
            len[i] += 1;
            curr = curr->next;
        }

        min_len = min(min_len, len[i]);
    }

    // Step 2: Fast-forward longer lists so all lists have equal remaining length (min_len)
    for(int i=0; i<N; i++){
        int move_req = len[i] - min_len;

        while(move_req--){
            lists[i] = lists[i]->next;
        }
    }

    // Step 3: Advance all lists forward simultaneously and compare values/nodes
    ListNode* curr = lists[0];

    while(curr){
        int count = 1;

        // Check if all other (N - 1) lists match at the current aligned position
        for(int i=1; i<N; i++){
            if(curr->val == lists[i]->val){
                count += 1;
            }

            lists[i] = lists[i]->next;
        }

        // If all N lists agree on the current node, intersection found
        if(count == N){
            return curr;
        }

        curr = curr->next;
    }

    return nullptr;
}
```

**Source-file packaging:** `solution.cpp` currently contains two complete programs with repeated `ListNode`, entry-function, builder, and `main` definitions. It cannot compile as a single translation unit without separating or selecting those implementations. These guides document each independently and preserve the saved source.
