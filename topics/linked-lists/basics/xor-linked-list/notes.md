---
type: support
title: XOR Linked List — Notes
parent_problem: '[[topics/linked-lists/basics/xor-linked-list/problem]]'
topic: linked_list
---

# XOR Linked List — Carry One Neighbor, Recover the Other

[XOR Linked List](problem.md) · [Study home](../../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** bitwise XOR cancellation + a two-node traversal cursor

**Interview practice:** Uber, Meta, Google, Amazon

**Target:** bidirectional traversal with one encoded link word per node · O(n) traversal · O(1) auxiliary state

Let's break this down together. A normal doubly linked list gives each node two directions: `prev` and `next`. An XOR linked list stores a combination of those directions. To decode it, we bring one neighbor along as context.

These notes follow [your solution](solution.cpp), which implements `insertBeginning`, `insertEnd`, `printForward`, `printBackward`, and `freeList`. The complete implementation below uses integer link storage and a cleanup routine that detaches each head before deleting it. It also keeps a tail for O(1) appends.

**Reading convention:** `^` means bitwise XOR of **address representations**, never XOR of node data. The small binary and hexadecimal addresses in the pictures are teaching examples, not actual allocations. In the diagrams, `0` represents the absent neighbor. Arrows show logical adjacency; nodes do not store those arrows as separate pointers.

## 1. The mental leap: one address unlocks the other

![Diagram 1: XOR cancels a known neighbor to recover the other address](assets/diagram1_xor_self_inverse.svg)

Think of two friends sharing a reversible code. The code alone does not identify either friend. If you already know one friend's identity, you can recover the other.

For a node B between A and C, store:

```cpp
B.npx = address(A) ^ address(C);
```

The entire trick rests on two identities: `x ^ x == 0` and `x ^ 0 == x`. XOR is associative and commutative, so repeated terms cancel even when grouped differently.

Read the diagram in three passes:

1. **Top: the storage trade.** Two 8-byte address words become one 8-byte word. These are link-metadata sizes on the illustrated platform, not complete node sizes.
2. **Middle: encode B's neighbors.** A's toy address is binary `0101`, C's is `0011`, and B stores `0101 ^ 0011 = 0110`.
3. **Bottom: recover either direction.** Arrive from A: `0101 ^ 0110 = 0011`, recovering C. Arrive from C: `0011 ^ 0110 = 0101`, recovering A.

**The five-second proof:** `prev ^ (prev ^ next) = (prev ^ prev) ^ next = next`.

The information saved in each node has moved into the traversal cursor. We must remember where we came from. That is the cost of storing one link word.

### What does “50% smaller” actually mean?

It means **50% less link metadata** when each link word is 8 bytes: 16 bytes becomes 8. The node still contains its data, padding, and allocator overhead.

For example, a common layout with a 4-byte `int` and 8-byte pointer alignment gives a 24-byte ordinary doubly linked node and a 16-byte XOR node. That is roughly a 33% reduction in `sizeof(Node)`, before allocation overhead. Layouts vary; measure the actual types and allocator on your target.

## 2. The walk: decode first, then slide the cursor

![Diagram 2: Four forward traversal states recover the next address and stop at null](assets/diagram2_forward_walk.svg)

Your `main()` prepends `10`, `20`, `30`, and `40`. The final forward order is `40, 30, 20, 10` because each insertion becomes the new head.

At the beginning:

```cpp
Node* prev = nullptr;
Node* curr = head;
```

At every iteration, `prev` is the neighbor we came from and `curr` is the node we are visiting. The transition is:

```cpp
Node* next = XOR(prev, curr->npx);  // Recover while the old pair is intact.
prev = curr;
curr = next;
```

### Read every row of the picture

| Step | Known `prev` | Current address / value | Stored `npx` | Recovered `next` |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `0x00` | `0x10` / 40 | `0x20` | `0x00 ^ 0x20 = 0x20` |
| 2 | `0x10` | `0x20` / 30 | `0x20` | `0x10 ^ 0x20 = 0x30` |
| 3 | `0x20` | `0x30` / 20 | `0x60` | `0x20 ^ 0x60 = 0x40` |
| 4 | `0x30` | `0x40` / 10 | `0x30` | `0x30 ^ 0x30 = 0x00` — stop |

Notice that nodes 40 and 30 have the **same `npx`** in this example. Their known predecessors differ, so their recovered successors differ. An encoded link is meaningful together with the cursor context.

### Why the update order matters

If you assign `prev = curr` before decoding, the XOR uses the current node's address instead of its predecessor. You have thrown away the information needed to recover `next`.

Think of passing a relay baton: identify the next runner before moving both runners' name tags.

### The sentinel guard

`while (curr != nullptr)` prevents reading a nonexistent node. The head has no predecessor; the tail has no successor. Those missing neighbors make endpoint decoding possible.

An empty list starts with `curr == nullptr` and performs zero iterations. A singleton has two absent neighbors, so its encoded link is zero and the first decode ends the walk.

There is no additive score or negative-infinity sentinel here. The guard is a **pointer boundary**, not a DP scoring rule. Equal data values also need no deduplication: two nodes containing `10` remain separate objects with separate addresses.

### Walk backward using the same idea

Start at the tail with the known successor set to null:

```cpp
Node* next = nullptr;
Node* curr = tail;
while (curr != nullptr) {
    Node* prevNode = XOR(next, curr->npx);
    next = curr;
    curr = prevNode;
}
```

The formula is symmetric. At the current node, XOR out the neighbor you know to recover the neighbor you want.

Your `printBackward(head)` first walks forward to discover the tail, then walks backward. Two linear passes still give O(n) time and O(1) auxiliary space. A stored tail removes the discovery pass. The supplied function returns immediately for an empty list, so it prints no `Backward:` label in that case.

## 3. The isolation trap: a current node is not a complete cursor

![Diagram 3: Many neighbor pairs share one XOR value; a known neighbor makes local deletion possible](assets/diagram3_isolation_trap.svg)

Let's pause at an interior node whose `npx` is `0x60`. The picture offers three explanations:

- `0x20 ^ 0x40 = 0x60`
- `0x10 ^ 0x70 = 0x60`
- `0x50 ^ 0x30 = 0x60`

All three are consistent. The node cannot tell us which pair belongs to this list.

This is why `curr->npx` is **not an ordinary `next` pointer**. In the forward example, the node containing 20 stores `0x60`, but its successor is at `0x40`. Dereferencing the encoded value would follow the wrong address.

### Can we delete a known node in O(1)?

**Given only an interior node's pointer:** generally no. Search from an endpoint to recover a neighbor; worst-case O(n).

**Given the node and one neighbor:** yes. Decode the other neighbor, then update both surviving neighbors in O(1).

If P, C, and N are predecessor, current, and successor, use their encoded address words:

```cpp
P.npx ^= address(C) ^ address(N);  // Replace C with N in P's link.
N.npx ^= address(C) ^ address(P);  // Replace C with P in N's link.
```

Skip a missing neighbor, update head/tail when an endpoint changes, and only then delete C. Deleting the known head or tail is also O(1), because its missing outside neighbor supplies the context.

### A realistic practice story

Imagine an Uber interview exercise about a small device recording trip events. You want to scan from oldest to newest or newest to oldest while reducing link metadata. XOR encoding is a useful discussion candidate.

Now imagine a Meta cache exercise where a hash table hands you an arbitrary entry to evict. An ordinary doubly linked list exposes both neighbors immediately; an XOR node needs more cursor context. This access pattern can outweigh the byte savings.

These are hypothetical design exercises, not claims that these companies use XOR lists. For Google or Amazon practice, ask the same question: **how will callers obtain the node and its traversal context?**

### Managed languages and stable IDs

Raw address XOR is unsuitable as an ordinary managed object reference: a tracing collector cannot follow a combined integer as two references, and a moving collector can change object locations.

The **XOR idea itself** can work with stable integer IDs or array indices. Keep nodes alive in an owning table, store `prevId ^ nextId`, and reserve one ID for “absent.” Traversal looks up the recovered ID. The table adds memory and lookup costs; ID reuse must be controlled. That is a different representation from mangled raw addresses.

## 4. Prepending: preserve the invariant on both changed nodes

![Diagram 4: A new head stores the old head, and the old head is patched to include its new predecessor](assets/diagram4_insert_head_patch.svg)

The picture uses a **separate allocation example** from Diagram 2. Here the new node 40 lives at `0x50`; the old chain contains 30 at `0x20`, 20 at `0x30`, and 10 at `0x40`.

Read the three phases:

1. **Before:** old head 30 has no predecessor. Its link is `0 ^ 0x30 = 0x30`.
2. **The patch:** new node 40 stores `0 ^ 0x20 = 0x20`. Old head 30 must now store `0x50 ^ 0x30 = 0x60`.
3. **After:** move `head` to 40. Nodes 20 and 10 keep their links because their immediate neighbors did not change.

Your code does exactly this:

```cpp
newNode->npx = XOR(nullptr, head);
if (head != nullptr) {
    Node* nextOfOldHead = XOR(nullptr, head->npx);
    head->npx = XOR(newNode, nextOfOldHead);
}
head = newNode;
```

**The invariant to protect:** every node stores the XOR of its current two neighbors. Inserting at an endpoint changes the new node's neighbors and the old endpoint's neighbors.

The bottom of the picture shows the counterexample. Forget the old-head patch, and arrival from 40 gives `0x50 ^ 0x30 = 0x60`; the real successor is at `0x30`. A stale link breaks the walk.

### Appending is the mirror image

At the old tail T, the absent successor becomes new node X:

```cpp
T.npx = address(previousOfT) ^ address(X);
X.npx = address(T) ^ 0;
```

Your `insertEnd` finds T by walking from head, so it is O(n). If we retain a tail, T's old link already encodes `previousOfT ^ 0`; replacing zero with X takes one local update. That version is O(1).

### Cleanup: decode and detach before deleting

Your `freeList` decodes `next` before `delete curr`, avoiding a read of freed `curr->npx`. However, it then assigns the deleted node to `prev` and uses that pointer value during the next decode. It must not be treated as a generally portable cleanup pattern; invalid pointer values have context-dependent restrictions in C++. See the [C++ working draft's pointer validity rules](https://eel.is/c++draft/basic.compound#4).

A clearer approach repeatedly removes the head:

1. Decode the successor while the old head is alive.
2. XOR the old head's address out of the successor's link, making that successor the new head.
3. Update head, then delete the detached node.

Now every iteration begins at a live endpoint with a known absent predecessor. We never need a deleted predecessor as cursor context.

## 5. The 30-second revision flashcard

![Diagram 5: Known neighbor plus encoded link recovers the next node, with metadata savings and key guards](assets/diagram5_interview_flashcard.svg)

Read the flashcard from top to bottom: the invariant, the two-input decode, the cursor update, the link-metadata comparison, and the three implementation checks.

| # | Visual anchor | Core human concept | 30-second interview delivery |
| :--- | :--- | :--- | :--- |
| 1 | One link word | Combine two neighbors | “I store `address(prev) ^ address(next)` per node.” |
| 2 | Two inputs into XOR | Bring the missing context | “Given one neighbor, XOR cancels it and reveals the other.” |
| 3 | Sliding cursor | Save before moving | “Decode next first, then update prev and curr; traversal is O(n), auxiliary state O(1).” |
| 4 | Shorter metadata bar | Measure the actual saving | “I halve link words, not necessarily total node or allocated memory.” |
| 5 | Patched endpoint | Keep local relationships honest | “Insertion patches the old endpoint as well as the new node.” |
| 6 | Isolation warning | A node alone is insufficient | “An interior node needs a neighbor for O(1) deletion; otherwise I search.” |
| 7 | Lifetime guard | Detach before freeing | “I decode and patch live nodes before deleting the removed node.” |

## 6. Complete implementation with explicit integer links

The following standalone C++17 example implements the same XOR-list operations. It stores the encoded word as `std::uintptr_t` rather than manufacturing a pointer for a value that may not address an object. `address(nullptr)` explicitly returns zero; `nodeAt(0)` explicitly returns null.

This remains a **platform-dependent raw-address demonstration**. Use a platform where `uintptr_t` is available and pointer/integer conversions support the recovered address representations. The [C++ working draft defines pointer/integer mapping as implementation-defined](https://eel.is/c++draft/expr.reinterpret.cast#4), and [`uintptr_t` is optional](https://eel.is/c++draft/cstdint.syn). Using this type avoids narrow integer truncation; it does not make arbitrary address manipulation universally portable. Stable IDs in an owning arena are an alternative when portability matters.

```cpp
#include <cstdint>
#include <iostream>

class XorList {
    struct Node {
        int data;
        std::uintptr_t npx = 0;  // Encoded address word, not a dereferenceable link.
        explicit Node(int value) : data(value) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;

    static std::uintptr_t address(const Node* node) noexcept {
        return node ? reinterpret_cast<std::uintptr_t>(node) : 0;
    }

    static Node* nodeAt(std::uintptr_t bits) noexcept {
        return bits ? reinterpret_cast<Node*>(bits) : nullptr;
    }

    static void printFrom(const Node* start, const char* label) {
        // 'known' is the neighbor we arrived from, in either direction.
        std::uintptr_t known = 0;
        const Node* curr = start;
        std::cout << label;
        while (curr != nullptr) {
            std::cout << curr->data << ' ';
            Node* other = nodeAt(known ^ curr->npx);
            known = address(curr);  // Preserve context before changing curr.
            curr = other;
        }
        std::cout << '\n';
    }

public:
    XorList() = default;
    XorList(const XorList&) = delete;             // This object owns its nodes.
    XorList& operator=(const XorList&) = delete;  // Avoid accidental double deletion.
    ~XorList() { clear(); }

    void insertBeginning(int value) {
        Node* fresh = new Node(value);  // If allocation fails, the list is unchanged.
        fresh->npx = address(head_);    // Missing predecessor XOR old head.
        if (head_ != nullptr) {
            head_->npx ^= address(fresh);  // Replace absent predecessor with fresh.
        } else {
            tail_ = fresh;
        }
        head_ = fresh;
    }

    void insertEnd(int value) {
        Node* fresh = new Node(value);
        fresh->npx = address(tail_);    // Old tail XOR missing successor.
        if (tail_ != nullptr) {
            tail_->npx ^= address(fresh);  // Replace absent successor with fresh.
        } else {
            head_ = fresh;
        }
        tail_ = fresh;
    }

    void printForward() const { printFrom(head_, "Forward: "); }
    void printBackward() const { printFrom(tail_, "Backward: "); }

    void clear() noexcept {
        while (head_ != nullptr) {
            Node* oldHead = head_;
            Node* next = nodeAt(oldHead->npx);  // Head has absent predecessor.
            if (next != nullptr) {
                // Make next the new head while oldHead is still alive.
                next->npx ^= address(oldHead);
            }
            head_ = next;
            delete oldHead;  // No subsequent traversal needs its pointer value.
        }
        tail_ = nullptr;
    }
};

int main() {
    XorList list;
    list.insertBeginning(10);
    list.insertBeginning(20);
    list.insertBeginning(30);
    list.insertBeginning(40);
    list.printForward();   // Forward: 40 30 20 10
    list.printBackward();  // Backward: 10 20 30 40
    // Destruction clears all nodes; insertEnd is available for O(1) append.
}
```

There is no scoring, memoization, or recursion here. The state is simply a current node and one known neighbor. The class owns all allocated nodes and releases them on destruction.

### Complexity: your solution versus the retained-tail version

| Operation | Supplied head-only solution | Implementation above | Auxiliary space |
| :--- | :--- | :--- | :--- |
| Prepend | O(1) | O(1) | O(1) |
| Append | O(n), including tail search | O(1) | O(1) |
| Forward traversal | O(n) | O(n) | O(1) |
| Backward traversal | O(n), including tail search | O(n), starting at tail | O(1) |
| Clear all nodes | O(n) | O(n) | O(1) |

Total storage is O(n) for nodes, plus O(1) endpoint/cursor state. One new node is allocated per insertion. No claim of improved cache locality follows from XOR encoding; allocations can still be scattered in memory.

## 7. Edge cases and follow-ups to rehearse

| Case | What to check aloud |
| :--- | :--- |
| Empty list | Both endpoints are null; traversal and clear do nothing. First insertion initializes both endpoints. |
| One node | Both neighbors are absent; `npx == 0`; both traversal directions visit it once. |
| Two nodes | Each endpoint's word is the other's address; cancellation ends the walk correctly. |
| Duplicate or negative data | Links use addresses, so equal values and negative values do not affect decoding. |
| Alternating prepend/append | Patch only the changed endpoint and update the matching endpoint pointer. |
| Clear, then insert again | Both endpoints must be reset; `clear()` can also be called twice. |
| Arbitrary starting node | Provide one adjacent node as cursor context, or start at an endpoint. |
| Address width | Avoid assuming `int` or `long` can hold an address; use the target's suitable integer representation. |

**Reverse the list without relinking?** If both endpoints are stored, swap head and tail. XOR is symmetric, so the node words stay the same; traversal starts at the opposite endpoint. Without a stored tail, locating it costs O(n).

**Circular XOR list?** There is no absent-neighbor endpoint to seed traversal. Keep a current node and a known adjacent node, plus a length or explicit completion rule. Singleton and two-node rings need careful handling because identical predecessor/successor addresses cancel to zero. Do not reuse the linear list's null-stop loop unchanged.

**When would you choose an ordinary doubly linked list?** When arbitrary-node removal, straightforward object references, portability, or debugger inspection matters more than reducing one link word. An XOR list is a compact encoding trade-off whose suitability depends on the access pattern and memory model.

**One sentence to remember:** “Every hop needs the current node and one known neighbor; XOR reveals the other.”
