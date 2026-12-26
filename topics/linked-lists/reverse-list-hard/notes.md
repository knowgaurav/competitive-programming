---
type: support
title: Reverse List Hard — Notes
parent_problem: '[[topics/linked-lists/reverse-list-hard/problem]]'
topic: linked_list
---

# Reverse Nodes in k-Group: Visual Notes

[Reverse List Hard](problem.md) · [Study home](../../../Study_Home.md)

| | |
| :--- | :--- |
| **Problem** | Reverse Nodes in k-Group (LeetCode 25) |
| **Difficulty** | Hard |
| **Core Pattern** | Linked-list pointer surgery: dummy sentinel, lookahead, in-place sublist reversal |
| **Target Companies** | Uber, Meta, Google, Amazon |
| **Complexity** | Time `O(N)`, Space `O(1)` |

---

## 1. The Core Mental Leap: Four Landmarks Around Every Block

![Diagram 1: Core Mental Leap](assets/diagram1_four_pointer_box.svg)

### 🧑‍🏫 The Teacher's Intuition

Let's break this down together. Reversing a whole linked list is easy. Reversing *a chunk in the middle* is where people panic, because now the chunk has neighbours on both sides, and you must not lose either of them.

Think of it this way: you are a carpenter replacing a section of a fence. Before you unbolt anything, you mark four spots:

- 🔵 **`prevGroup`**: the post just *before* the section. It needs a new neighbour afterwards.
- 🟢 **`groupStart`**: the first plank. After the flip it becomes the *last* plank.
- 🟠 **`kthNode`**: the K-th plank. After the flip it becomes the *first* plank.
- 🟣 **`nextGroup`**: the post just *after* the section. The new last plank must connect to it.

Once those four landmarks are marked, nothing can get lost.

#### The one-line trick at the bottom of the diagram

Normally, when you reverse a list you start with `prev = nullptr`. That leaves the new tail dangling in the air, and you must remember to write `tail->next = nextGroup` yourself.

Notice what happens if we start with `prev = nextGroup` instead? The very first node we flip is the old start, and it gets pointed at `prev`... which is already `nextGroup`. The tail is linked **for free**. One less line, one less bug.

---

## 2. State Transitions: Flipping One Block, Frame by Frame

![Diagram 2: Flip Frames](assets/diagram2_flip_frames.svg)

### 🧑‍🏫 The Step-by-Step Breakdown

Follow the orange arrow down the diagram. It is the one link that changed in that frame.

| Frame | What happens | Pointers after |
| :--- | :--- | :--- |
| **0. Setup** | `curr` starts on node 1. `prev` is seeded with `nextGroup` (node 4). | `curr = 1`, `prev = 4` |
| **1. Flip node 1** | `1->next = prev`, so node 1 now points at 4. | `prev = 1`, `curr = 2` |
| **2. Flip node 2** | `2->next = prev`, so node 2 points back at 1. | `prev = 2`, `curr = 3` |
| **3. Flip node 3** | `3->next = prev`, so node 3 points back at 2. `curr` is now 4, which equals `nextGroup`, so the loop stops. | `prev = 3`, `curr = 4` |
| **4. Splice** | `prevGroup->next = kthNode` hooks `dummy` to node 3. Then `prevGroup` jumps to the old start (node 1). | result `3 → 2 → 1 → 4` |

Every flip is the same three-beat move:

```cpp
ListNode* temp = curr->next;  // 1. save the road ahead
curr->next = prev;            // 2. flip the arrow
prev = curr; curr = temp;     // 3. step forward
```

#### 🔗 The "Don't Lose Your Neighbour" Rule

Step 1 of that move, saving `temp`, is the whole game. If you flip first and save later, you have cut the only road to the rest of the list. Think of it as: *"always grab the next rung before you let go of the current one."*

#### 🏁 The Sentinel Shield (`dummy`)

Why the `dummy` node? Because the very first block has no `prevGroup` in front of it. Without `dummy`, you need a special `if (first block)` branch to decide what the new head is. With `dummy`, the first block is treated exactly like every other block, and `dummy.next` is always the answer at the end.

---

## 3. Why Naive Approaches Break

![Diagram 3: Why Naive Fails](assets/diagram3_naive_traps.svg)

### 🧑‍🏫 Side-by-Side: Blind vs Look-Ahead

**Trap 1: reversing before you know the block is full.**

Look at the red panel. Our list is `[1, 2, 3, 4, 5]` with `K = 3`.

1. The first block `[1,2,3]` is full. We flip it. Great.
2. Now only `[4, 5]` remain. A blind algorithm starts flipping anyway, and *only then* discovers it ran out of nodes.
3. LeetCode 25 says leftovers must stay as they were, so we have to flip `4, 5` **back**. Nodes 4 and 5 were written twice, and if anything crashes in the middle, the list is left half-corrupted.

The green panel fixes this with one habit: **look before you leap**. Walk K hops from `prevGroup` first. If you fall off the end (`null`), stop. Nothing was ever touched, so there is nothing to undo.

> 🚗 **Uber story:** a convoy of trucks arrives in platoons of K. If the last platoon is short, dispatch must leave it in its original order. You would not rearrange the trucks and then rearrange them back. You count first.

**Trap 2: moving `prevGroup` to the wrong node.**

This one is sneaky, so the bottom half of the diagram shows it with real numbers (`[1..6]`, `K = 3`).

- ❌ `prevGroup = kthNode` moves to the new **head** (node 3). The next splice writes `3->next = 6`, and nodes `2` and `1` are cut off. Output: `3 6 5 4`. Two nodes vanished.
- ✅ `prevGroup = newGroupTail` moves to the old start (node 1), which is now the **tail** of the finished block. The next splice writes `1->next = 6`. Output: `3 2 1 6 5 4`. Nothing lost.

A good memory hook: **`prevGroup` always points at the end of the finished work**, never the front.

---

## 4. The Budget: Two Passes, Zero Waste

![Diagram 4: Two Pass Budget](assets/diagram4_two_pass_budget.svg)

### 🧑‍🏫 The 5-Second Cost Proof

Read the diagram top to bottom with `[1..8]` and `K = 3`:

- **Pass 1 (blue):** the lookahead walks K hops to confirm the block is full.
- **Pass 2 (orange):** the flip loop touches the same K nodes once.
- **Leftover (red):** the lookahead hits `null` and the algorithm stops. The flip never runs on `7, 8`.

So every node is touched at most **twice**, once per pass. That is `2N` hops, which is `O(N)`. No hidden nested loop: the inner loops always walk *different* stretches of the list.

For space, count the variables: `dummy`, `prevGroup`, `kthNode`, `curr`, `nextGroup`. Five pointers, no recursion, no buffer. That is `O(1)`.

#### ⚖️ Recursion, for comparison

A recursive version (`reverseKGroup(nextGroup, k)`) is shorter to write, but it stacks `N / K` frames. With `N = 10⁵` and `K = 2` that is 50,000 frames, which is a stack-overflow risk. The iterative version has no such risk.

---

## 5. Rapid Revision Flashcard

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| 1 | 🔵 `dummy` in front of the head | A sentinel removes the "first block" special case. | *"I anchor the list with a dummy node so every block, including the first, is spliced the same way."* |
| 2 | 🟣 Walk K hops, `null` means stop | Look before you leap, so you never need to undo. | *"I verify K nodes exist before mutating. That guarantees each node is flipped at most once."* |
| 3 | 🟠 `prev = nextGroup` | Seeding `prev` links the new tail for free. | *"I seed prev with nextGroup, so the old start automatically points at the next block."* |
| 4 | 🟢 `prevGroup` jumps to the old start | `prevGroup` always marks the end of finished work. | *"After splicing, I advance prevGroup to the old group start, which is now the block's tail."* |
| 5 | 🗣️ "Keep or reverse the leftover?" | Clarify the contract before typing. | *"Standard LC 25 keeps a short tail as-is. I'll confirm that, then handle K ≤ 1 and N < K as no-ops."* |
| 6 | ⏱️ `2N` hops, 5 pointers | Two passes over disjoint stretches. | *"O(N) time because each node is touched at most twice, O(1) space with five pointers."* |

---

## 6. Complete Clean Production Implementation

```cpp
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// LeetCode 25: leftover nodes (fewer than k) stay untouched.
// Time O(N), Space O(1).
ListNode* reverseKGroup(ListNode* head, int k) {
    // Guard: nothing to reverse for empty list or k <= 1
    if (!head || k <= 1) return head;

    // Sentinel so the first block is spliced like every other block
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prevGroup = &dummy;

    while (true) {
        // Pass 1: look ahead k hops. Falling off the list means a short tail.
        ListNode* kthNode = prevGroup;
        for (int i = 0; i < k && kthNode != nullptr; i++) {
            kthNode = kthNode->next;
        }
        if (kthNode == nullptr) break;  // leftover < k: leave it alone

        // Cache the landmarks BEFORE we start rewiring
        ListNode* nextGroup = kthNode->next;
        ListNode* curr = prevGroup->next;  // groupStart
        ListNode* prev = nextGroup;        // seed: the new tail links forward for free

        // Pass 2: flip every arrow inside the block
        while (curr != nextGroup) {
            ListNode* temp = curr->next;  // save the road ahead
            curr->next = prev;            // flip the arrow
            prev = curr;                  // step forward
            curr = temp;
        }

        // Splice: old start is now the tail, kthNode is now the head
        ListNode* newGroupTail = prevGroup->next;
        prevGroup->next = kthNode;   // previous work links to the new head
        prevGroup = newGroupTail;    // advance to the END of finished work
    }

    return dummy.next;
}
```

> 💡 `solution.cpp` also contains `reverseKGroupReverseRemainder`, the variant that reverses the short tail as well (`[1,2,3,4,5]`, `K = 3` gives `[3,2,1,5,4]`). It is what `main()` calls to match the original platform's expected output.
