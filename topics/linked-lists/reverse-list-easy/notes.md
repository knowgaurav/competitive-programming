---
type: support
title: Reverse List Easy — Notes
parent_problem: '[[topics/linked-lists/reverse-list-easy/problem]]'
topic: linked_list
---

# Reverse Linked List: Visual Notes (LeetCode 206)

[Reverse List Easy](problem.md) · [Study home](../../../Study_Home.md)

| | |
| :--- | :--- |
| **Difficulty** | Easy (but asked as a warm-up in almost every pointer-manipulation round) |
| **Core Pattern** | In-place pointer reversal, Three-Pointer iteration (`prev`, `curr`, `next_node`) |
| **Cousins** | Reverse Linked List II (92), Reverse Nodes in k-Group (25), Palindrome Linked List (234) |
| **Target Companies** | Uber, Meta, Google, Amazon |

> Don't skip this one because it's "easy". Reversal is the **building block** for harder problems. If your hands can do it without thinking, the hard ones get much shorter.

---

## 1. The Core Mental Leap (The "Aha!" Moment)

![Diagram 1: Core Mental Leap](assets/diagram1_flip_arrows.svg)

### The Teacher's Intuition

Let's break this down together.

Your first instinct might be: *"I need to rebuild the list backwards."* Maybe copy values into an array, reverse the array, and write them back. That works, but look at the picture again.

**The nodes never move.** Node `1` is still at the same memory address. Node `4` is still at the same address. The only thing that changes is **which way each arrow points**.

Think of it this way: picture a one-way street with 4 stops. To reverse the street you don't rebuild the stops. You walk down the street and **turn each one-way sign around**, one at a time.

So the whole problem becomes: *"Walk the list once and flip every `next` pointer."*

There's one catch. When you flip the sign at stop `1`, you've just thrown away the only record of how to get to stop `2`. That's why we need helpers:

- `prev` is the **head of the part you've already flipped** (it starts as `nullptr`, because the new tail must point at nothing).
- `curr` is **the node you're standing on**.
- `next_node` is **the road you wrote down before you turned the sign around**.

---

## 2. The Loop Trace: State After Every Iteration

![Diagram 2: Loop Trace](assets/diagram2_loop_trace.svg)

### The Step-by-Step Breakdown

Read each row as a snapshot taken at the end of one loop pass:

1. **Start**: `prev = null`, `curr = 1`. Nothing is flipped. Every arrow still points right.
2. **Iter 1**: We flip `1.next` from `2` to `null`. Node `1` turns green because it now lives in the **reversed part**. `prev` hops onto `1` and `curr` hops onto `2`.
3. **Iter 2**: We flip `2.next` to point at `1`. The green chain grows.
4. **Iter 3**: We flip `3.next` to point at `2`. `curr` falls off the end (`null`), so the loop stops.
5. **Return `prev`**. It sits on node `3`, the old tail, which is the new head.

### The "Two Separate Lists" Invariant

Look at the red **cut** marks. After every iteration, the world is split in two:

- **Green list (reversed)**: starts at `prev`.
- **Blue list (not yet touched)**: starts at `curr`.

That's the whole invariant. Each iteration takes one node from the front of the blue list and **sticks it on the front of the green list**. It's like dealing cards onto a pile: the first card you dealt ends up on the bottom, and the last one ends up on top. That's reversal.

### The Four Moves, in Order

```cpp
ListNode* next_node = curr->next; // 1. write down the road
curr->next = prev;                // 2. turn the sign around
prev = curr;                      // 3. green pile grows
curr = next_node;                 // 4. walk down the saved road
```

### The "Save the Road" Rule (our version of a guard shield)

Move 1 must come before move 2. Always.

Think of it like writing the address of the next house on your hand **before** you tear up the map. If you tear the map first (`curr->next = prev`), you're standing in the dark with no idea where `2` and `3` live. They are still in memory, but **nothing points to them**.

---

## 3. Why Naive Approaches Fail: The Three Classic Traps

![Diagram 3: Three Traps](assets/diagram3_three_traps.svg)

### Side-by-Side Comparison

Here are the three bugs interviewers see most often. Notice how each one comes from **forgetting what a pointer assignment destroys**.

**Trap 1: Lost the road.**
Writing `curr->next = prev; curr = curr->next;` looks innocent. But after the first line, `curr->next` *is* `prev`. So `curr` walks **backward**, and nodes `2 → 3` are orphaned. In the picture they're red because nothing can reach them anymore.

**Trap 2: Wrong return.**
The loop only stops when `curr == nullptr`. So returning `curr` hands back an empty list. The answer is in `prev`. A good way to remember it: *`curr` is the cursor, `prev` is the answer.*

**Trap 3: Recursive 2-cycle.**
In the recursive version, `head->next->next = head` makes node `3` point back at `2`. But `2` still points forward at `3`. Now they point at each other and printing the list never ends. You must follow it with `head->next = nullptr`.

### Real-World Storylines

- **Uber**: A freight driver's route is a linked list of waypoints. If dispatch "reverses" the route by mistake with Trap 2, the return trip has **zero stops**.
- **Meta**: Messenger flips a chat chunk for reverse-chronological scroll. Trap 1 would silently **drop half the messages**.
- **Amazon**: Reversing a delivery manifest with Trap 3 would send the van around in circles forever.

---

## 4. The Recursive View and the Space Trade-off

![Diagram 4: Recursive Unwind](assets/diagram4_recursive_unwind.svg)

### How to Think About Recursion Here

Think of it this way: you're a manager and you say, *"I'll trust my team lead to reverse everything after me."*

- `reverseListRecursive(head->next)` reverses the rest and hands you back the **new head** (the old tail).
- Your only job is to attach yourself **to the end** of that reversed chain.

The end of the reversed chain is `head->next`, because that node used to be right after you and is now the last one. So you do two things:

1. `head->next->next = head;` makes your old neighbor point back at you.
2. `head->next = nullptr;` cuts your own forward link (this kills the temporary 2-cycle shown in red).

### The 5-Second Space Proof

Why is the iterative version `O(1)` and the recursive one `O(N)`?

- **Iterative**: three pointer variables, no matter how long the list is.
- **Recursive**: one stack frame per node, all alive at the same time at the bottom of the recursion. That's `N` frames.

At `N = 10⁵` this is the difference between "runs fine" and "stack overflow". That's why, in production code, **iterative is the default** and recursion is for when the interviewer asks.

> Common trap: *"I didn't allocate any nodes, so recursion is O(1) space."* No. The call stack is memory too.

---

## 5. Rapid Revision Flashcard

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| 1 | Diagram 1: arrows flipping | Nodes never move; only the `next` direction changes. | *"I don't rebuild the list. I walk it once and flip each pointer in place."* |
| 2 | Diagram 2: green pile and blue pile | Reversed part (`prev`) and untouched part (`curr`) are always two separate lists. | *"Each pass moves the front node of the untouched list onto the front of the reversed list."* |
| 3 | Diagram 2: the four moves | Save, flip, move `prev`, move `curr`, in that order. | *"I cache `next_node` first, otherwise I lose the rest of the list."* |
| 4 | Diagram 3: orphaned `2 → 3` | Flipping before saving orphans the tail. | *"Overwriting `curr->next` without caching it is the classic bug."* |
| 5 | Diagram 3: `return curr` → `nullptr` | The loop ends when `curr` is null, so the answer is `prev`. | *"I return `prev`, since `curr` is null by then."* |
| 6 | Diagram 4: temporary 2-cycle | After `head->next->next = head`, I must null `head->next`. | *"Without the second line, nodes 1 and 2 would point at each other."* |
| 7 | Diagram 4: stack of frames | Recursion costs `O(N)` stack space. | *"Iterative is O(1) space; recursive is O(N) and can overflow near 10⁵ nodes."* |
| 8 | Edge cases | Empty, 1 node, 2 nodes, huge N. | *"Null returns null, one node returns itself, and I prefer iteration for large inputs."* |

---

## 6. Complete Clean Production Implementation

### Iterative (the one to write first)

```cpp
// O(N) time, O(1) extra space.
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;   // head of the reversed part (starts empty)
    ListNode* curr = head;      // head of the untouched part

    while (curr != nullptr) {
        ListNode* next_node = curr->next; // 1. save the road BEFORE cutting it
        curr->next = prev;                // 2. flip the arrow backward
        prev = curr;                      // 3. reversed part grows by one node
        curr = next_node;                 // 4. step into the untouched part
    }

    // curr is null here, so prev sits on the old tail = new head.
    // Empty list: loop never runs, prev is nullptr, which is correct.
    return prev;
}
```

### Recursive (when the interviewer asks)

```cpp
// O(N) time, O(N) call-stack space.
ListNode* reverseListRecursive(ListNode* head) {
    // Empty list or single node: already reversed.
    // The !head->next check also protects head->next->next below.
    if (!head || !head->next) {
        return head;
    }

    // Trust the recursion: the rest is reversed, and new_head is the old tail.
    ListNode* new_head = reverseListRecursive(head->next);

    head->next->next = head; // old neighbor now points back at me
    head->next = nullptr;    // cut my forward link so no 2-cycle forms

    return new_head;         // the same new head bubbles up unchanged
}
```

### Quick Self-Test Before the Interview

- Can I write the four moves **in order** without looking?
- Can I say **why** the order matters (cache before cut)?
- Can I explain **why** I return `prev` and not `curr`?
- Can I explain **why** recursion is `O(N)` space?

If yes to all four, this problem is yours.
