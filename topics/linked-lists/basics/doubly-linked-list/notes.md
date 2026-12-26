---
type: support
title: Doubly Linked List — Notes
parent_problem: '[[topics/linked-lists/basics/doubly-linked-list/problem]]'
topic: linked_list
---

# Doubly Linked List CRUD — Teacher's Visual Masterclass

[Doubly Linked List](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Bidirectional Pointer Manipulation, Two-Sentinel Anchoring & LRU Primitives  
> **Difficulty**: Fundamental (Core Big Tech System & Interview Foundation)  
> **Key Companies**: Uber, Meta, Google, Amazon, Microsoft, Apple  

---

## 👨‍🏫 A Quick Note From Your Mentor

*Welcome! If you've already worked with Singly Linked Lists, you know how frustrating it is when you're standing on a node and you need to look back at who brought you here—and you can't! You feel like a traveler on a one-way bridge.*

*A Doubly Linked List changes all of that. By giving every node a `prev` pointer alongside its `next` pointer, we turn that one-way street into a two-way highway. You can drive forward, reverse, splice in a new exit, or delete a toll booth in strict $\mathcal{O}(1)$ time.*

*Let's break down the anatomy, memory layout, the 4-step insertion dance, true $\mathcal{O}(1)$ deletion, in-place reversal, and the two-sentinel LRU cache architecture together using our whiteboard diagrams below.*

---

## 1. Node Anatomy & 64-Bit Memory Model: The 24-Byte Slot

![Diagram 1: Node Anatomy & 64-Bit Hardware Memory Model](assets/diagram1_node_anatomy_and_memory_layout.svg)

### 💡 The Teacher's Walkie-Talkie Analogy
In a Singly Linked List, each person only knows the phone number of the person standing behind them in line. If the person at the front shouts, *"Who is right in front of me?"*, nobody knows!

In a **Doubly Linked List**, every person holds two walkie-talkies:
* One tuned to their successor (`next`).
* One tuned to their predecessor (`prev`).

This dual connection gives you total freedom to step forward or backward at will. But walkie-talkies aren't free!

### 🔍 The 64-Bit Memory Accounting Lesson
Take a close look at Level 1 of Diagram 1. Why does a single node take **24 Bytes of RAM**?
```cpp
struct Node {
    Node* prev;      // 8 Bytes (64-bit pointer)
    int val;          // 4 Bytes (integer payload)
    // [4 Bytes Padding inserted by compiler for 8-byte alignment]
    Node* next;      // 8 Bytes (64-bit pointer)
};
```

1. **64-Bit Pointers**: On any modern 64-bit system, a memory address is 8 bytes. With two pointers (`prev` and `next`), that's already $8 + 8 = 16$ bytes.
2. **Data Alignment**: The integer `val` is 4 bytes. To ensure the subsequent 8-byte pointer `next` sits on an address divisible by 8, the compiler automatically inserts **4 bytes of dead padding**.
3. **The 6x RAM Overhead**:
   * Storing 1,000,000 integers in a `std::vector<int>` takes **4 MB** of contiguous RAM.
   * Storing 1,000,000 integers in a `DoublyLinkedList` takes **24 MB** of scattered heap memory—a 6x footprint!

> [!TIP]
> **What to Say Out Loud in an Interview**:  
> *"Doubly Linked Lists are not for bulk number-crunching where cache locality matters. We choose them in systems like LRU Caches, Web Browser back/forward stacks, and OS task schedulers because we require strict $\mathcal{O}(1)$ node removal and insertion without array-resizing latency spikes."*

---

## 2. CREATE Operations: The Golden 4-Step Splicing Dance

![Diagram 2: Insertion Operations & 4-Step Pointer Rewiring](assets/diagram2_insert_operations.svg)

### ⚡ Operation 1: Insert at Head ($\mathcal{O}(1)$ Time)
Picture a new person stepping to the very front of the line:
1. `Node* newNode = new Node(val);`
2. Connect `newNode->next = head;`
3. If the list wasn't empty, tell the old head who is in front of it: `head->prev = newNode;`
4. Move the head signpost: `head = newNode;`
5. If the list was previously empty, `tail` also points to `newNode`.

### ⚡ Operation 2: Insert at Tail ($\mathcal{O}(1)$ Time)
Picture someone joining the back of the queue:
1. `Node* newNode = new Node(val);`
2. Connect `tail->next = newNode;`
3. Hook backward: `newNode->prev = tail;`
4. Move the tail signpost: `tail = newNode;`

### ⚡ Operation 3: Splicing at Position $K$ & The 4-Pointer Invariant
Imagine you are introducing `newNode` between **Node A** (at index $K-1$) and **Node B** (at index $K$). You have 4 pointer links to wire:

```text
Step 1 (Outward Next): newNode->next = curr;         // newNode hooks to B
Step 2 (Outward Prev): newNode->prev = curr->prev;   // newNode hooks to A
Step 3 (Inward Next) : curr->prev->next = newNode;   // A hooks forward to newNode
Step 4 (Inward Prev) : curr->prev = newNode;         // B hooks backward to newNode
```

> [!CAUTION]
> ### 🛑 The Inward Wiring Trap
> Look at Level 3 of Diagram 2. Notice why Step 3 **MUST** precede Step 4:
> If you execute `curr->prev = newNode` first, you have just severed your only link to Node A!
> When you try to write `curr->prev->next = newNode`, `curr->prev` is now `newNode`, so you execute `newNode->next = newNode`!
> **Result**: `newNode` points to itself in an infinite circular loop, and Node A is stranded in memory!
> **Mentor Mantra**: *"Always hook both outward ropes from the new climber before cutting the bridge between the old climbers!"*

---

## 3. DELETE Operations & The Two-Sentinel Superpower

![Diagram 3: Deletion Operations & The Two-Sentinel Pattern](assets/diagram3_delete_operations_and_two_sentinels.svg)

### 🪄 True $\mathcal{O}(1)$ Deletion vs The Singly Linked List Dilemma
Why is deleting a node in a Doubly Linked List so celebrated in Big Tech interviews?
* **In a Singly Linked List**: If you are given a pointer `target`, you cannot reach its predecessor without walking all the way from `head` ($\mathcal{O}(N)$). The famous LeetCode 237 hack tries to copy `target->next->val` into `target`, but that **completely fails if `target` is the tail**!
* **In a Doubly Linked List**: `target->prev` is right there at your fingertips! You can bypass `target` cleanly in 2 instructions:
  ```cpp
  target->prev->next = target->next;
  target->next->prev = target->prev;
  delete target;
  ```
  It works universally on internal nodes and tail nodes alike with zero data copying.

### ⚡ Tail Deletion Speed Clash: $\mathcal{O}(N)$ vs $\mathcal{O}(1)$
* In SLL: `deleteTail()` is an $\mathcal{O}(N)$ nightmare because even with a `tail` pointer, you must find the $(N-1)$-th node to set its `next = nullptr`.
* In DLL: `tail = tail->prev; tail->next = nullptr; delete oldTail;` takes **3 CPU instructions ($\mathcal{O}(1)$)**!

### 🏰 The Two-Sentinel (Dummy Head $\leftrightarrow$ Dummy Tail) Architecture
Look at Level 3 of Diagram 3. In production systems like **Google Chromium's LRU cache**, we allocate two permanent sentinels:
```cpp
dummyHead = new Node(-1);
dummyTail = new Node(-1);
dummyHead->next = dummyTail;
dummyTail->prev = dummyHead;
```
* **The Magic**: Every real data node sits securely between `dummyHead` and `dummyTail`.
* Whether the cache has 0 nodes, 1 node, or 10,000 nodes, **every data node has a non-null predecessor and a non-null successor**.
* You never write `if (head == nullptr)` or `if (curr->next == nullptr)` again!

---

## 4. In-Place Reversal & The 3 Critical Pointer Traps

![Diagram 4: In-Place Reversal & Pointer Traps](assets/diagram4_in_place_reversal_and_pointer_traps.svg)

### 🔄 The Elegant 180-Degree Coordinate Flip
To reverse a Singly Linked List, you need three separate pointers (`prev`, `curr`, `next`) to keep from dropping the chain.  
In a Doubly Linked List, it is much more intuitive: **visit every node and swap its `prev` and `next` pointers**!

```cpp
Node* curr = head;
Node* temp = nullptr;

while (curr != nullptr) {
    // 1. Swap prev and next for curr
    temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;

    // 2. Advance to the next node in the ORIGINAL list
    // (Since we just swapped pointers, the original next is now curr->prev!)
    curr = curr->prev;
}

// 3. Swap list head and tail anchors
std::swap(head, tail);
```

### 🛑 The 3 Fatal Traps to Avoid
1. **The Advance Trap (`curr = curr->next`)**:  
   Since you just swapped `next` and `prev`, writing `curr = curr->next` actually steps *backward* into the node you just visited, freezing your code in an infinite while loop! You must advance via `curr = curr->prev`.
2. **Forgetting to Swap Head and Tail**:  
   If all node links are reversed but you forget `std::swap(head, tail);`, the caller's `head` pointer still points to the old head (now the tail), causing immediate premature list termination.
3. **Dangling Prev at the New Head**:  
   Ensure that the new head's `prev` pointer is strictly `nullptr`. If your old tail had an uninitialized or non-null `next`, your new head now points to garbage memory!

---

## 5. Rapid Revision Flashcard (Visual Summary + Table)

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_crud_interview_flashcard.svg)

### ⚡ 30-Second Rapid Interview Revision Table

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :---: | :--- | :--- | :--- |
| **1** | **The 24-Byte Slot** | 64-bit word alignment & pointer tax | *"Each node costs 24 bytes (8B prev + 4B val + 4B pad + 8B next)—6x more RAM than a vector. We trade cache locality for strict $\mathcal{O}(1)$ pointer operations."* |
| **2** | **Bidirectional Traversal** | Divide-and-conquer index search | *"When accessing index $K$, if $K < \frac{N}{2}$ step forward from `head`; else step backward from `tail`. Halves traversal hops to $\mathcal{O}(\min(K, N-K))$."* |
| **3** | **True $\mathcal{O}(1)$ Node Delete** | Direct predecessor link availability | *"Because every node holds `node->prev`, we unlink and delete in 2 pointer stores without an $\mathcal{O}(N)$ crawl and without LC 237 value-copy hacks that fail on tails."* |
| **4** | **The 4-Step Splicing Invariant** | Outward links before inward links | *"When inserting between A and B, wire `newNode->next = B` and `newNode->prev = A` first. Rewire `A->next` and `B->prev` second to prevent circular self-loops."* |
| **5** | **The Two-Sentinel LRU Shield** | Permanent dummy head & dummy tail | *"Anchoring the list between `dummyHead` and `dummyTail` guarantees non-null neighbors for all data nodes, eliminating 100% of null checks in LRU caches."* |

---

## 6. Complete Clean Production Implementation

Here is the complete C++ implementation with bidirectional optimization, in-place reversal, and the two-sentinel LRU primitives:

```cpp
#include <iostream>
#include <stdexcept>

struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int x) : val(x), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
    int length;

    // Bidirectional helper: Halves average traversal hops!
    Node* getNodeAt(int index) const {
        if (index < 0 || index >= length) return nullptr;
        if (index < length / 2) {
            Node* curr = head;
            for (int i = 0; i < index; ++i) curr = curr->next;
            return curr;
        } else {
            Node* curr = tail;
            for (int i = length - 1; i > index; --i) curr = curr->prev;
            return curr;
        }
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    ~DoublyLinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

    // CREATE: Insert at Head - O(1)
    void insertAtHead(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        length++;
    }

    // CREATE: Insert at Tail - O(1)
    void insertAtTail(int val) {
        Node* newNode = new Node(val);
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        length++;
    }

    // CREATE: Insert at Pos K - O(min(K, N-K))
    bool insertAtPosition(int index, int val) {
        if (index < 0 || index > length) return false;
        if (index == 0) { insertAtHead(val); return true; }
        if (index == length) { insertAtTail(val); return true; }

        Node* curr = getNodeAt(index);
        Node* newNode = new Node(val);

        // The Golden 4-Step Splicing Order:
        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;

        length++;
        return true;
    }

    // UPDATE: In-Place Reversal - O(N) Time, O(1) Space
    void reverse() {
        if (!head || !head->next) return;
        Node* curr = head;
        Node* temp = nullptr;

        while (curr != nullptr) {
            temp = curr->prev;
            curr->prev = curr->next;
            curr->next = temp;
            curr = curr->prev; // Advance via old next!
        }
        std::swap(head, tail);
    }

    // DELETE: Delete Head - O(1)
    bool deleteHead() {
        if (!head) return false;
        Node* toDelete = head;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete toDelete;
        length--;
        return true;
    }

    // DELETE: Delete Tail - Strict O(1)!
    bool deleteTail() {
        if (!tail) return false;
        Node* toDelete = tail;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete toDelete;
        length--;
        return true;
    }

    // DELETE: True O(1) Node Deletion given pointer
    void deleteNode(Node* target) {
        if (!target) return;
        if (target == head) { deleteHead(); return; }
        if (target == tail) { deleteTail(); return; }

        target->prev->next = target->next;
        target->next->prev = target->prev;
        delete target;
        length--;
    }
};
```
