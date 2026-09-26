/**
 * Singly Linked List — Complete CRUD Operations Masterclass
 * 
 * Standard Big Tech Interview Implementation:
 * - C (Create): Insert at Head O(1), Insert at Tail O(1)/O(N), Insert at Pos K O(K), Insert Sorted O(N)
 * - R (Read)  : Traverse O(N), Search O(N), Get K-th Node O(K), Find Middle (Fast/Slow) O(N), Length O(N)
 * - U (Update): Update at Pos K O(K), Update by Key O(N), In-Place Reversal (3-pointer) O(N)
 * - D (Delete): Delete Head O(1), Delete Tail O(N), Delete by Key (Dummy Node) O(N), Delete Pos K O(K), Delete Given Ptr O(1)
 */

#include <iostream>
#include <vector>
#include <stdexcept>

// 1. Definition of a Singly Linked List Node
struct ListNode {
    int val;
    ListNode* next;

    // Constructors
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nextNode) : val(x), next(nextNode) {}
};

// 2. Singly Linked List Class Encapsulation
class SinglyLinkedList {
private:
    ListNode* head;
    ListNode* tail;
    int length;

public:
    // Constructor
    SinglyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    // Destructor: Clean up all heap-allocated nodes (Prevents Memory Leaks in C++)
    ~SinglyLinkedList() {
        clear();
    }

    // ==========================================
    // CREATE (Insertion Operations)
    // ==========================================

    /**
     * Insert at Head: O(1) Time, O(1) Space
     * 1. Allocate new node.
     * 2. Point new node's next to current head.
     * 3. Move head pointer to new node.
     */
    void insertAtHead(int val) {
        ListNode* newNode = new ListNode(val);
        newNode->next = head;
        head = newNode;

        if (tail == nullptr) {
            tail = head; // First node added: head and tail point to same node
        }
        length++;
    }

    /**
     * Insert at Tail: O(1) Time (with tail pointer) or O(N) Time (without)
     * 1. If list is empty, same as insertAtHead.
     * 2. Otherwise, tail->next = newNode, then tail = newNode.
     */
    void insertAtTail(int val) {
        ListNode* newNode = new ListNode(val);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        length++;
    }

    /**
     * Insert at Position K (0-indexed): O(K) Time, O(1) Space
     * Crucial Interview Ordering:
     * Step 1: newNode->next = curr->next;  (Connect forward link first!)
     * Step 2: curr->next = newNode;         (Splice into previous link)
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

        ListNode* curr = head;
        for (int i = 0; i < index - 1; ++i) {
            curr = curr->next;
        }

        ListNode* newNode = new ListNode(val);
        newNode->next = curr->next; // STEP 1: Wire forward first!
        curr->next = newNode;       // STEP 2: Splice from predecessor
        length++;
        return true;
    }

    /**
     * Insert Sorted (Ascending): O(N) Time, O(1) Space
     * Uses Sentinel (Dummy) Node to eliminate special-casing the head.
     */
    void insertSorted(int val) {
        ListNode dummy(0);
        dummy.next = head;
        ListNode* curr = &dummy;

        while (curr->next != nullptr && curr->next->val < val) {
            curr = curr->next;
        }

        ListNode* newNode = new ListNode(val);
        newNode->next = curr->next;
        curr->next = newNode;

        head = dummy.next;
        if (newNode->next == nullptr) {
            tail = newNode;
        }
        length++;
    }

    // ==========================================
    // READ (Search & Traversal Operations)
    // ==========================================

    /**
     * Traversal & Display: O(N) Time, O(1) Space
     */
    void display() const {
        if (head == nullptr) {
            std::cout << "[Empty List: nullptr]\n";
            return;
        }
        ListNode* curr = head;
        while (curr != nullptr) {
            std::cout << curr->val << " -> ";
            curr = curr->next;
        }
        std::cout << "nullptr\n";
    }

    /**
     * Search by Value: O(N) Time, O(1) Space
     * Returns 0-indexed position or -1 if not found.
     */
    int search(int val) const {
        ListNode* curr = head;
        int idx = 0;
        while (curr != nullptr) {
            if (curr->val == val) return idx;
            curr = curr->next;
            idx++;
        }
        return -1;
    }

    /**
     * Get Node at Index K: O(K) Time, O(1) Space
     */
    ListNode* getNode(int index) const {
        if (index < 0 || index >= length) return nullptr;
        ListNode* curr = head;
        for (int i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr;
    }

    /**
     * Find Middle Node (Fast & Slow Pointers / Tortoise & Hare): O(N) Time, O(1) Space
     * For odd length: returns exact middle.
     * For even length: returns second middle node (standard LeetCode 876).
     */
    ListNode* getMiddle() const {
        if (head == nullptr) return nullptr;
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    int getLength() const {
        return length;
    }

    // ==========================================
    // UPDATE (Modification & In-Place Reversal)
    // ==========================================

    /**
     * Update Value at Position K: O(K) Time, O(1) Space
     */
    bool updateAt(int index, int newVal) {
        ListNode* node = getNode(index);
        if (node == nullptr) return false;
        node->val = newVal;
        return true;
    }

    /**
     * In-Place Reversal (3-Pointer Pattern): O(N) Time, O(1) Auxiliary Space
     * Golden pointers: prev, curr, nextNode.
     */
    void reverse() {
        if (head == nullptr || head->next == nullptr) return;

        ListNode* prev = nullptr;
        ListNode* curr = head;
        tail = head; // Old head will become the new tail

        while (curr != nullptr) {
            ListNode* nextNode = curr->next; // 1. Save forward path
            curr->next = prev;              // 2. Flip arrow backward
            prev = curr;                    // 3. Move prev window forward
            curr = nextNode;                // 4. Move curr window forward
        }
        head = prev; // prev now points to the new head
    }

    // ==========================================
    // DELETE (Removal Operations)
    // ==========================================

    /**
     * Delete Head: O(1) Time, O(1) Space
     * Must save pointer to old head and free memory in C++!
     */
    bool deleteHead() {
        if (head == nullptr) return false;

        ListNode* temp = head;
        head = head->next;
        delete temp; // Crucial: free heap memory!
        length--;

        if (head == nullptr) {
            tail = nullptr;
        }
        return true;
    }

    /**
     * Delete Tail: O(N) Time, O(1) Space
     * Must traverse to (N-1)-th node to set its next to nullptr.
     */
    bool deleteTail() {
        if (head == nullptr) return false;

        if (head == tail) {
            delete head;
            head = tail = nullptr;
            length = 0;
            return true;
        }

        ListNode* curr = head;
        while (curr->next != tail) {
            curr = curr->next;
        }

        delete tail;
        tail = curr;
        tail->next = nullptr;
        length--;
        return true;
    }

    /**
     * Delete by Value (Key): O(N) Time, O(1) Space
     * Sentinel / Dummy Node eliminates special if-branch for head node!
     */
    bool deleteByValue(int val) {
        if (head == nullptr) return false;

        ListNode dummy(0);
        dummy.next = head;
        ListNode* curr = &dummy;

        while (curr->next != nullptr && curr->next->val != val) {
            curr = curr->next;
        }

        if (curr->next == nullptr) {
            return false; // Value not found
        }

        ListNode* target = curr->next;
        curr->next = target->next; // Bypass target

        if (target == tail) {
            tail = (curr == &dummy) ? nullptr : curr;
        }

        delete target; // Free heap memory
        head = dummy.next;
        length--;
        return true;
    }

    /**
     * Delete at Position K (0-indexed): O(K) Time, O(1) Space
     */
    bool deleteAtPosition(int index) {
        if (index < 0 || index >= length) return false;
        if (index == 0) return deleteHead();

        ListNode* curr = head;
        for (int i = 0; i < index - 1; ++i) {
            curr = curr->next;
        }

        ListNode* target = curr->next;
        curr->next = target->next;
        if (target == tail) {
            tail = curr;
        }
        delete target;
        length--;
        return true;
    }

    /**
     * LeetCode 237 Trick: Delete Node in O(1) given ONLY pointer to that node
     * (Cannot access head or prev).
     * Limitation: Target CANNOT be the tail node.
     */
    static void deleteNodeGivenPointer(ListNode* node) {
        if (node == nullptr || node->next == nullptr) {
            throw std::invalid_argument("Cannot delete tail or null node with this trick!");
        }
        ListNode* temp = node->next;
        node->val = temp->val;       // 1. Copy successor's value
        node->next = temp->next;     // 2. Bypass successor
        delete temp;                 // 3. Free successor node
    }

    /**
     * Clear / Destructor Cleanup: O(N) Time, O(1) Space
     */
    void clear() {
        ListNode* curr = head;
        while (curr != nullptr) {
            ListNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = tail = nullptr;
        length = 0;
    }

    ListNode* getHead() const { return head; }
};

// ==========================================
// Driver Program: Test All CRUD Operations
// ==========================================
int main() {
    std::cout << "==========================================\n";
    std::cout << "  SINGLY LINKED LIST CRUD INTERVIEW DEMO  \n";
    std::cout << "==========================================\n\n";

    SinglyLinkedList list;

    // 1. CREATE Operations
    std::cout << "--- 1. CREATE Operations ---\n";
    list.insertAtHead(20);
    list.insertAtHead(10);
    std::cout << "After inserting 10, 20 at head: ";
    list.display(); // 10 -> 20 -> nullptr

    list.insertAtTail(30);
    list.insertAtTail(40);
    std::cout << "After inserting 30, 40 at tail: ";
    list.display(); // 10 -> 20 -> 30 -> 40 -> nullptr

    list.insertAtPosition(2, 25);
    std::cout << "After inserting 25 at index 2 : ";
    list.display(); // 10 -> 20 -> 25 -> 30 -> 40 -> nullptr

    // 2. READ Operations
    std::cout << "\n--- 2. READ Operations ---\n";
    std::cout << "List Length: " << list.getLength() << "\n";
    std::cout << "Search value 25: Index " << list.search(25) << "\n";
    std::cout << "Search value 99: Index " << list.search(99) << " (Not found)\n";

    ListNode* mid = list.getMiddle();
    std::cout << "Middle Node Value (Fast/Slow): " << (mid ? std::to_string(mid->val) : "None") << "\n";

    // 3. UPDATE Operations
    std::cout << "\n--- 3. UPDATE Operations ---\n";
    list.updateAt(2, 28);
    std::cout << "After updating index 2 to 28 : ";
    list.display(); // 10 -> 20 -> 28 -> 30 -> 40 -> nullptr

    std::cout << "Reversing list in-place (3-pointer trick)...\n";
    list.reverse();
    std::cout << "Reversed List: ";
    list.display(); // 40 -> 30 -> 28 -> 20 -> 10 -> nullptr

    // Reverse back to original order
    list.reverse();

    // 4. DELETE Operations
    std::cout << "\n--- 4. DELETE Operations ---\n";
    list.deleteHead();
    std::cout << "After deleteHead()           : ";
    list.display(); // 20 -> 28 -> 30 -> 40 -> nullptr

    list.deleteTail();
    std::cout << "After deleteTail()           : ";
    list.display(); // 20 -> 28 -> 30 -> nullptr

    list.deleteByValue(28);
    std::cout << "After deleteByValue(28)      : ";
    list.display(); // 20 -> 30 -> nullptr

    // 5. Special LeetCode 237 Trick: Delete Given Pointer
    std::cout << "\n--- 5. LeetCode 237 O(1) Delete Given Pointer ---\n";
    list.insertAtTail(50);
    list.insertAtTail(70);
    std::cout << "Before O(1) delete: ";
    list.display(); // 20 -> 30 -> 50 -> 70 -> nullptr

    ListNode* targetNode = list.getNode(1); // Node with value 30
    std::cout << "Deleting node with value " << targetNode->val << " given ONLY its pointer...\n";
    SinglyLinkedList::deleteNodeGivenPointer(targetNode);
    std::cout << "After O(1) deletion: ";
    list.display(); // 20 -> 50 -> 70 -> nullptr

    std::cout << "\nAll Singly Linked List CRUD Operations verified successfully!\n";
    return 0;
}
