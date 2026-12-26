#include <iostream>
#include <vector>
#include <queue>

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
// Approach 1: Min-Heap / Priority Queue
// Time Complexity:  O(N * log K) where N = total nodes, K = number of lists
// Space Complexity: O(K) auxiliary space for the heap
// ============================================================================
struct CompareNode {
    bool operator()(const ListNode* a, const ListNode* b) const {
        return a->val > b->val; // Min-heap: smallest element on top
    }
};

ListNode* mergeKLists_MinHeap(const vector<ListNode*>& lists) {
    priority_queue<ListNode*, vector<ListNode*>, CompareNode> pq;

    // Push the head of each non-empty list
    for (ListNode* head : lists) {
        if (head != nullptr) {
            pq.push(head);
        }
    }

    ListNode dummy(0); // Stack-allocated sentinel dummy
    ListNode* curr = &dummy;

    while (!pq.empty()) {
        ListNode* smallest = pq.top();
        pq.pop();

        curr->next = smallest;
        curr = curr->next;

        if (smallest->next != nullptr) {
            pq.push(smallest->next);
        }
    }

    return dummy.next;
}

// ============================================================================
// Approach 2: Divide and Conquer (Recursive & Iterative)
// Time Complexity:  O(N * log K)
// Space Complexity: O(log K) recursion stack (or O(1) iterative)
// ============================================================================
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* curr = &dummy;

    while (l1 != nullptr && l2 != nullptr) {
        if (l1->val <= l2->val) {
            curr->next = l1;
            l1 = l1->next;
        } else {
            curr->next = l2;
            l2 = l2->next;
        }
        curr = curr->next;
    }

    // Splice remaining nodes in O(1)
    curr->next = (l1 != nullptr) ? l1 : l2;

    return dummy.next;
}

ListNode* mergeKListsDivideAndConquerHelper(vector<ListNode*>& lists, int left, int right) {
    if (left > right) return nullptr;
    if (left == right) return lists[left];

    int mid = left + (right - left) / 2;
    ListNode* l1 = mergeKListsDivideAndConquerHelper(lists, left, mid);
    ListNode* l2 = mergeKListsDivideAndConquerHelper(lists, mid + 1, right);

    return mergeTwoLists(l1, l2);
}

ListNode* mergeKLists_DivideAndConquer(vector<ListNode*> lists) {
    if (lists.empty()) return nullptr;
    return mergeKListsDivideAndConquerHelper(lists, 0, (int)lists.size() - 1);
}

// Iterative Divide and Conquer (Optimal O(1) Auxiliary Space)
ListNode* mergeKLists_IterativeDivideAndConquer(vector<ListNode*> lists) {
    if (lists.empty()) return nullptr;

    int interval = 1;
    int k = lists.size();

    while (interval < k) {
        for (int i = 0; i + interval < k; i += interval * 2) {
            lists[i] = mergeTwoLists(lists[i], lists[i + interval]);
        }
        interval *= 2;
    }

    return lists[0];
}

// Standard LeetCode entry point
ListNode* mergeKLists(vector<ListNode*>& lists) {
    return mergeKLists_MinHeap(lists);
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

    // Test Case:
    // List 1: 1 -> 4 -> 5
    // List 2: 1 -> 3 -> 4
    // List 3: 2 -> 6
    vector<ListNode*> lists1 = {
        createList({1, 4, 5}),
        createList({1, 3, 4}),
        createList({2, 6})
    };

    cout << "--- Approach 1: Min-Heap ---\n";
    ListNode* merged1 = mergeKLists_MinHeap(lists1);
    cout << "Merged List: ";
    printList(merged1);
    freeList(merged1);

    // Test Case with Divide and Conquer:
    vector<ListNode*> lists2 = {
        createList({1, 4, 5}),
        createList({1, 3, 4}),
        createList({2, 6})
    };

    cout << "\n--- Approach 2: Divide & Conquer ---\n";
    ListNode* merged2 = mergeKLists_DivideAndConquer(lists2);
    cout << "Merged List: ";
    printList(merged2);
    freeList(merged2);

    // Test Case with Iterative Divide and Conquer:
    vector<ListNode*> lists3 = {
        createList({1, 4, 5}),
        createList({1, 3, 4}),
        createList({2, 6})
    };

    cout << "\n--- Approach 3: Iterative O(1) Space D&C ---\n";
    ListNode* merged3 = mergeKLists_IterativeDivideAndConquer(lists3);
    cout << "Merged List: ";
    printList(merged3);
    freeList(merged3);

    // Edge Cases:
    cout << "\n--- Edge Cases ---\n";
    vector<ListNode*> emptyLists;
    cout << "Empty vector of lists: " << (mergeKLists(emptyLists) == nullptr ? "nullptr (Correct)" : "Failed") << "\n";

    vector<ListNode*> listOfEmpty = {nullptr, nullptr};
    cout << "Vector of empty list heads: " << (mergeKLists(listOfEmpty) == nullptr ? "nullptr (Correct)" : "Failed") << "\n";

    return 0;
}
