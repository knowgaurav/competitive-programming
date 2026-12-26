#include <bits/stdc++.h>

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

/**
 * Approach 1: Iterative Three-Pointer (Gold Standard)
 * Time Complexity: O(N) where N is the number of nodes.
 * Space Complexity: O(1) auxiliary space (no stack frames, no allocations).
 * 
 * Invariant:
 * At any step, 'prev' is the head of the already-reversed prefix,
 * and 'curr' is the head of the remaining unreversed suffix.
 */
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* next_node = curr->next; // Save next node before severing
        curr->next = prev;               // Invert the forward arrow to point backward
        prev = curr;                     // Move prev forward to current
        curr = next_node;                // Move curr forward to saved next
    }

    return prev; // 'prev' now sits on the original tail, which is the new head
}

/**
 * Approach 2: Recursive Unwinding (User's Baseline)
 * Time Complexity: O(N)
 * Space Complexity: O(N) auxiliary call-stack frames.
 * 
 * Logic:
 * Recurse all the way down to the tail (which becomes new_head).
 * During stack unwinding, make head's successor point back to head:
 *   head->next->next = head;
 *   head->next = nullptr; // Sever old forward link to prevent 2-node cycle
 */
ListNode* reverseListRecursive(ListNode* head) {
    if (!head || !head->next) {
        return head;
    }

    ListNode* new_head = reverseListRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;

    return new_head;
}

/**
 * Helper to construct a linked list from a vector
 */
ListNode* GetList(const vector<int> &num) {
    if (num.empty()) return nullptr;

    ListNode* head = new ListNode(num[0]);
    ListNode* cur = head;
    for (size_t i = 1; i < num.size(); i++) {
        cur->next = new ListNode(num[i]);
        cur = cur->next;
    }
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> num(n);
    for (int i = 0; i < n; i++) {
        cin >> num[i];
    }

    ListNode* head = GetList(num);
    head = reverseList(head);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "\n";

    return 0;
}
