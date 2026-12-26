---
type: support
title: Middle of Linked List — Notes
parent_problem: '[[topics/linked-lists/middle-of-linked-list/problem]]'
topic: linked_list
---

# Middle of the Linked List — Let the Faster Runner Measure

[Middle of Linked List](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Easy · **Pattern:** Fast and slow pointers · **Goal:** O(n) time, O(1) auxiliary space.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are hypothetical teaching examples.

**Contract:** Return the middle **node pointer** of a finite, acyclic singly linked list. For an even number of nodes, return the **second middle**. The function also handles an empty list by returning `nullptr`. Links must remain stable during traversal.

## 1. The Aha! Moment: Two Speeds, One Answer

![Diagram 1: A pointer moving twice as fast measures the distance for the slower pointer](assets/diagram1_two_speeds.svg)

Let's start with the obvious solution: count all n nodes, then walk `n / 2` links from the head. That works! It takes O(n) time and O(1) extra space. Its inconvenience is needing a second traversal from the head.

Now picture two friends starting at the same node. On every tick, one walks **one link** and the other walks **two links**. By the time the faster friend runs out of pairs of links, the slower friend has made half as many moves.

The faster pointer becomes our measuring stick. We never need to store the list length.

> **Remember:** “Fast measures the whole list while slow travels to its middle.”

The exact answer is the node at **zero-based index `floor(n / 2)`**. For five nodes, that is index 2, the third node. For six nodes, that is index 3, the fourth node.

**What does “one pass” mean here?** Neither pointer restarts at the head. Both move forward through an existing linked list. This still requires access to retained nodes; it is not an algorithm for a destructive stream that discards earlier items. Two pointers also do not guarantee a particular speedup over counting twice—both approaches take O(n) time.

## 2. Tick by Tick: Move Them Together

![Diagram 2: Four snapshots of slow and fast on a six-node list](assets/diagram2_pointer_ticks.svg)

Both pointers begin at `head`. Each completed iteration performs these updates:

```cpp
slow = slow->next;
fast = fast->next->next;
```

For values `[1, 2, 3, 4, 5, 6]`, read each row as the state **after** that many iterations:

| Completed iterations | `slow` value | `fast` location | Next guard result |
| :---: | :---: | :--- | :--- |
| 0 | 1 | Node holding 1 | Both `fast` and its next exist; continue. |
| 1 | 2 | Node holding 3 | Continue. |
| 2 | 3 | Node holding 5 | Its next is node 6; continue. |
| 3 | **4** | `nullptr` | Stop and return `slow`. |

Notice the final move: fast reads node 6's `next`, which is null. **Reading a valid node's null link is safe. Dereferencing a null pointer is not.**

The function returns the actual node holding 4. The sample program prints `mid->val`, but an interview platform may display the returned suffix `[4, 5, 6]`. Those are two ways of presenting the same returned node.

## 3. The Two Traps: Which Middle, and Which Guard?

![Diagram 3: First versus second middle and the left-to-right null guard](assets/diagram3_middle_and_guard.svg)

### Trap A: “Middle” is ambiguous when n is even

For `[1, 2, 3, 4]`, nodes 2 and 3 are both central. This problem chooses **node 3**.

Starting both pointers at `head` with the usual guard returns the second middle. A first-middle variant starts fast one node ahead:

```cpp
if (!head) return nullptr;
ListNode* slow = head;
ListNode* fast = head->next;
while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
}
return slow;
```

Use that variant only when the contract asks for the first middle. On odd lists, both versions return the same middle.

### Trap B: Check the pointer before its link

The safe guard is:

```cpp
while (fast && fast->next)
```

C++ evaluates built-in `&&` from left to right and short-circuits. If fast is null, it never evaluates `fast->next`. If fast's next is null, the loop body never runs.

| Incorrect choice | Small counterexample | What breaks? |
| :--- | :--- | :--- |
| `fast->next && fast` | `[1, 2]` | After one iteration, fast is null. The next guard dereferences it. |
| `while (fast)` | `[1]` | The body accesses the `next` of a null `fast->next`. |
| `while (fast && fast->next && fast->next->next)` | `[1, 2]` | No iteration occurs; it returns the first middle, node 1. |
| Advancing both pointers by one | `[1, 2, 3]` | Slow reaches the tail instead of the middle. |

There is no greedy scoring or DP sentinel here. The relevant safety rule is the null guard; the relevant correctness choice is which middle to return.

### A story to make it stick

Imagine an Uber interview exercise with a completed ride's retained GPS samples stored as a linked chain. One cursor skips two samples per tick while another advances one. When the fast cursor reaches the end, slow identifies the sample in the middle **by sample count**. Uneven timestamps mean this may differ from the sample halfway through the ride's duration.

Likewise, in a hypothetical Meta exercise, an unindexed chain of stored events can use this pattern to select its middle event by position. Event values and timestamps do not influence pointer movement.

## 4. The Step Invariant: Why It Always Works

![Diagram 4: Zero-based index rulers show the odd and even stopping cases](assets/diagram4_index_invariant.svg)

Let's check the runners' step counters. Number nodes from index 0. Treat null after the tail as **conceptual index n**; we never dereference it.

After t complete iterations:

- `slow` is at index **t**.
- `fast` is at index **2t**, or at null when `2t = n`.

This starts true at t = 0. Each iteration adds 1 and 2 respectively, so it stays true.

| Length | Completed iterations at exit | Why fast stops | Slow's answer |
| :--- | :--- | :--- | :--- |
| Odd: `n = 2m + 1` | m | Fast is the tail at index `2m`; its next is null. | Index m, the unique middle. |
| Even: `n = 2m` | m | Fast is null at conceptual index `2m`. | Index m, the second middle. |
| Empty: `n = 0` | 0 | Fast starts null. | `nullptr`. |

In every case, slow returns index `floor(n / 2)` when a node exists. The loop executes **exactly `floor(n / 2)` iterations**, so its time is O(n). Only two pointer variables are needed: O(1) auxiliary space. No array, recursion stack, memoization, or node allocation is needed by `middleNode`.

## 5. Rapid Revision Flashcard

![Diagram 5: Start, guard, movement, return, and boundary examples](assets/diagram5_interview_flashcard.svg)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :---: | :--- | :--- | :--- |
| 1 | Two runners | Speed ratio measures distance. | “I start slow and fast at the head.” |
| 2 | Safe gate | Protect both dereferences. | “While fast and its next exist, I can safely move fast twice.” |
| 3 | Tick snapshots | Move one link versus two. | “Each iteration moves slow once and fast twice.” |
| 4 | Odd/even rulers | Index determines the answer. | “After t iterations their indices are t and 2t, so slow finishes at floor(n/2).” |
| 5 | Green return node | Return identity, with constant storage. | “That gives the second middle for even lengths in O(n) time and O(1) extra space.” |

**Say these edge cases out loud:**

| Input values | Returned node | Why |
| :--- | :--- | :--- |
| Empty list | `nullptr` | Guard fails immediately. |
| `[7]` | The only node, holding 7 | Fast has no next. |
| `[7, 9]` | Second node, holding 9 | One iteration puts fast at null. |
| `[1, 2, 3, 4, 5]` | Third node, holding 3 | Fast stops on the tail. |
| `[1, 2, 3, 4, 5, 6]` | Fourth node, holding 4 | Fast stops at null. |
| `[8, 8, 8, 8]` | **Third node**, holding 8 | Equal values do not change node positions. |

**Quick follow-ups:**

- **First middle?** Guard an empty head, then initialize `fast = head->next`.
- **Split the list?** Track `prev` behind slow, detach `prev->next`, and use slow as the right head. Define odd-length balance and handle sizes 0 and 1 separately.
- **Cycle in the input?** This loop has no terminal end and does not finish. Clarify the acyclic precondition; use cycle detection if cycles must be rejected.
- **Median value?** This finds the middle by position. It gives a median-by-rank node only if values are sorted; an even-length statistical median may require both central values.

## 6. Complete Clean Implementation

This standalone program uses the same algorithm as [solution.cpp](solution.cpp). The list builder and cleanup belong to the driver; the middle-finding function uses no allocations and does not modify links.

```cpp
#include <iostream>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int value) : val(value), next(nullptr) {}
};

ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // Short-circuit in this order: first the node, then its next link.
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;        // One hop per tick.
        fast = fast->next->next;  // Two hops; landing on null is safe.
    }

    // Also returns nullptr for an empty list.
    return slow;
}

void destroyList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n) || n < 0) return 1;

    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int value;
        if (!(std::cin >> value)) {
            destroyList(head);
            return 1;
        }
        ListNode* node = new ListNode(value);
        if (tail != nullptr) tail->next = node;
        else head = node;
        tail = node;
    }

    if (ListNode* middle = middleNode(head)) {
        std::cout << middle->val << '\n';
    }
    destroyList(head);
}
```

**Driver costs:** Building and retaining n nodes uses O(n) memory. This is separate from the algorithm's O(1) auxiliary space. The program prints no value for an empty list.
