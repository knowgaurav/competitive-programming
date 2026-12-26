---
type: support
title: Add Two Numbers — Notes
parent_problem: '[[topics/linked-lists/add-two-numbers/problem]]'
topic: linked_list
---

# Add Two Numbers — Grade-School Addition on a Linked List

[Add Two Numbers](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium (LeetCode 2) · **Pattern:** Simultaneous list traversal, carry propagation, dummy sentinel head.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are **hypothetical teaching analogies, not claims about actual deployments**.

**Contract:** `l1` and `l2` are non-empty singly-linked lists. Each node holds one digit `0–9`, stored in **reverse order** (head = ones digit). Return their sum in the same reversed format. Here `N` and `M` are the two list lengths.

## 1. The Reversed-Digits Trick — The "Aha!" Moment

![Diagram 1: Core Mental Leap](assets/diagram1_reverse_order_trick.svg)

Let's break this down together. When you add `342 + 465` on paper, where do you start? At the **right**: ones, then tens, then hundreds. But a singly-linked list only walks **forward** from the head, so a normal "most significant digit first" list would force you to start at the wrong end.

Here's the gift hidden in the problem statement: the digits are stored **backwards**. So the head is the ones digit, and walking the list *is* walking the columns of grade-school addition.

Think of it this way: picture two conveyor belts carrying digits toward you, ones digit first. You stand at the end, adding whatever arrives, and tossing a little "carry" token onto the next column.

- `2 + 5 = 7` → write `7`, carry `0`
- `4 + 6 = 10` → write `0`, carry `1`
- `3 + 4 + 1 = 8` → write `8`, carry `0`

The answer is `7 → 0 → 8`, which reads backwards as `807`. ✓

**Hypothetical Uber analogy:** Imagine summing two very large trip-fare ledgers stored as digit streams. You never need the full value in a register; you only need *one column at a time* plus a carry. This is an intuition for streaming arithmetic, not a claim about Uber internals.

> **Mental hook:** Head = ones digit. Walk both lists together, carry the overflow forward.

## 2. Tracing the Carry — Ticks, States, and the Last Surprise

![Diagram 2: Carry Trace for 99 + 1](assets/diagram2_carry_trace.svg)

Let's walk the sneaky example `99 + 1`, stored as `9→9` and `1`. The answer should be `100`, stored `0→0→1`.

| Tick | `l1` | `l2` | carry in | `sum` | write | carry out |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `9` | `1` | 0 | `9 + 1 + 0 = 10` | `0` | 1 |
| 2 | `9` | `null` | 1 | `9 + 0 + 1 = 10` | `0` | 1 |
| 3 | `null` | `null` | 1 | `0 + 0 + 1 = 1` | `1` | 0 |

### The step-by-step breakdown

Every tick does the same three things:

1. `sum = carry`, then add `l1->val` if `l1` exists, and `l2->val` if `l2` exists.
2. Write `sum % 10` into a new node.
3. Pass `sum / 10` forward as the next carry.

### The "missing list" rule

At tick 2, `l2` has run out. It doesn't stop the game; it just contributes **zero**. The shorter list is a friend who left early, and the longer one keeps counting.

### The lingering-carry rule

Notice what happened at tick 3? **Both lists are already `null`**, and yet there's still work to do. The carry `1` has nowhere to go except into a brand-new node. That is why the loop condition must be:

```cpp
while (l1 != nullptr || l2 != nullptr || carry != 0)
```

If you wrote `while (l1 || l2)`, you'd return `0→0`, which reads as `0` instead of `100`.

**Hypothetical Meta analogy:** Think of two engagement counters being merged shard by shard. When the last shard has been read but a spill-over remains, it still has to be written out as a new top-level bucket. This is a teaching analogy, not a claim about Meta's implementation.

## 3. Why the Naive Approaches Fail

![Diagram 3: Why Not Convert to Integers](assets/diagram3_why_naive_fails.svg)

### Trap A: "Just turn each list into a number"

It's tempting: parse `l1`, parse `l2`, add with `+`, rebuild a list. But the constraints allow **up to 100 digits**, while a `long long` holds only about **19**. Anything longer overflows *silently* and gives you a plausible-looking wrong answer. The whole point of the problem is to do arithmetic **without** ever holding the full number.

Digit-by-digit addition only ever holds numbers up to `19` (see Section 4), so it can never overflow.

### Trap B: Three loops plus an `if`

A common first draft (it's the "segmented" version in `solution.cpp`) is:

1. `while (n1 && n2)` — both lists alive
2. `while (n1)` — drain what's left of `n1`
3. `while (n2)` — drain what's left of `n2`
4. `if (carry)` — append the final carry

This is **correct**, but the same "sum, carry, new node" body is copy-pasted three times. Four places to make an off-by-one or forget a carry.

The unified loop collapses all four cases into one:

```cpp
while (l1 || l2 || carry) {
    int sum = carry;
    if (l1) { sum += l1->val; l1 = l1->next; }
    if (l2) { sum += l2->val; l2 = l2->next; }
    carry = sum / 10;
    curr->next = new ListNode(sum % 10);
    curr = curr->next;
}
```

> **Think of it this way:** Instead of writing four special cases, you teach one machine to treat "missing digit" as `0`.

## 4. Safety Nets — Bounded Carry and the Dummy Head

![Diagram 4: Carry Invariant and Dummy Node](assets/diagram4_carry_invariant_and_dummy.svg)

### The 5-second proof that the carry is 0 or 1

The biggest possible tick has two digits `9` and `9` plus an incoming carry of `1`:

- `9 + 9 + 1 = 19`
- `19 / 10 = 1` (carry) and `19 % 10 = 9` (digit)

So `sum ∈ [0, 19]`, which means `carry ∈ {0, 1}` by induction: the first carry is `0`, and if the incoming carry is at most `1`, the outgoing carry is at most `1`. The carry never snowballs, and `int` is always more than enough.

### Why a dummy node?

Building a list normally needs a special case for the first node: "if there's no head yet, make this node the head". That's an extra branch in the loop.

A **dummy node** is a permanent seat in front of the answer:

- `curr` starts on the dummy.
- Every real node, including the first, is appended with the same line: `curr->next = new ListNode(...)`.
- At the end, the real answer starts at **`dummy.next`**.

In `solution.cpp` the dummy is declared as a local variable (`ListNode dummy(0);`), so it lives on the stack and needs no `delete`. If you heap-allocate it (like Approach 2 does with `new ListNode()`), remember to free it before returning.

**Always return `dummy.next`, never `&dummy`.** Returning the address of a stack variable is a dangling-pointer bug, and the dummy's `0` is not part of the answer anyway.

## 5. Interview Flashcard and Clean Implementation

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :--- | :--- | :--- | :--- |
| 1 | Conveyor belts, ones digit first | Reversed order matches grade-school addition | "Head is the ones digit, so I walk both lists in lockstep." |
| 2 | `sum % 10` / `sum / 10` | Split each column into digit + carry | "I write `sum % 10` and carry `sum / 10` to the next node." |
| 3 | Orange tick 3 box | Carry can outlive both lists | "`99 + 1` needs a node built from the carry alone." |
| 4 | Bar `0–9` / `10–19` | Carry is always 0 or 1 | "Worst case is `9 + 9 + 1 = 19`, so the carry never grows." |
| 5 | Purple dummy seat | No special case for the first node | "A dummy head lets me append uniformly; I return `dummy.next`." |
| 6 | One loop vs four blocks | Treat a missing digit as zero | "`while (l1 || l2 || carry)` covers equal, unequal, and carry-only cases." |

**One-breath pitch:** "I keep a dummy head and a carry. Each iteration I add the carry plus the digit from each list that still exists, append `sum % 10`, and set `carry = sum / 10`. I loop while either list or the carry is non-empty, so unequal lengths and a final carry are handled with no special cases. It's one pass: `O(max(N, M))` time, and the result list is the only extra space."

### Edge cases to say out loud

| `l1` | `l2` | Result | Why |
| :--- | :--- | :--- | :--- |
| `[0]` | `[0]` | `[0]` | Both zero; one node, no carry |
| `[5]` | `[5]` | `[0, 1]` | Carry-only node after both lists end |
| `[9, 9]` | `[1]` | `[0, 0, 1]` | Carry ripples through the longer list |
| `[2, 4, 3]` | `[5, 6, 4]` | `[7, 0, 8]` | The main example (`342 + 465 = 807`) |
| `[9, 9, 9, 9, 9, 9, 9]` | `[9, 9, 9, 9]` | `[8, 9, 9, 9, 0, 0, 0, 1]` | Unequal lengths plus final carry |

### Complexity

- **Time:** `O(max(N, M))`. Each node of each list is visited once, plus at most one extra iteration for the final carry.
- **Space:** `O(max(N, M))` for the output list (`max(N, M) + 1` nodes in the worst case). Auxiliary space beyond the output is `O(1)`.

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

// One pass, O(max(N, M)) time.
// Invariant: carry is always 0 or 1, because sum <= 9 + 9 + 1 = 19.
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);          // stack sentinel: no special case for the first node
    ListNode* curr = &dummy;
    int carry = 0;

    // Keep going while ANY of the three can still contribute.
    while (l1 != nullptr || l2 != nullptr || carry != 0) {
        int sum = carry;

        // A missing digit simply contributes 0.
        if (l1 != nullptr) {
            sum += l1->val;
            l1 = l1->next;
        }
        if (l2 != nullptr) {
            sum += l2->val;
            l2 = l2->next;
        }

        carry = sum / 10;                   // the part that spills to the next column
        curr->next = new ListNode(sum % 10); // the digit that stays in this column
        curr = curr->next;
    }

    return dummy.next; // real head; never return &dummy
}

// Builds a list from a normal (most-significant-first) digit string,
// storing digits in REVERSE order as the problem requires.
ListNode* GetList(const string& num) {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    for (int i = (int)num.length() - 1; i >= 0; i--) {
        ListNode* node = new ListNode(num[i] - '0');
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string num1, num2;
    if (!(cin >> num1 >> num2)) return 0;

    ListNode* sum = addTwoNumbers(GetList(num1), GetList(num2));

    // Collect digits (ones first) while freeing the result list.
    string ans;
    while (sum) {
        ans += to_string(sum->val);
        ListNode* temp = sum;
        sum = sum->next;
        delete temp;
    }

    reverse(ans.begin(), ans.end()); // back to normal reading order
    cout << ans << "\n";
    return 0;
}
```

**Example input**

```text
342 465
```

**Output**

```text
807
```

> **Housekeeping note:** `main` frees only the result list. The two input lists built by `GetList` are not freed in this snippet; that's fine for a one-shot program, but in a long-running service you'd release them too.
