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
 * Approach 1: Optimal Iterative Lookahead & Reversal (FAANG Gold Standard - LeetCode 25)
 * Time Complexity: O(N) where N is the total number of nodes. Each node visited at most twice.
 * Space Complexity: O(1) auxiliary space (pure pointer rewiring).
 * 
 * Contract:
 * - Reverses nodes in groups of K.
 * - If fewer than K nodes remain at the end, they are LEFT UNTOUCHED (standard FAANG contract).
 */
ListNode* reverseKGroup(ListNode* head, int k) {
    if (!head || k <= 1) return head;

    ListNode dummy(0);
    dummy.next = head;
    ListNode* prevGroup = &dummy;

    while (true) {
        // Step 1: Look ahead k steps to check if a full group of size k exists
        ListNode* kthNode = prevGroup;
        for (int i = 0; i < k && kthNode != nullptr; i++) {
            kthNode = kthNode->next;
        }

        // If fewer than k nodes remain, leave them untouched and terminate
        if (kthNode == nullptr) {
            break;
        }

        // Step 2: Cache boundaries for the current group
        ListNode* nextGroup = kthNode->next;
        ListNode* curr = prevGroup->next;
        ListNode* prev = nextGroup; // Setting prev to nextGroup automatically connects group tail!

        // Step 3: Invert links within the k-group
        while (curr != nextGroup) {
            ListNode* temp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = temp;
        }

        // Step 4: Connect previous group's tail to new head of this reversed group
        ListNode* newGroupTail = prevGroup->next; // The original start is now the tail
        prevGroup->next = kthNode;               // kthNode is now the head
        prevGroup = newGroupTail;                // Advance prevGroup for next iteration
    }

    return dummy.next;
}

/**
 * Approach 2: Complete Reversal Variant (Reverses remaining < K nodes too)
 * Matches the user's initial code behavior where trailing partial groups are also inverted.
 */
ListNode* reverseKGroupReverseRemainder(ListNode* head, int k) {
    if (!head || k <= 1) return head;

    ListNode dummy(0);
    dummy.next = head;
    ListNode* prevGroup = &dummy;
    ListNode* curr = head;

    while (curr) {
        // Find end of current group (at most k nodes)
        ListNode* groupStart = curr;
        ListNode* groupEnd = curr;
        int count = 1;
        while (count < k && groupEnd->next) {
            groupEnd = groupEnd->next;
            count++;
        }

        ListNode* nextGroup = groupEnd->next;

        // Invert the group [groupStart .. groupEnd]
        ListNode* prev = nextGroup;
        ListNode* p = groupStart;
        while (p != nextGroup) {
            ListNode* temp = p->next;
            p->next = prev;
            prev = p;
            p = temp;
        }

        prevGroup->next = groupEnd;
        prevGroup = groupStart;
        curr = nextGroup;
    }

    return dummy.next;
}

/**
 * Approach 3: Recursive Segment Reversal (User's Baseline)
 * Time Complexity: O(N)
 * Space Complexity: O(K) call stack per group.
 */
ListNode* reverse_list_recursive(ListNode *start, ListNode *end) {
    if (start == end) return start;
    if (!start || !start->next) return start;

    ListNode *new_head = reverse_list_recursive(start->next, end);
    start->next->next = start;
    start->next = nullptr;

    return new_head;
}

ListNode* reverseListUserBaseline(ListNode* head, int K) {
    ListNode* res = nullptr;
    ListNode* curr_start = head;
    ListNode* prev_end = nullptr;

    while (curr_start) {
        ListNode* curr_end = curr_start;

        for (int i = 0; i < K - 1 && curr_end->next; i++) {
            curr_end = curr_end->next;
        }

        ListNode* next_start = curr_end->next;
        ListNode *temp = reverse_list_recursive(curr_start, curr_end);

        if (res == nullptr) {
            res = temp;
        }

        if (prev_end) {
            prev_end->next = temp;
        }

        prev_end = curr_start;
        curr_start = next_start;
    }

    return res;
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
    if (!(cin >> K)) return 0;

    ListNode* head = GetList(num);

    // Call Approach 2 to preserve the user's I/O test behavior,
    // or Approach 1 for LeetCode 25 standard.
    head = reverseKGroupReverseRemainder(head, K);

    while (head) {
        cout << head->val << (head->next ? " " : "");
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "\n";

    return 0;
}
