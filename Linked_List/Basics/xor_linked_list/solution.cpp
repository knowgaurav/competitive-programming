#include <bits/stdc++.h>

using namespace std;

/**
 * Definition of an XOR Linked List Node.
 * 
 * Instead of storing two separate 8-byte pointers (prev and next),
 * an XOR node stores a single pointer field 'npx', which is the
 * bitwise XOR of the memory addresses of its predecessor and successor:
 * 
 *     npx = address(prev) ^ address(next)
 * 
 * Memory Savings:
 * Standard Doubly Linked List node: 8 bytes (prev) + 8 bytes (next) = 16 bytes overhead.
 * XOR Linked List node: 8 bytes (npx) = 8 bytes overhead (50% pointer reduction).
 */
struct Node {
    int data;
    Node* npx; // XOR of prev and next

    Node(int val) : data(val), npx(nullptr) {}
};

/**
 * Bitwise XOR helper function for two node pointers.
 * Uses uintptr_t to perform bitwise XOR on pointer addresses.
 */
Node* XOR(Node* a, Node* b) {
    return reinterpret_cast<Node*>(
        reinterpret_cast<uintptr_t>(a) ^ reinterpret_cast<uintptr_t>(b)
    );
}

/**
 * Insert at the beginning of the XOR Linked List.
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
void insertBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);

    // For the new head, prev is nullptr, next is current head:
    // newNode->npx = nullptr ^ head = head
    newNode->npx = XOR(nullptr, head);

    // If list was not empty, update old head's npx:
    // Old head had: npx = nullptr ^ next
    // New head is now old head's predecessor:
    // old_head->npx = newNode ^ next = newNode ^ (nullptr ^ old_npx)
    if (head != nullptr) {
        Node* nextOfOldHead = XOR(nullptr, head->npx);
        head->npx = XOR(newNode, nextOfOldHead);
    }

    head = newNode;
}

/**
 * Insert at the end of the XOR Linked List.
 * Time Complexity: O(N) without tail pointer, O(1) with tail pointer.
 * Space Complexity: O(1)
 */
void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);

    if (head == nullptr) {
        newNode->npx = XOR(nullptr, nullptr);
        head = newNode;
        return;
    }

    Node* curr = head;
    Node* prev = nullptr;

    // Traverse to the last node
    while (curr != nullptr) {
        Node* next = XOR(prev, curr->npx);
        if (next == nullptr) break; // curr is now the tail node
        prev = curr;
        curr = next;
    }

    // curr is now the tail.
    // curr's old npx was: prev ^ nullptr = prev
    // curr's new npx is: prev ^ newNode
    curr->npx = XOR(prev, newNode);

    // newNode is the new tail.
    // newNode's npx is: curr ^ nullptr = curr
    newNode->npx = XOR(curr, nullptr);
}

/**
 * Print the XOR Linked List forward from head to tail.
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */
void printForward(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;

    cout << "Forward: ";
    while (curr != nullptr) {
        cout << curr->data << " ";
        // next = prev ^ (prev ^ next) = next
        Node* next = XOR(prev, curr->npx);
        prev = curr;
        curr = next;
    }
    cout << "\n";
}

/**
 * Print the XOR Linked List backward from tail to head.
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */
void printBackward(Node* head) {
    if (!head) return;

    // First find the tail and its predecessor
    Node* prev = nullptr;
    Node* curr = head;
    while (curr != nullptr) {
        Node* next = XOR(prev, curr->npx);
        if (next == nullptr) break;
        prev = curr;
        curr = next;
    }

    Node* tail = curr;
    Node* next = nullptr;
    curr = tail;

    cout << "Backward: ";
    while (curr != nullptr) {
        cout << curr->data << " ";
        // prev = next ^ (prev ^ next) = prev
        Node* prevNode = XOR(next, curr->npx);
        next = curr;
        curr = prevNode;
    }
    cout << "\n";
}

/**
 * Free all nodes in the XOR Linked List to prevent memory leaks.
 */
void freeList(Node*& head) {
    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr) {
        Node* next = XOR(prev, curr->npx);
        delete curr;
        prev = curr;
        curr = next;
    }
    head = nullptr;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Node* head = nullptr;

    insertBeginning(head, 10);
    insertBeginning(head, 20);
    insertBeginning(head, 30);
    insertBeginning(head, 40);

    printForward(head);  // Output: 40 30 20 10
    printBackward(head); // Output: 10 20 30 40

    freeList(head);

    return 0;
}
