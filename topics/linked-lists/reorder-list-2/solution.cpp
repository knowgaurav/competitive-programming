#include <iostream>
#include <vector>

using namespace std;

/**
 * Definition for singly-linked list.
 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ============================================================================
// Utility: In-place Linked List Reversal (Iterative O(1) Auxiliary Space)
// ============================================================================
ListNode* reverseListIterative(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    return prev;
}

// Utility: Recursive Reversal (O(N) Call Stack Space)
ListNode* reverseListRecursive(ListNode* head) {
    if (!head || !head->next) {
        return head;
    }

    ListNode* newHead = reverseListRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;

    return newHead;
}

// ============================================================================
// Primary Solution: Reorder List II
// Segregate alternate nodes (1st, 3rd, 5th... and 2nd, 4th, 6th...),
// reverse the even-positioned nodes, and append to the end of the odd nodes.
//
// Time Complexity:  O(N) single-pass extraction + O(N) reversal + O(1) stitch
// Space Complexity: O(1) strictly auxiliary memory
// ============================================================================
void reorderList(ListNode* head) {
    // Base Case: 0, 1, or 2 nodes require no reordering
    if (!head || !head->next || !head->next->next) {
        return;
    }

    // Step 1: Segregate odd-positioned and even-positioned nodes
    ListNode* odd = head;
    ListNode* even = head->next;
    ListNode* evenHead = even;

    // Loop invariant: 'even' is always ahead of 'odd'.
    // Checking (even != nullptr && even->next != nullptr) safely handles
    // both even and odd length lists without null pointer dereferences.
    while (even != nullptr && even->next != nullptr) {
        odd->next = even->next;
        odd = odd->next;

        even->next = odd->next;
        even = even->next;
    }

    // Step 2: Reverse the extracted even-positioned list
    ListNode* reversedEvenHead = reverseListIterative(evenHead);

    // Step 3: Append the reversed even list to the tail of the odd list
    odd->next = reversedEvenHead;
}

// ============================================================================
// Helper Utilities for Testing
// ============================================================================
ListNode* createList(const vector<int>& values) {
    ListNode dummy(0);
    ListNode* curr = &dummy;
    for (int val : values) {
        curr->next = new ListNode(val);
        curr = curr->next;
    }
    return dummy.next;
}

void printList(ListNode* head) {
    ListNode* curr = head;
    while (curr != nullptr) {
        cout << curr->val;
        if (curr->next != nullptr) cout << " -> ";
        curr = curr->next;
    }
    cout << "\n";
}

void freeList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Test Case 1: Odd Length (1 -> 2 -> 3 -> 4 -> 5)
    // Odd: 1 -> 3 -> 5
    // Even: 2 -> 4 (Reversed: 4 -> 2)
    // Expected Result: 1 -> 3 -> 5 -> 4 -> 2
    cout << "--- Test Case 1: Odd Length (N = 5) ---\n";
    ListNode* list1 = createList({1, 2, 3, 4, 5});
    cout << "Original: ";
    printList(list1);
    reorderList(list1);
    cout << "Reordered: ";
    printList(list1);
    freeList(list1);

    // Test Case 2: Even Length (10 -> 20 -> 30 -> 40 -> 50 -> 60)
    // Odd: 10 -> 30 -> 50
    // Even: 20 -> 40 -> 60 (Reversed: 60 -> 40 -> 20)
    // Expected Result: 10 -> 30 -> 50 -> 60 -> 40 -> 20
    cout << "\n--- Test Case 2: Even Length (N = 6) ---\n";
    ListNode* list2 = createList({10, 20, 30, 40, 50, 60});
    cout << "Original: ";
    printList(list2);
    reorderList(list2);
    cout << "Reordered: ";
    printList(list2);
    freeList(list2);

    // Test Case 3: Boundary Small Lists (N = 1, 2, 3)
    cout << "\n--- Test Case 3: Small Lists ---\n";
    ListNode* list3 = createList({1, 2, 3});
    // Odd: 1 -> 3, Even: 2 (Reversed: 2) -> Result: 1 -> 3 -> 2
    cout << "Original (N = 3): ";
    printList(list3);
    reorderList(list3);
    cout << "Reordered (N = 3): ";
    printList(list3);
    freeList(list3);

    ListNode* list2Nodes = createList({1, 2});
    cout << "Original (N = 2): ";
    printList(list2Nodes);
    reorderList(list2Nodes);
    cout << "Reordered (N = 2): ";
    printList(list2Nodes);
    freeList(list2Nodes);

    return 0;
}
