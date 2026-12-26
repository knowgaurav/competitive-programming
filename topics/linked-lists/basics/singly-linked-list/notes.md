---
type: support
title: Singly Linked List — Notes
parent_problem: '[[topics/linked-lists/basics/singly-linked-list/problem]]'
topic: linked_list
---

# Singly Linked List CRUD — Teacher's Visual Masterclass

[Singly Linked List](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Linear Pointer Manipulation & Sentinel Node Anchoring  
> **Difficulty**: Fundamental (Core Interview Building Block)  
> **Key Companies**: Uber, Meta, Google, Amazon, Microsoft  

---

## 👨‍🏫 A Quick Note From Your Mentor
*Welcome! Pointers can sometimes feel slippery or intimidating when you're under pressure in an interview. But here is the secret: pointer manipulation is just like rewiring lamps or holding hands in a line!*

*Once you can see the connections visually on a whiteboard, you'll never lose a node or crash a program again. Let's break down all four CRUD operations—Create, Read, Update, and Delete—together step by step using our whiteboard diagrams below.*

---

## 1. Node Anatomy & Memory Layout: Scavenger Hunts vs Lockers

![Diagram 1: Node Anatomy & Memory Layout](assets/diagram1_node_anatomy_and_crud_overview.svg)

### 💡 The Teacher's Scavenger Hunt Analogy
To really understand a Linked List, compare it to an Array:
* **An Array is like a row of school lockers side-by-side**:
  If you know locker #0 is at address `0x1000`, you know with 100% mathematical certainty that locker #3 is at `0x1000 + 3 * 4 = 0x100C`. The CPU can prefetch all lockers into its ultra-fast L1/L2 hardware cache in a single memory cycle.
* **A Linked List is like a treasure hunt with clues scattered across a city**:
  You are at Node 1 (the Park). Inside the clue box is a number (`val = 10`) and an address slip pointing to Node 2 (`next = 0x8FA0`, the Library). When you arrive at the Library, you open the next clue box pointing to Node 3 (the Coffee Shop).
  * Nodes can live **anywhere** on the heap.
  * You don't need a massive contiguous block of free memory.
  * But to reach clue #5, you **must walk through clues 1, 2, 3, and 4**—no skipping ahead!

### 🔍 The 64-bit Memory Accounting Secret
Take a look at Diagram 1:
```cpp
struct ListNode {
    int val;         // 4 Bytes
    // [4 Bytes Padding inserted by compiler for 8-byte alignment]
    ListNode* next;  // 8 Bytes on 64-bit architecture
};
```
* **Each node consumes 16 Bytes of RAM** even though it only stores 4 bytes of integer data!
* If you store 1,000,000 integers:
  * In a `std::vector<int>`: **4 MB** of compact, contiguous RAM.
  * In a `SinglyLinkedList`: **16 MB** of scattered heap blocks (4x the memory footprint!).
* **Interview Pro-Tip to Say Out Loud**: Mentioning this 16-byte memory footprint and CPU cache misses demonstrates deep engineering seniority!

---

## 2. CREATE Operations: The Step-by-Step Pointer Dance

![Diagram 2: Insertion Operations & Pointer Ordering](assets/diagram2_insert_operations.svg)

### ⚡ Operation 1: Insert at Head ($\mathcal{O}(1)$ Time)
Picture someone joining the front of a line:
1. Create the new node: `ListNode* newNode = new ListNode(val);`
2. **Hook the outgoing link first**: `newNode->next = head;`
3. **Move the entrance sign**: `head = newNode;`
* *Why it's $\mathcal{O}(1)$*: We never loop through the list. It takes 2 instructions regardless of whether the list has 5 nodes or 5 million nodes.

### ⚡ Operation 2: Insert at Tail ($\mathcal{O}(1)$ with Tail, $\mathcal{O}(N)$ without)
If you maintain a `tail` pointer:
1. `tail->next = newNode;`
2. `tail = newNode;`
* *The Guard*: If the list is empty (`head == nullptr`), both `head` and `tail` must be set to `newNode`.

### ⚡ Operation 3: Insert at Position $K$ & The Critical Ordering Rule
Imagine you are inserting a new person between Person $A$ (Node $K-1$) and Person $B$ (Node $K$):
* **Step 1 (Hook the new node to Person B first)**:
  $$\mathbf{newNode\text{->}next = curr\text{->}next}$$
* **Step 2 (Hook Person A to the new node)**:
  $$\mathbf{curr\text{->}next = newNode}$$

> [!CAUTION]
> ### 🛑 The Reversed Pointer Disaster
> If you run Step 2 first:
> `curr->next = newNode;`
> Now Person $A$ points to `newNode`. But when you try to run:
> `newNode->next = curr->next;`
> Because `curr->next` is now `newNode`, **`newNode` points to ITSELF**!
> You create an infinite loop, and your pointer to Person $B$ and the remaining 10,000 nodes in your list is lost in cyberspace forever!
> **Golden Mentor Mantra**: *"Always hook your new rope downstream before cutting the upstream bridge!"*

---

## 3. DELETE Operations & The Sentinel Dummy Node

![Diagram 3: Deletion & The Dummy Node Superpower](assets/diagram3_delete_and_dummy_node.svg)

### 🪄 The Magic of the Sentinel (Dummy) Node
Why do so many candidates fumble linked list deletions during interviews?
Because deleting the **Head** node requires changing the `head` pointer (`head = head->next`), while deleting an **Internal** node requires changing its predecessor's pointer (`prev->next = curr->next`).

**The Teacher's Trick: The Dummy Node Shield**
```cpp
ListNode dummy(0);
dummy.next = head;
ListNode* curr = &dummy;
```
* By creating a temporary dummy node sitting right in front of `head`, **the original head is now just an ordinary internal node**!
* Every node in the list now has a valid predecessor (`curr`).
* You write a single, clean `while` loop with zero special `if` statements for the head.
* When done, simply return `dummy.next`!

### 🎯 The LeetCode 237 Trick: Deleting Without Head Access
What if an interviewer says: *"I will give you a pointer to node $X$, but I will NOT give you access to `head` or `prev`. Delete node $X$ in $\mathcal{O}(1)$ time."*
* You can't reach $X$'s predecessor to rewire around $X$.
* **The Impersonator Solution**:
  1. Look at $X$'s successor ($X.\text{next}$).
  2. Copy the successor's data into $X$: `node->val = node->next->val;`
  3. Now $X$ looks exactly like its successor!
  4. Splice around the successor: `ListNode* temp = node->next; node->next = temp->next; delete temp;`
* **The Crucial Catch**: This trick **cannot** delete the tail node because `tail->next` is `nullptr` (there is no neighbor to impersonate!).

---

## 4. In-Place Reversal & Common Pointer Traps

![Diagram 4: Pointer Traps & In-Place Reversal](assets/diagram4_pointer_manipulation_traps.svg)

### 🔄 The 3-Pointer Reversal Dance (`prev`, `curr`, `nextNode`)
Reversing a linked list in $\mathcal{O}(1)$ auxiliary space is the single most tested linked list pattern in FAANG interviews.
Think of it as 4 graceful dance steps inside a loop:

```cpp
ListNode *prev = nullptr, *curr = head;
while (curr != nullptr) {
    ListNode* nextNode = curr->next; // 1. Save forward lifeline!
    curr->next = prev;              // 2. Reverse arrow backward!
    prev = curr;                    // 3. Slide prev window forward
    curr = nextNode;                // 4. Slide curr window forward
}
return prev; // prev is now the new Head!
```

### ⚠️ Two Traps That Disqualify Candidates
1. **The Nullptr Fast Dereference (`SIGSEGV`)**:
   When using Fast & Slow pointers to find the middle node or detect cycles, never write:
   `while (fast->next != nullptr)`
   In lists with an even number of nodes, `fast` steps directly onto `nullptr`. Attempting to read `fast->next` crashes your code with a Segmentation Fault!
   **Always write**: `while (fast != nullptr && fast->next != nullptr)`
2. **The C++ Heap Leak**:
   In C++, objects created with `new` are not cleaned up by a garbage collector. Whenever you bypass a node in deletion, you must save its address in a temporary pointer and call `delete temp;`.

---

## 5. 30-Second Rapid Revision Flashcard

![Diagram 5: 30-Second Interview Flashcard](assets/diagram5_crud_interview_flashcard.svg)

### ⚡ Rapid Review Table (Review on Mobile Before Your Interview!)

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | 💡 **Node Anatomy** | Clues in a scavenger hunt | *"A node holds data and a 64-bit pointer. It costs 16 bytes per node due to padding and incurs cache misses during traversal."* |
| **2** | 🛡️ **Dummy Sentinel** | Zero special-casing for Head | *"I allocate `ListNode dummy(0); dummy.next = head;` so that every node, including the head, has a non-null predecessor."* |
| **3** | 🪢 **Insertion at K** | Hook downstream first | *"Wire `newNode->next = curr->next` before `curr->next = newNode` to avoid cutting off the remainder of the list."* |
| **4** | 🗑️ **Safe Deletion** | Save, bypass, free | *"Hold `temp = curr->next`, bypass with `curr->next = temp->next`, and call `delete temp` to prevent C++ memory leaks."* |
| **5** | 🔄 **In-Place Reverse** | 3-pointer sliding window | *"Use `prev`, `curr`, `nextNode`. Save forward pointer, flip arrow backward, slide window forward. Runs in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space."* |
| **6** | 🐢 **Fast & Slow Ptr** | Middle node in 1 pass | *"Step `slow` by 1 and `fast` by 2 with `while (fast && fast->next)`. When `fast` reaches the end, `slow` is exactly at the middle."* |

---

## 6. Complete Clean Production Implementation

```cpp
#include <iostream>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class SinglyLinkedList {
private:
    ListNode* head;
    ListNode* tail;
    int length;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), length(0) {}
    ~SinglyLinkedList() { clear(); }

    // CREATE: O(1) Head Insertion
    void insertAtHead(int val) {
        ListNode* newNode = new ListNode(val);
        newNode->next = head;
        head = newNode;
        if (!tail) tail = head;
        length++;
    }

    // CREATE: O(1) Tail Insertion
    void insertAtTail(int val) {
        ListNode* newNode = new ListNode(val);
        if (!head) { head = tail = newNode; }
        else { tail->next = newNode; tail = newNode; }
        length++;
    }

    // CREATE: O(K) Insertion at Position K
    bool insertAtPosition(int index, int val) {
        if (index < 0 || index > length) return false;
        if (index == 0) { insertAtHead(val); return true; }
        if (index == length) { insertAtTail(val); return true; }

        ListNode* curr = head;
        for (int i = 0; i < index - 1; ++i) curr = curr->next;

        ListNode* newNode = new ListNode(val);
        newNode->next = curr->next; // 1. Wire downstream link FIRST
        curr->next = newNode;       // 2. Wire upstream link SECOND
        length++;
        return true;
    }

    // READ: O(N) Traversal
    void display() const {
        ListNode* curr = head;
        while (curr) {
            std::cout << curr->val << " -> ";
            curr = curr->next;
        }
        std::cout << "nullptr\n";
    }

    // READ: O(N) Middle Node via Fast & Slow Pointers
    ListNode* getMiddle() const {
        ListNode *slow = head, *fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    // UPDATE: O(N) In-Place Reversal (3-Pointer Sliding Window)
    void reverse() {
        ListNode *prev = nullptr, *curr = head;
        tail = head;
        while (curr != nullptr) {
            ListNode* nextNode = curr->next; // 1. Save forward path
            curr->next = prev;              // 2. Flip link backward
            prev = curr;                    // 3. Advance prev
            curr = nextNode;                // 4. Advance curr
        }
        head = prev;
    }

    // DELETE: O(1) Head Deletion
    bool deleteHead() {
        if (!head) return false;
        ListNode* temp = head;
        head = head->next;
        delete temp; // Free memory in C++
        length--;
        if (!head) tail = nullptr;
        return true;
    }

    // DELETE: O(N) Deletion by Value using Sentinel Dummy Node
    bool deleteByValue(int val) {
        if (!head) return false;
        ListNode dummy(0);
        dummy.next = head;
        ListNode* curr = &dummy;

        while (curr->next && curr->next->val != val) {
            curr = curr->next;
        }
        if (!curr->next) return false; // Not found

        ListNode* victim = curr->next;
        curr->next = victim->next; // Bypass
        if (victim == tail) tail = (curr == &dummy) ? nullptr : curr;
        delete victim;             // Free heap memory
        head = dummy.next;
        length--;
        return true;
    }

    void clear() {
        ListNode* curr = head;
        while (curr) {
            ListNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = tail = nullptr;
        length = 0;
    }
};
```
