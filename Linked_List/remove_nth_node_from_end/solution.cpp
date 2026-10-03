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
 * Approach 1: Optimal One-Pass Two-Pointer (Fast & Slow) with Dummy Sentinel Node
 * 
 * Time Complexity: O(L) where L is the number of nodes in the list.
 * Space Complexity: O(1) auxiliary space (pointer manipulation only).
 * 
 * Invariant: By maintaining a gap of (N + 1) nodes between fast and slow,
 * when fast reaches nullptr, slow will be positioned exactly on the node
 * IMMEDIATELY PRECEDING the node to be removed.
 */
ListNode* removeNthFromEnd(ListNode* head, int N) {
    if (!head || N <= 0) return head;

    // Dummy sentinel node to handle edge case of deleting head cleanly
    ListNode* dummy = new ListNode(0, head);
    ListNode* fast = dummy;
    ListNode* slow = dummy;

    // Advance fast pointer N + 1 steps forward to create the required lead gap
    for (int i = 0; i <= N; i++) {
        if (!fast) {
            // N exceeds list length; clean up and return original head
            ListNode* actual_head = dummy->next;
            delete dummy;
            return actual_head;
        }
        fast = fast->next;
    }

    // Move both pointers forward in lockstep until fast reaches the end
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }

    // slow is now standing right before the target node
    ListNode* node_to_delete = slow->next;
    slow->next = node_to_delete->next;

    // Free allocated heap memory for the removed node
    delete node_to_delete;

    ListNode* new_head = dummy->next;
    delete dummy; // Clean up sentinel node
    return new_head;
}

/**
 * Approach 2: Two-Pass Length Calculation (Baseline)
 * Time Complexity: O(L) [Pass 1: count L; Pass 2: advance L - N steps]
 * Space Complexity: O(1)
 */
ListNode* removeNthFromEndTwoPass(ListNode* head, int N) {
    ListNode* curr_node = head;
    int len = 0;

    while (curr_node) {
        curr_node = curr_node->next;
        len++;
    }

    int nth_from_begin = len - N + 1;
    if (nth_from_begin <= 0) return head;

    ListNode* prev = nullptr;
    curr_node = head;

    while (nth_from_begin > 1) {
        prev = curr_node;
        curr_node = curr_node->next;
        nth_from_begin--;
    }

    if (prev) {
        prev->next = curr_node->next;
    } else {
        head = curr_node->next;
    }

    delete curr_node;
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

    int N;
    if (!(cin >> N)) return 0;

    ListNode* head = GetList(num);
    head = removeNthFromEnd(head, N);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "\n";

    return 0;
}
