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
 * Approach 1: Single-Pointer In-Place Lookahead (Optimal & Idiomatic)
 * Time Complexity: O(N) where N is the number of nodes.
 * Space Complexity: O(1) auxiliary space.
 * 
 * Logic:
 * Because the list is sorted, all duplicate values are guaranteed to be contiguous.
 * For each node curr, inspect curr->next:
 * - If curr->val == curr->next->val, delete curr->next and rewire curr->next = curr->next->next.
 *   DO NOT advance curr yet, because the next node might ALSO be a duplicate!
 * - If curr->val != curr->next->val, advance curr = curr->next.
 */
ListNode* deleteDuplicates(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* curr = head;

    while (curr != nullptr && curr->next != nullptr) {
        if (curr->val == curr->next->val) {
            ListNode* duplicate = curr->next;
            curr->next = curr->next->next;
            delete duplicate; // Explicit heap cleanup in C++
        } else {
            curr = curr->next;
        }
    }

    return head;
}

/**
 * Approach 2: Nested Fast-Skip (User's Baseline)
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */
ListNode* deleteDuplicatesNested(ListNode* head) {
    ListNode* curr_node = head;

    while (curr_node) {
        ListNode* next_node = curr_node->next;

        while (next_node && next_node->val == curr_node->val) {
            curr_node->next = curr_node->next->next;
            delete next_node;
            next_node = curr_node->next;
        }

        curr_node = curr_node->next;
    }

    return head;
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
    head = deleteDuplicates(head);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "\n";

    return 0;
}
