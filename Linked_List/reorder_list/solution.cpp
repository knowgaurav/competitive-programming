#include <bits/stdc++.h>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

/**
 * Optimal Solution: O(N) Time, O(1) Auxiliary Space
 * 3-Step Strategy:
 *   1. Find the middle node using Slow & Fast pointers (Floyd's Tortoise & Hare).
 *   2. Split and reverse the second half of the linked list.
 *   3. Interleave/merge the first half and the reversed second half node-by-node.
 */
void reorderList(ListNode* head) {
    if (!head || !head->next || !head->next->next) {
        return;
    }

    // Step 1: Find the middle node
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Step 2: Split and reverse the second half
    ListNode* prev = nullptr;
    ListNode* curr = slow->next;
    slow->next = nullptr; // Disconnect the two halves

    while (curr) {
        ListNode* nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }

    // Step 3: Interleave first half (head) and reversed second half (prev)
    ListNode* first = head;
    ListNode* second = prev;
    while (second) {
        ListNode* temp1 = first->next;
        ListNode* temp2 = second->next;

        first->next = second;
        second->next = temp1;

        first = temp1;
        second = temp2;
    }
}

/**
 * Alternative Solution: O(N) Time, O(N) Extra Space (Vector of pointers)
 * Easy to implement in an interview before pivoting to the O(1) space approach.
 */
void reorderListVectorApproach(ListNode* head) {
    if (!head || !head->next) return;

    vector<ListNode*> nodes;
    ListNode* curr = head;
    while (curr) {
        nodes.push_back(curr);
        curr = curr->next;
    }

    int i = 0, j = (int)nodes.size() - 1;
    ListNode dummy(0);
    curr = &dummy;

    while (i < j) {
        curr->next = nodes[i++];
        curr = curr->next;

        curr->next = nodes[j--];
        curr = curr->next;
    }

    if (i == j) {
        curr->next = nodes[i++];
        curr = curr->next;
    }

    curr->next = nullptr;
}

ListNode* GetList(vector<int> &num) {
    ListNode* head = nullptr;

    if (num.empty()) {
        return head;
    }

    ListNode* cur = head;
    
    for (int i = 0; i < (int)num.size(); i++) {
        ListNode* temp = new ListNode(num[i]);
        if (!cur) {
            cur = temp;
            head = cur;
        } else {
            cur->next = temp;
            cur = temp;
        }
    }
    
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> num;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        num.push_back(x);
    }

    ListNode* head = GetList(num);

    reorderList(head);

    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << "\n";
    
    return 0;
}
