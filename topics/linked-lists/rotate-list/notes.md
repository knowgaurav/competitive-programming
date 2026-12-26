---
type: support
title: Rotate List — Notes
parent_problem: '[[topics/linked-lists/rotate-list/problem]]'
topic: linked_list
---

# Rotate List — Move the Starting Line, Not the Nodes

[Rotate List](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** Linked-list pointer rewiring, temporary circular ring, modulo reduction.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are **hypothetical teaching analogies, not claims about actual deployments**.

**Contract:** `rotateList(head, K)` rotates right by a **nonnegative** `K`. The input must be a **finite, acyclic singly-linked list**. Nodes retain their addresses and values; only links and the returned head change. Negative rotations and cyclic inputs are outside this implementation's contract.

## 1. Cut and Wrap — The “Aha!” Moment

![Diagram 1: Original prefix and suffix, then the suffix wrapped to the front](assets/diagram1_cut_and_wrap.svg)

Let's break this down together. Imagine five people standing in a queue. A right rotation by two means the **last two people become the first two**, without changing the order inside either group.

- **Before:** `[1, 2, 3, 4, 5]`, `K = 2`.
- **Old prefix:** `[1, 2, 3]`.
- **Old suffix:** `[4, 5]`.
- **After:** suffix followed by prefix: **`[4, 5, 1, 2, 3]`**.

Read the diagram in that order: find the original list, locate the split after `3`, then follow the suffix as it wraps to the front. We are **not reversing** either group.

The tempting approach is to move the last node to the front repeatedly. But a singly-linked list cannot walk backward: finding the predecessor of the tail costs a scan each time. Instead, let's change the seam between the two groups **once**.

**Hypothetical Uber analogy:** A standby driver queue changes its starting position for a dispatch round. Treat each driver record as a node: preserve the records and their relative group order rather than rebuilding them. This is an intuition for rotation, not a claim that Uber uses this implementation.

> **Mental hook:** Right rotation = last `k` nodes first, remaining nodes second.

Here and below, lowercase `k` means the effective rotation, `K % len`.

## 2. Make a Ring, Choose the Seam, Then Cut

![Diagram 2: Link the old tail to the head, save the new head, and cut after the new tail](assets/diagram2_pointer_rewiring.svg)

Think of the list as a necklace with one open clasp. Close the clasp temporarily, then open it at the new starting point.

### Follow the pointer changes

1. **Guard first:** return immediately for an empty list, one node, or `K == 0`.
2. **Measure:** walk to the old tail while counting `len`. Here, `len = 5` and `tail` is node `5`.
3. **Normalize:** compute `K %= len`. If it becomes zero, return before changing any links.
4. **Close the necklace:** set `tail->next = head`. Node `5` now links to node `1`.
5. **Find the new tail:** start at the old head and take `len - K - 1` hops. Here, `5 - 2 - 1 = 2`, so stop at node `3`.
6. **Save the new beginning:** `new_head = new_tail->next`, which is node `4`.
7. **Open the necklace:** `new_tail->next = nullptr`, cutting the link from node `3` to node `4`.
8. **Return `new_head`:** traversal now produces `[4, 5, 1, 2, 3]` and terminates.

**Save before cutting.** If you cut first and then read `new_tail->next`, you read `nullptr`, not the new head.

### Pointer guards replace irrelevant DP machinery

There is **no dynamic programming and no sentinel needed**. We are not comparing scores or remembering subproblem answers. Our safety rules concern pointers:

- `!head` prevents dereferencing an empty list and avoids modulo by zero.
- `!head->next` recognizes a one-node list.
- A zero effective rotation returns **before** making a ring.
- While the ring exists, use a **bounded hop count**, not “walk until null.”
- Cut the ring before returning; callers expect an ordinary terminating list.

### Identity, not collision or deduplication

Two nodes may both contain `7`; they are still two distinct nodes. Do not merge them, skip them, or swap payloads to imitate rotation.

The helper allocates and deletes **no nodes**. Every original node appears exactly once in the result, with its original address and value. For a nonzero effective rotation, only **two `next` fields** are rewritten.

**Hypothetical Meta analogy:** A carousel could change which item is shown first while retaining each item's identity. Think “same objects, new starting position,” not “copy values into different objects.” This is a teaching analogy, not an assertion about Meta's implementation.

## 3. Traps — Expensive Repetition and the Wrong Cut

![Diagram 3: Repeated-rotation cost, a one-hop-too-far cut, and a forgotten-cut cycle](assets/diagram3_traps_and_cost.svg)

Let's slow down at the three places where a correct-looking idea can go wrong.

### Trap A: Repeat the expensive work

Moving one tail node to the front takes `O(N)` time when you must scan for its predecessor. Doing that `K` times costs **`O(KN)`**. Even after modulo reduction, repeating it `k` times can cost **`O(N²)`** in the worst case.

The ring method counts once and walks to the seam once: **`O(N)` time**, independent of the original magnitude of `K` within the integer input range.

### Trap B: Count nodes instead of hops

For `[1, 2, 3, 4, 5]`, `k = 2`:

- **Correct:** walk **2 hops** from node `1`, stop at node `3`, save node `4`, cut after `3`.
- **Incorrect:** walk **3 hops**, stop at node `4`, save node `5`, cut after `4`.
- **Wrong result:** `[5, 1, 2, 3, 4]` — a right rotation by **one**, not two.

You are already standing at index `0` before your first hop. That is why the new-tail formula includes the `-1`.

### Trap C: Forget to open the necklace

After linking the old tail to the head, the list is cyclic. Returning node `4` without cutting produces an endless repetition of the same five nodes. A printer waiting for `nullptr` never finishes.

**Temporary ring is a tool, not the output.** Always restore a null-terminated chain.

### Cost: separate the helper from the driver

- **Rotation helper:** `O(N)` time, **`O(1)` auxiliary space**. Early-return cases can be faster.
- **Input vector:** `O(N)` storage.
- **List construction:** `O(N)` time and `O(N)` node storage.
- **Printing and freeing:** `O(N)` time and `O(1)` extra space.
- **Whole demonstration program:** `O(N)` time and **`O(N)` storage**, not constant space overall.

**Hypothetical Google/Amazon analogies:** Imagine changing the lead worker in a round-robin schedule or the first tote in a warehouse sequence. Both illustrate preserving cyclic order while changing the starting point. Neither is a claim about actual company systems.

## 4. Modulo and Steps — Why Two Hops Are Enough

![Diagram 4: Twelve rotations reduce to two, followed by two hops from node 1 to node 3](assets/diagram4_modulo_and_steps.svg)

### Full turns disappear

One complete turn of five positions restores the original order. So with `K = 12` and `len = 5`:

- `12 = 2 × 5 + 2`.
- The two full turns change nothing.
- **Effective `k = 12 % 5 = 2`.**

The answer is still `[4, 5, 1, 2, 3]`. We never perform twelve separate rotations.

### Check your hop counter

The last `k` nodes must move to the front, leaving `len - k` nodes in the old prefix. Its last node has zero-based index **`len - k - 1`**.

For our example:

| Hops from old head | Current node | Original index |
| :--- | :--- | :--- |
| 0 | `1` | 0 |
| 1 | `2` | 1 |
| 2 | `3` — new tail | 2 |

Notice the distinction: **three nodes visited, two pointer hops**. The successor, node `4`, becomes the new head.

### Correctness invariant — keep the necklace order

After normalization, a nontrivial rotation has `1 <= k < len`.

1. **Ring invariant:** connecting the old tail to the old head preserves the original cyclic order and includes every original node exactly once per circuit.
2. **Walk invariant:** after `j` hops from the old head, `new_tail` is the node at original index `j`. We stop at `j = len - k - 1`.
3. **Cut invariant:** saving the successor and cutting that one link makes traversal start at index `len - k`, visit the `k`-node suffix, wrap to the old prefix, then stop at the new tail.

Therefore, the output is exactly **suffix + prefix**, contains every original node once, preserves values and identity, and is finite and acyclic.

### Boundary examples to say out loud

| Input | `K` | Result | Why |
| :--- | :--- | :--- | :--- |
| `[]` | 12 | `[]` | Empty guard; no modulo |
| `[9]` | 12 | `[9]` | Single-node guard |
| `[1, 2, 3]` | 0 | `[1, 2, 3]` | No rotation |
| `[1, 2, 3, 4, 5]` | 5 | Unchanged | Effective `k = 0` |
| `[1, 2, 3, 4, 5]` | 12 | `[4, 5, 1, 2, 3]` | Effective `k = 2` |
| `[1, 2]` | 1 | `[2, 1]` | New tail is at index 0; zero hops |
| `[1, 2, 3, 4, 5]` | 4 | `[2, 3, 4, 5, 1]` | Cut after the old head |
| `[7, 7, 8]` | 1 | `[8, 7, 7]` | Both distinct `7` nodes remain |

## 5. Interview Flashcard and Complete C++ Reference

![Diagram 5: Vertical interview summary from guards through modulo, ring, walk, cut, and complexity](assets/diagram5_interview_flashcard.svg)

Read the vertical summary from top to bottom: **guard → count → modulo → ring → walk → save → cut → return**. If you remember that sequence, the implementation follows naturally.

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :--- | :--- | :--- | :--- |
| 1 | Suffix wraps forward | Move groups, not values | “Right rotation puts the last `k` nodes first.” |
| 2 | Closed necklace | Preserve cyclic order | “I connect the old tail to the old head.” |
| 3 | Wrong seam / endless ring | Count hops and restore termination | “I stop one node before the new head and must cut the cycle.” |
| 4 | `12 % 5 = 2` | Ignore full turns | “After modulo, I walk `len - k - 1` hops from head.” |
| 5 | Save, then cut | Keep the new entry point safe | “I save the successor, cut, and return it: `O(N)` time, `O(1)` helper space.” |

**One-breath pitch:** “I guard trivial lists, count the length and locate the tail, reduce `K` modulo the length, and return if it's zero. Otherwise, I form a ring, walk to index `len - K - 1`, save its successor as the new head, and cut. This preserves node identity in linear time with constant auxiliary space.”

### Complete standalone implementation

This keeps the existing `rotateList(ListNode* head, int K)` semantics. The driver reads `n`, then `n` values, then nonnegative `K`; it builds the list, prints the result, and frees every node. Counts and values must fit `int`, and allocation must succeed.

```cpp
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int value) : val(value), next(nullptr) {}
};

// Preconditions: finite acyclic list, K >= 0, length fits int.
ListNode* rotateList(ListNode* head, int K) {
    if (!head || !head->next || K == 0) {
        return head;
    }

    ListNode* tail = head;
    int len = 1;
    while (tail->next != nullptr) {
        tail = tail->next;
        ++len;
    }

    K %= len;
    if (K == 0) {
        return head;
    }

    tail->next = head;

    int steps_to_new_tail = len - K - 1;
    ListNode* new_tail = head;
    while (steps_to_new_tail > 0) {
        new_tail = new_tail->next;
        --steps_to_new_tail;
    }

    // Keep the new entry point before removing the link to it.
    ListNode* new_head = new_tail->next;
    new_tail->next = nullptr;
    return new_head;
}

ListNode* GetList(const std::vector<int>& values) {
    if (values.empty()) {
        return nullptr;
    }

    ListNode* head = new ListNode(values[0]);
    ListNode* tail = head;
    for (std::size_t i = 1; i < values.size(); ++i) {
        tail->next = new ListNode(values[i]);
        tail = tail->next;
    }
    return head;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    std::vector<int> values(n);
    for (int& value : values) {
        if (!(std::cin >> value)) {
            return 0;
        }
    }

    int K;
    if (!(std::cin >> K) || K < 0) {
        return 0;
    }

    ListNode* head = GetList(values);
    head = rotateList(head, K);

    for (ListNode* current = head; current; current = current->next) {
        std::cout << current->val << (current->next ? " " : "");
    }
    std::cout << '\n';

    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
    return 0;
}
```

**Example input**

```text
5
1 2 3 4 5
2
```

**Output**

```text
4 5 1 2 3
```

For the same five values, changing the final input line to `12` produces the same output. No DP table, sentinel node, value copying, or extra rotation buffer is needed inside the helper.
