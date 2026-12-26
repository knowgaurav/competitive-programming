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
 * Optimal Solution: Circular Ring Transformation
 * Time Complexity: O(N) where N is the number of nodes (at most 2 passes)
 * Space Complexity: O(1) auxiliary space (pointer rewiring only)
 */
ListNode* rotateList(ListNode* head, int K) {
    // Edge case 1: Empty list, single node, or no rotation requested
    if (!head || !head->next || K == 0) {
        return head;
    }

    // Step 1: Traverse to the tail and compute the list length
    ListNode* tail = head;
    int len = 1;
    while (tail->next != nullptr) {
        tail = tail->next;
        len++;
    }

    // Step 2: Normalize K using modulo
    K %= len;
    if (K == 0) {
        return head; // Full cycles bring list back to original configuration
    }

    // Step 3: Turn the singly-linked list into a circular ring
    tail->next = head;

    // Step 4: Find the new tail at position (len - K - 1) from the current head
    // (len - K steps from the old tail)
    int steps_to_new_tail = len - K - 1;
    ListNode* new_tail = head;
    while (steps_to_new_tail > 0) {
        new_tail = new_tail->next;
        steps_to_new_tail--;
    }

    // Step 5: Sever the ring to establish the new head and tail
    ListNode* new_head = new_tail->next;
    new_tail->next = nullptr;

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

    int K;
    cin >> K;

    ListNode* head = GetList(num);
    head = rotateList(head, K);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        head = head->next;
    }
    cout << "\n";

    return 0;
}
