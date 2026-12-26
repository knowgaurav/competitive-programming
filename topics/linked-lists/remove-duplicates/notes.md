---
type: support
title: Remove Duplicates — Notes
parent_problem: '[[topics/linked-lists/remove-duplicates/problem]]'
topic: linked_list
---

# Remove Duplicates from Sorted List: Snip the Neighbor, Keep the Anchor

[Remove Duplicates](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Easy (LeetCode 83) · **Pattern:** Single-pointer lookahead on a sorted singly-linked list, conditional pointer advancement.

**Interview practice:** Uber, Meta, Google, Amazon. The company stories below are **hypothetical teaching analogies, not claims about real deployments**.

**Contract:** `deleteDuplicates(head)` receives a **sorted, finite, acyclic** singly-linked list and returns the same `head` with every value appearing exactly once. Nodes are unlinked in place, never copied or rebuilt.

---

## 1. The "Aha!" Moment: Duplicates Are Neighbors

![Diagram 1: Core Mental Leap](assets/diagram1_snip_the_neighbor.svg)

Let's break this down together. The list is **sorted**, so equal values can't hide in different corners of the list. They stand shoulder to shoulder, like people in a queue sorted by height.

That one fact removes the need for a hash set. We never have to *remember* what we've seen. We only have to look at the **next** person in line.

Think of it this way: `curr` is a bouncer holding a spot in the queue (the **anchor**). Each turn he looks at the person right behind him:

- **Same value?** Politely remove that person. The anchor doesn't move, because the *next* person behind might be a twin too.
- **Different value?** That's a new face. Step forward and make *them* the anchor.

> **Mental hook:** *Equal moves the LINK. Different moves the POINTER.*

**Hypothetical Uber analogy:** A driver app streams GPS pings. While the car sits at a red light, consecutive pings carry the same coordinate. Because the stream is chronological, those repeats are adjacent, so one pass that collapses neighbors is enough.

---

## 2. Step-by-Step Pointer Trace

![Diagram 2: Pointer Trace on 1, 1, 2, 3, 3](assets/diagram2_pointer_trace.svg)

Follow the five rows from top to bottom. Each row is one trip through the `while` loop.

| Step | `curr` | `curr->next` | Test | Action |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `1` | `1` | equal | **snip** `next`, `curr` stays |
| 2 | `1` | `2` | different | **advance** `curr` |
| 3 | `2` | `3` | different | **advance** `curr` |
| 4 | `3` | `3` | equal | **snip** `next`, `curr` stays |
| 5 | `3` | `null` | loop ends | return `head` |

### The snip, in three lines

```cpp
ListNode* dup = curr->next;   // 1. remember the victim
curr->next = dup->next;       // 2. bypass it (the link moves)
delete dup;                   // 3. free it (C++ owns its memory)
```

Order matters. Rewire first, then delete. If you delete first, `dup->next` is read from freed memory.

### The identity rule (our "you can't eat the same cherry twice")

Two nodes holding `1` are **two different objects**. We keep the first one and remove the others. We never copy values around to fake a deletion.

**Hypothetical Meta analogy:** In a notification feed, five rapid "likes" on the same story arrive back to back. You keep one notification card and discard the repeats. You don't rebuild the card.

### Why there's no "sentinel guard" here

(The top half of Diagram 4 in section 4 shows this visually.)

In *Remove Nth Node* and *Rotate List* we reached for a dummy node. Not here, and the reason is one sentence:

> **The first occurrence of every value always survives, so `head` can never be deleted.**

We only ever delete `curr->next`, never `curr`. The very first node is always an anchor, so its identity is stable and `return head` is always correct.

In the follow-up **LeetCode 82** ("remove *all* nodes whose value repeats"), even the head can disappear. That is when you add `dummy` and return `dummy->next`.

---

## 3. Why the "Obvious" Version Fails: The Premature Advance

![Diagram 3: Why advancing on a duplicate fails](assets/diagram3_traps_premature_advance.svg)

Here is the bug almost everyone writes the first time:

```cpp
if (curr->val == curr->next->val) {
    curr->next = curr->next->next;
    curr = curr->next;          // WRONG: steps forward right after a snip
}
```

Run it on `[1, 1, 1, 2]` and watch the left panel:

1. `curr` sits on the first `1`, sees a twin, and snips it. So far so good.
2. Then it **steps forward** onto the next `1`. But nobody ever compared the first `1` with *that* one.
3. Output: **`[1, 1, 2]`**. A duplicate survived.

Notice what happened. The streak of equal values has length 3, but we only checked 2 of the pairs. The anchor must **stay parked until the streak is drained**. The right panel shows the fix: snip, snip, *then* compare against `2`, and only then advance.

### Two more silent traps

- **Null dereference:** `curr->next->val` crashes when `curr->next` is `nullptr`. The loop condition `while (curr && curr->next)` is the guard.
- **Leak:** `curr->next = curr->next->next` *unlinks* the node but doesn't free it. In C++ you must `delete` it.

**Hypothetical Amazon analogy:** An RFID scanner fires four times as one tote passes underneath. If your cleanup logic skips ahead after removing the first repeat, the third and fourth scans are never checked.

---

## 4. No Dummy Node, and the Step Budget

![Diagram 4: Why no dummy node, and the step budget](assets/diagram4_no_dummy_and_step_budget.svg)

The top row contrasts the two problems. In LC 83 (left) the green head survives, so `return head` is safe. In LC 82 (right) every `1` is removed, so the head changes and the `dummy` node is mandatory.

The bottom bar is the cost story. On `[1, 1, 2, 3, 3]` the whole run was five steps: snip, advance, advance, snip, exit.

### The 5-second proof

Every loop iteration does exactly one of two things:

- **Snip:** one node leaves the list. This can happen at most `N - 1` times.
- **Advance:** `curr` moves past one node. This can happen at most `N - 1` times.

So the total is at most `2N`, which is **O(N) time**. The only extra variables are `curr` and `dup`, so **O(1) auxiliary space**.

### Edge cases to say out loud

| Input | Result | Why |
| :--- | :--- | :--- |
| `[]` | `[]` | Guard returns `nullptr`; no dereference |
| `[7]` | `[7]` | One node cannot have a duplicate |
| `[1, 1, 1, 1, 1]` | `[1]` | Anchor stays parked and snips until `next` is `nullptr` |
| `[1, 2, 3, 4, 5]` | unchanged | Every test is "different", so `curr` only advances |
| `[1, 2, 3, 3, 3]` | `[1, 2, 3]` | Duplicates at the tail; loop ends cleanly when `next` becomes `nullptr` |

### Nested-skip variant (same complexity)

```cpp
while (curr) {
    ListNode* nxt = curr->next;
    while (nxt && nxt->val == curr->val) {   // drain the whole streak at once
        curr->next = nxt->next;
        delete nxt;
        nxt = curr->next;
    }
    curr = curr->next;
}
```

The inner loop drains a whole streak, then the outer loop moves on. It is still O(N) overall because each node is deleted or visited once. The single-loop version is shorter and easier to get right under pressure, so lead with it.

---

## 5. Rapid Revision Flashcard

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

Read the left timeline top to bottom: **guard → park → peek → snip or step → return**.

### 30-Second Rapid Revision Table

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :--- | :--- | :--- | :--- |
| 1 | Red neighbor beside a blue anchor | Sorted means duplicates touch | "Because it's sorted, equal values are adjacent, so I only compare `curr` with `curr->next`." |
| 2 | `curr` parked while nodes disappear | Move the link, not the pointer | "On a match I rewire `curr->next` and keep `curr` where it is, since a longer streak may follow." |
| 3 | `[1,1,1,2]` giving `[1,1,2]` | Premature advance bug | "Advancing right after a snip skips the comparison with the next twin." |
| 4 | Head with a green outline | First occurrence survives | "I never delete `curr` itself, so `head` is stable and no dummy node is needed." |
| 5 | Snip / advance budget bar | At most `2N` steps | "Each step removes a node or moves past one: `O(N)` time, `O(1)` extra space." |

**One-breath pitch:** "The list is sorted, so duplicates are adjacent. I keep one pointer `curr`. While `curr->next` exists, if its value equals `curr`'s, I unlink and delete it and stay put. Otherwise I advance. The head is never removed, so no dummy node is needed. It runs in linear time with constant extra space."

### Round-2 curveballs (short answers)

- **Unsorted list?** Use an `unordered_set` for O(N) time and O(N) space. Or sort first, which costs O(N log N). Or use a runner for O(N²) time and O(1) space.
- **LeetCode 82 (drop every repeated value)?** Add a `dummy`, keep a `prev` pointer, and skip the whole streak. Only advance `prev` when no duplicate was found.
- **Keep at most K copies?** Track a `count` per streak. Snip only when `count > K`.

---

## 6. Complete Clean Implementation

```cpp
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int x) : val(x), next(nullptr) {}
};

// Precondition: head is a sorted, finite, acyclic list.
ListNode* deleteDuplicates(ListNode* head) {
    // Guard: empty or single-node lists cannot contain duplicates.
    if (!head || !head->next) return head;

    ListNode* curr = head;  // the anchor; it is never deleted

    // Stop when there is no neighbor left to compare.
    while (curr && curr->next) {
        if (curr->val == curr->next->val) {
            // Duplicate neighbor: bypass it, free it, and DO NOT advance.
            ListNode* dup = curr->next;
            curr->next = dup->next;
            delete dup;
        } else {
            // New value: the neighbor becomes the next anchor.
            curr = curr->next;
        }
    }

    // head is the first occurrence of its value, so it is still valid.
    return head;
}

ListNode* GetList(const std::vector<int>& values) {
    if (values.empty()) return nullptr;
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
    if (!(std::cin >> n) || n < 0) return 0;

    std::vector<int> values(n);
    for (int& v : values) {
        if (!(std::cin >> v)) return 0;
    }

    ListNode* head = deleteDuplicates(GetList(values));

    for (ListNode* p = head; p; p = p->next) {
        std::cout << p->val << (p->next ? " " : "");
    }
    std::cout << '\n';

    // Free what remains.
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
1 1 2 3 3
```

**Output**

```text
1 2 3
```

The values in the input must already be sorted in non-decreasing order. That is the problem's contract, and the algorithm relies on it.
