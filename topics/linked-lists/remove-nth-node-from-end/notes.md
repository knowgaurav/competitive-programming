---
type: support
title: Remove Nth Node From End — Notes
parent_problem: '[[topics/linked-lists/remove-nth-node-from-end/problem]]'
topic: linked_list
---

# Remove Nth Node From End — Keep a Rope Between Two Pointers

[Remove Nth Node From End](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** Fast/slow two pointers with a fixed gap, dummy sentinel node, in-place pointer unlinking.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are **hypothetical teaching analogies, not claims about actual deployments**.

**Contract:** `removeNthFromEnd(head, N)` removes the `N`-th node counted from the **end** (`N = 1` is the tail). The input is a finite, acyclic singly-linked list. If `N` is non-positive or larger than the list length, the list is returned unchanged (this implementation's choice). Here and below, `L` is the list length.

## 1. The Rope Trick — The "Aha!" Moment

![Diagram 1: Core Mental Leap](assets/diagram1_rope_trick.svg)

Let's break this down together. A singly-linked list only walks **forward**, and nobody tells us how long it is. "The 2nd node from the end" sounds like it needs the length first, so most people count the list, then walk again. That works (two passes), but there's a neater trick.

Think of it this way: picture two friends joined by a rope that is exactly `N + 1` steps long.

1. **Fast** friend sprints ahead until the rope is taut (`N + 1 = 3` hops).
2. Both friends now walk at the same speed. The rope never changes length.
3. The moment **fast** falls off the end (`nullptr`), **slow** is standing exactly **one node before the victim**.

Notice what happened: we never measured the list. The rope measured it for us.

Why one node *before* the victim? Because in a singly-linked list, you delete a node by rewiring its **predecessor**: `slow->next = slow->next->next`.

**Hypothetical Uber analogy:** Imagine a rolling window over the last `N` trips in a driver's trip stream. You can't rewind the stream, but a trailing pointer that stays a fixed distance behind the leading pointer always knows "what was `N` ago". This is an intuition for the gap, not a claim about Uber internals.

> **Mental hook:** Fast leads by `N + 1`. When fast hits `null`, slow is one step before the victim.

## 2. Pointer Trace — Step by Step

![Diagram 2: Pointer Trace](assets/diagram2_pointer_trace.svg)

Let's walk the exact example from the diagram: `[1, 2, 3, 4, 5]`, `N = 2`. Remove node `4`.

| Step | `slow` | `fast` | What changed |
| :--- | :--- | :--- | :--- |
| 0. Start | `D` | `D` | Both start on the dummy node |
| 1. Head start | `D` | node `3` | Fast hops `N + 1 = 3` times |
| 2. Tick 1 | node `1` | node `4` | Both step once |
| 3. Tick 2 | node `2` | node `5` | Both step once |
| 4. Tick 3 | node `3` | `null` | Fast fell off: **stop** |
| 5. Unlink | node `3` | `null` | `3->next = 5`, free node `4` |

Final list: **`1 → 2 → 3 → 5`**.

### The unlink, line by line

```cpp
ListNode* node_to_delete = slow->next;      // node 4
slow->next = node_to_delete->next;          // 3 now points to 5
delete node_to_delete;                      // give the heap memory back
```

Save the victim **before** rewiring. Once `slow->next` changes, you've lost your handle on it and the node leaks.

**Hypothetical Meta analogy:** Think of removing one story card from a feed chain. You don't rebuild the feed; you just let the card before it point to the card after it. This is a teaching analogy, not a claim about Meta's implementation.

## 3. The Dummy Shield — Deleting the Head

![Diagram 3: Why the Dummy Sentinel](assets/diagram3_dummy_sentinel.svg)

Here's the sneaky case. Take `[1, 2]` with `N = 2`. The victim is the **head**. To delete it we need a node *before* it, and there isn't one.

**Without a sentinel**, you'd write a special `if` for "we're deleting the head". Every special case is another place for a null-pointer bug.

**With a dummy node** `D` placed in front of the head, every real node, including the first, has a predecessor:

- `slow` and `fast` both start on `D`.
- Fast hops 3 times: `D → 1 → 2 → null`. It falls off immediately.
- Slow is still on `D`, so `slow->next = 1` is the victim.
- `D->next = 2`. Return **`dummy->next`**, which is `2`.

**Always return `dummy->next`, never the old `head`.** If the head was deleted, the old `head` pointer is dangling.

And yes, free the dummy before returning. It lives on the heap in this implementation.

> **Think of it this way:** The dummy is a permanent seat in front of the queue, so the first person in line never needs special handling.

## 4. Traps — Off-by-One and Oversized N

![Diagram 4: Gap Trap and Ruler Proof](assets/diagram4_gap_trap_and_ruler.svg)

Let's slow down at the places where a correct-looking idea breaks.

### Trap A: Gap of `N` instead of `N + 1`

With a gap of just `N = 2`, fast ends at `null` and slow lands **on** node `4`, the victim itself. We have no back pointer, so we can't reach node `3` to rewire it. One extra hop of head start fixes everything.

### The 5-second ruler proof

Number the nodes with the dummy as index `0`, the real nodes as `1 … L`, and `null` as index `L + 1`.

- Gap is always `N + 1`: `fast − slow = N + 1`.
- Loop ends when fast is at `null`: `fast = L + 1`.
- So `slow = (L + 1) − (N + 1) = L − N`.
- The victim is at index `L − N + 1`, which is the `N`-th from the end. ✓

Check: `L = 5`, `N = 2` gives `slow = 3`, the node before victim `4`.

### Trap B: `N` larger than the list

For `[1, 2, 3]` with `N = 5`, fast reaches `null` on hop 4. Hop 5 would dereference `nullptr`. The guard inside the sprint loop catches this:

```cpp
for (int i = 0; i <= N; i++) {
    if (!fast) { /* N > L: free dummy, return original head */ }
    fast = fast->next;
}
```

Remember to **free the dummy on that early-return path** too, or you leak it.

### Boundary examples to say out loud

| Input | `N` | Result | Why |
| :--- | :--- | :--- | :--- |
| `[]` | 1 | `[]` | `!head` guard |
| `[1]` | 1 | `[]` | Head is the victim; dummy handles it |
| `[1, 2]` | 2 | `[2]` | Remove head with `N = L` |
| `[1, 2]` | 1 | `[1]` | Remove tail |
| `[1, 2, 3, 4, 5]` | 2 | `[1, 2, 3, 5]` | The main example |
| `[1, 2, 3]` | 5 | `[1, 2, 3]` | `N > L`, unchanged |
| `[1, 2, 3]` | 0 | `[1, 2, 3]` | `N <= 0` guard |

### Complexity

- **One-pass two-pointer:** `O(L)` time, `O(1)` extra space. Fast touches each node once; slow trails behind.
- **Two-pass baseline:** also `O(L)` time and `O(1)` space (about `2L` steps). The one-pass version has the same big-O but is more elegant and works on streams you can only traverse once.

## 5. Interview Flashcard and Clean Implementation

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :--- | :--- | :--- | :--- |
| 1 | Two friends on a rope | Fixed gap measures distance from the end | "I send fast `N + 1` ahead, then move both together." |
| 2 | Fast falls off the end | Slow lands on the predecessor | "When fast is `null`, slow is right before the node to delete." |
| 3 | Dummy seat in front | Head needs no special case | "A dummy node gives every node, including head, a predecessor." |
| 4 | Gap `N` vs `N + 1` | Avoid landing on the victim | "A gap of `N` leaves slow on the victim with no way back." |
| 5 | Guard inside the sprint | Safe for oversized `N` | "If fast hits `null` during the sprint, `N > L`: return unchanged." |
| 6 | Save, rewire, free | No leaks, no dangling head | "Unlink, delete the victim, free the dummy, return `dummy->next`: `O(L)` time, `O(1)` space." |

**One-breath pitch:** "I create a dummy node before the head and start two pointers there. I advance fast `N + 1` steps, bailing out if it falls off early. Then I move both until fast is null, which leaves slow on the node before the target. I unlink and free the target and return `dummy->next`. One pass, constant space, and deleting the head needs no special case."

### Complete clean implementation

```cpp
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// One pass, O(L) time, O(1) auxiliary space.
// Invariant: fast - slow == N + 1, so when fast == nullptr,
// slow is the node immediately BEFORE the one to delete.
ListNode* removeNthFromEnd(ListNode* head, int N) {
    if (!head || N <= 0) return head;

    // Dummy gives the head a predecessor, so no special case is needed.
    ListNode* dummy = new ListNode(0, head);
    ListNode* fast = dummy;
    ListNode* slow = dummy;

    // Build the rope: fast gets an N + 1 head start.
    for (int i = 0; i <= N; i++) {
        if (!fast) {
            // N is larger than the list: nothing to remove.
            ListNode* actual_head = dummy->next;
            delete dummy;
            return actual_head;
        }
        fast = fast->next;
    }

    // Slide the rope until fast falls off the end.
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }

    // slow is standing right before the victim: unlink and free it.
    ListNode* node_to_delete = slow->next;
    slow->next = node_to_delete->next;
    delete node_to_delete;

    // The head may have changed, so always return dummy->next.
    ListNode* new_head = dummy->next;
    delete dummy;
    return new_head;
}

ListNode* GetList(const vector<int>& num) {
    if (num.empty()) return nullptr;
    ListNode* head = new ListNode(num[0]);
    ListNode* cur = head;
    for (size_t i = 1; i < num.size(); i++) {
        cur->next = new ListNode(num[i]);
        cur = cur->next;
    }
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> num(n);
    for (int i = 0; i < n; i++) cin >> num[i];

    int N;
    if (!(cin >> N)) return 0;

    ListNode* head = removeNthFromEnd(GetList(num), N);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "\n";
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
1 2 3 5
```
