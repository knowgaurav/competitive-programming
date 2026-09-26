/**
 * Doubly Linked List — Complete Production-Grade CRUD Operations Masterclass
 * 
 * Standard Big Tech (FAANG / Uber / Google) Interview Implementation:
 * - C (Create):
 *     - Insert at Head: O(1) Time, O(1) Space
 *     - Insert at Tail: O(1) Time, O(1) Space
 *     - Insert at Position K: O(min(K, N-K)) Time with Bidirectional Traversal Optimization
 *     - Insert Before / After Node: O(1) Time given target pointer
 * - R (Read):
 *     - Traverse Forward: O(N) Time
 *     - Traverse Backward: O(N) Time
 *     - Search: O(N) Time
 *     - Get Node at Index: O(min(K, N-K)) Time
 *     - Find Middle: O(N) Time via Converging Head & Tail Two-Pointer technique
 *     - Length & IsEmpty: O(1) Time
 * - U (Update):
 *     - Update at Position K: O(min(K, N-K)) Time
 *     - Update by Key: O(N) Time
 *     - In-Place Reversal: O(N) Time, O(1) Space (Swapping next & prev pointers)
 * - D (Delete):
 *     - Delete Head: O(1) Time
 *     - Delete Tail: O(1) Time (True O(1) advantage over Singly Linked List!)
 *     - Delete Given Node Pointer: O(1) Time (True O(1) without fake data copy!)
 *     - Delete at Position K: O(min(K, N-K)) Time
 *     - Delete by Key: O(N) Time
 * - BONUS (FAANG Classic):
 *     - Two-Sentinel (Dummy Head <-> Dummy Tail) LRU Cache Primitives
 */

#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>

// ============================================================================
// 1. Definition of Doubly Linked List Node
// ============================================================================
struct Node {
    int val;
    Node* prev;
    Node* next;

    // Constructors
    Node() : val(0), prev(nullptr), next(nullptr) {}
    Node(int x) : val(x), prev(nullptr), next(nullptr) {}
    Node(int x, Node* p, Node* n) : val(x), prev(p), next(n) {}
};

// ============================================================================
// 2. Doubly Linked List Class Encapsulation
// ============================================================================
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
    int length;

    /**
     * Helper: Locate node at index K (0-indexed).
     * Bidirectional Traversal Optimization:
     * If index < length / 2 -> Start from Head, traverse forward.
     * Else                  -> Start from Tail, traverse backward.
     * Complexity: O(min(K, N - K)) - halves the average traversal hops!
     */
    Node* getNodeAt(int index) const {
        if (index < 0 || index >= length) return nullptr;

        if (index < length / 2) {
            // Forward search from Head
            Node* curr = head;
            for (int i = 0; i < index; ++i) {
                curr = curr->next;
            }
            return curr;
        } else {
            // Backward search from Tail
            Node* curr = tail;
            for (int i = length - 1; i > index; --i) {
                curr = curr->prev;
            }
            return curr;
        }
    }

public:
    // Constructor
    DoublyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    // Destructor: Clean up all heap-allocated nodes (Zero Memory Leak Invariant)
    ~DoublyLinkedList() {
        clear();
    }

    // ========================================================================
    // CREATE (Insertion Operations)
    // ========================================================================

    /**
     * Insert at Head: O(1) Time, O(1) Space
     * 1. Create newNode.
     * 2. If list empty: head = tail = newNode.
     * 3. Else: newNode->next = head; head->prev = newNode; head = newNode.
     */
    void insertAtHead(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        length++;
    }

    /**
     * Insert at Tail: O(1) Time, O(1) Space
     * 1. Create newNode.
     * 2. If list empty: head = tail = newNode.
     * 3. Else: tail->next = newNode; newNode->prev = tail; tail = newNode.
     */
    void insertAtTail(int val) {
        Node* newNode = new Node(val);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        length++;
    }

    /**
     * Insert at Position K (0-indexed): O(min(K, N - K)) Time, O(1) Space
     * The Golden 4-Step Pointer Dance:
     * 1. newNode->next = curr;
     * 2. newNode->prev = curr->prev;
     * 3. curr->prev->next = newNode;
     * 4. curr->prev = newNode;
     */
    bool insertAtPosition(int index, int val) {
        if (index < 0 || index > length) {
            std::cout << "[Error] Insert index out of bounds: " << index << "\n";
            return false;
        }

        if (index == 0) {
            insertAtHead(val);
            return true;
        }
        if (index == length) {
            insertAtTail(val);
            return true;
        }

        // Insert before curr (which is currently at 'index')
        Node* curr = getNodeAt(index);
        Node* newNode = new Node(val);

        // 4-step pointer splice
        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;

        length++;
        return true;
    }

    /**
     * Insert Before a Given Node: O(1) Time, O(1) Space
     * Crucial primitive in LRU Cache / custom allocators.
     */
    void insertBeforeNode(Node* target, int val) {
        if (!target) return;
        if (target == head) {
            insertAtHead(val);
            return;
        }

        Node* newNode = new Node(val);
        newNode->next = target;
        newNode->prev = target->prev;
        target->prev->next = newNode;
        target->prev = newNode;
        length++;
    }

    /**
     * Insert After a Given Node: O(1) Time, O(1) Space
     */
    void insertAfterNode(Node* target, int val) {
        if (!target) return;
        if (target == tail) {
            insertAtTail(val);
            return;
        }

        Node* newNode = new Node(val);
        newNode->prev = target;
        newNode->next = target->next;
        target->next->prev = newNode;
        target->next = newNode;
        length++;
    }

    // ========================================================================
    // READ (Search & Traversal Operations)
    // ========================================================================

    /**
     * Traverse Forward from Head to Tail: O(N) Time
     */
    void traverseForward() const {
        std::cout << "Forward : [Head] <-> ";
        Node* curr = head;
        while (curr != nullptr) {
            std::cout << curr->val;
            if (curr->next != nullptr) std::cout << " <-> ";
            curr = curr->next;
        }
        std::cout << " <-> [Null]\n";
    }

    /**
     * Traverse Backward from Tail to Head: O(N) Time
     * Validates bidirectional integrity of prev pointers!
     */
    void traverseBackward() const {
        std::cout << "Backward: [Tail] <-> ";
        Node* curr = tail;
        while (curr != nullptr) {
            std::cout << curr->val;
            if (curr->prev != nullptr) std::cout << " <-> ";
            curr = curr->prev;
        }
        std::cout << " <-> [Null]\n";
    }

    /**
     * Search for first occurrence of target: O(N) Time
     * Returns 0-based index if found, -1 otherwise.
     */
    int search(int target) const {
        Node* curr = head;
        int idx = 0;
        while (curr != nullptr) {
            if (curr->val == target) return idx;
            curr = curr->next;
            idx++;
        }
        return -1;
    }

    /**
     * Find Middle Node Value using Converging Head & Tail Two-Pointers: O(N) Time
     * Unique to Doubly Linked List!
     * Head steps forward +1, Tail steps backward -1 until they meet or cross.
     */
    int findMiddle() const {
        if (head == nullptr) throw std::runtime_error("List is empty!");
        Node* left = head;
        Node* right = tail;

        while (left != right && left->next != right) {
            left = left->next;
            right = right->prev;
        }
        return left->val;
    }

    int getLength() const { return length; }
    bool isEmpty() const { return length == 0; }
    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }

    // ========================================================================
    // UPDATE (Modification Operations)
    // ========================================================================

    /**
     * Update value at index K: O(min(K, N - K)) Time
     */
    bool updateAtPosition(int index, int newVal) {
        Node* target = getNodeAt(index);
        if (!target) return false;
        target->val = newVal;
        return true;
    }

    /**
     * Update first occurrence of oldVal with newVal: O(N) Time
     */
    bool updateByKey(int oldVal, int newVal) {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->val == oldVal) {
                curr->val = newVal;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    /**
     * In-Place Reversal: O(N) Time, O(1) Space
     * For EVERY node in the list:
     * Swap curr->prev and curr->next!
     * Finally, swap the list's head and tail pointers.
     */
    void reverse() {
        if (head == nullptr || head->next == nullptr) {
            return; // 0 or 1 node: already reversed
        }

        Node* curr = head;
        Node* temp = nullptr;

        while (curr != nullptr) {
            // Swap prev and next pointers of curr node
            temp = curr->prev;
            curr->prev = curr->next;
            curr->next = temp;

            // Advance curr to the NEXT node in original order.
            // Because we just swapped pointers, curr's original next is now curr->prev!
            curr = curr->prev;
        }

        // Swap list head and tail references
        temp = head;
        head = tail;
        tail = temp;
    }

    // ========================================================================
    // DELETE (Removal Operations)
    // ========================================================================

    /**
     * Delete Head Node: O(1) Time, O(1) Space
     */
    bool deleteHead() {
        if (head == nullptr) return false;

        Node* toDelete = head;
        if (head == tail) {
            // Single node in list
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }

        delete toDelete;
        length--;
        return true;
    }

    /**
     * Delete Tail Node: O(1) Time, O(1) Space
     * Big Tech Highlight: In Singly Linked List, deleteTail is O(N) because
     * you must walk to the (N-1)-th node. In Doubly Linked List, tail->prev
     * gives the predecessor instantly -> True O(1)!
     */
    bool deleteTail() {
        if (tail == nullptr) return false;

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

    /**
     * Delete Given Node Pointer: True O(1) Time, O(1) Space
     * No value copying trick needed (unlike LeetCode 237 in Singly Linked List)!
     * Works on tail nodes too!
     */
    void deleteNode(Node* target) {
        if (target == nullptr) return;

        if (target == head) {
            deleteHead();
            return;
        }
        if (target == tail) {
            deleteTail();
            return;
        }

        // Internal node: stitch neighbor pointers around target
        target->prev->next = target->next;
        target->next->prev = target->prev;

        delete target;
        length--;
    }

    /**
     * Delete at Position K: O(min(K, N - K)) Time
     */
    bool deleteAtPosition(int index) {
        if (index < 0 || index >= length) return false;

        if (index == 0) return deleteHead();
        if (index == length - 1) return deleteTail();

        Node* target = getNodeAt(index);
        deleteNode(target);
        return true;
    }

    /**
     * Delete First Occurrence by Key: O(N) Time
     */
    bool deleteByKey(int key) {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->val == key) {
                deleteNode(curr);
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    /**
     * Clear the list and free all heap memory
     */
    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = tail = nullptr;
        length = 0;
    }
};

// ============================================================================
// 3. FAANG Production Showcase: Two-Sentinel LRU Cache List
// ============================================================================
/**
 * Sentinel Dummy Head & Dummy Tail Pattern
 * Standard implementation in Google Chrome & Linux kernel LRU caches.
 * Eliminates all nullptr checks during additions, deletions, and moves!
 */
class LRUList {
public:
    Node* head; // Sentinel Head
    Node* tail; // Sentinel Tail
    int size;

    LRUList() {
        head = new Node(-1);
        tail = new Node(-1);
        head->next = tail;
        tail->prev = head;
        size = 0;
    }

    ~LRUList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

    // Add node right after dummy head: O(1)
    void addToHead(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
        size++;
    }

    // Unlink node from its current spot: O(1)
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        size--;
    }

    // Move an existing node to head (Most Recently Used): O(1)
    void moveToHead(Node* node) {
        removeNode(node);
        addToHead(node);
    }

    // Pop the least recently used node right before dummy tail: O(1)
    Node* popTail() {
        if (size == 0) return nullptr;
        Node* lru = tail->prev;
        removeNode(lru);
        return lru;
    }
};

// ============================================================================
// 4. Interactive Test Harness & Demo
// ============================================================================
int main() {
    std::cout << "========================================================\n";
    std::cout << "   DOUBLY LINKED LIST CRUD MASTERCLASS TEST HARNESS    \n";
    std::cout << "========================================================\n\n";

    DoublyLinkedList dll;

    // --- CREATE OPERATIONS ---
    std::cout << ">>> 1. INSERTION (CREATE)\n";
    dll.insertAtHead(20);
    dll.insertAtHead(10);
    dll.insertAtTail(40);
    dll.insertAtTail(50);
    dll.insertAtPosition(2, 30); // Insert 30 at index 2 (between 20 and 40)
    dll.traverseForward();
    dll.traverseBackward();
    std::cout << "Length: " << dll.getLength() << " | Empty? " << (dll.isEmpty() ? "Yes" : "No") << "\n\n";

    // --- READ OPERATIONS ---
    std::cout << ">>> 2. SEARCH & MIDDLE (READ)\n";
    int searchVal = 30;
    int idx = dll.search(searchVal);
    std::cout << "Search " << searchVal << " -> Found at index: " << idx << "\n";
    std::cout << "Middle Element (Converging Pointers): " << dll.findMiddle() << "\n\n";

    // --- UPDATE OPERATIONS ---
    std::cout << ">>> 3. UPDATE & REVERSE (UPDATE)\n";
    dll.updateAtPosition(2, 35);
    std::cout << "After updating index 2 to 35:\n";
    dll.traverseForward();

    std::cout << "\nReversing the Doubly Linked List in-place:\n";
    dll.reverse();
    dll.traverseForward();
    dll.traverseBackward(); // Backward traversal verifies prev pointers are intact!
    std::cout << "\n";

    // Re-reverse back to natural order for predictable deletions
    dll.reverse();

    // --- DELETE OPERATIONS ---
    std::cout << ">>> 4. DELETION (DELETE)\n";
    std::cout << "Deleting Head (O(1)):\n";
    dll.deleteHead();
    dll.traverseForward();

    std::cout << "Deleting Tail (True O(1)):\n";
    dll.deleteTail();
    dll.traverseForward();

    std::cout << "Deleting at index 1:\n";
    dll.deleteAtPosition(1);
    dll.traverseForward();
    dll.traverseBackward();
    std::cout << "Final Length: " << dll.getLength() << "\n\n";

    // --- SENTINEL LRU DEMO ---
    std::cout << ">>> 5. FAANG TWO-SENTINEL LRU CACHE PRIMITIVES\n";
    LRUList lru;
    Node* n1 = new Node(101);
    Node* n2 = new Node(102);
    Node* n3 = new Node(103);

    lru.addToHead(n1);
    lru.addToHead(n2);
    lru.addToHead(n3);
    std::cout << "Added 101, 102, 103. LRU Size: " << lru.size << "\n";

    lru.moveToHead(n1); // Access 101 -> promote to Most Recently Used
    std::cout << "Promoted 101 to MRU.\n";

    Node* popped = lru.popTail();
    std::cout << "Popped Least Recently Used node: " << (popped ? popped->val : -1) << "\n";
    delete popped;

    std::cout << "\nAll Doubly Linked List operations completed with 100% memory safety!\n";
    return 0;
}
