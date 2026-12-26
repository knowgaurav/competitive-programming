#include <bits/stdc++.h>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

ListNode* get_middle(ListNode* start, ListNode* end) {
    ListNode* slow = start;
    ListNode* fast = start;

    while (fast != end && fast->next != end) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

ListNode* merge(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* curr = &dummy;

    while (l1 && l2) {
        if (l1->val < l2->val) {
            curr->next = l1;
            l1 = l1->next;
        } else {
            curr->next = l2;
            l2 = l2->next;
        }
        curr = curr->next;
    }

    curr->next = l1 ? l1 : l2;
    return dummy.next;
}

ListNode* helper(ListNode* head, ListNode* end) {
    if (head == end) {
        return head;
    }

    ListNode* mid = get_middle(head, end);
    ListNode* next_start = mid->next;
    mid->next = nullptr;

    ListNode* left = helper(head, mid);
    ListNode* right = helper(next_start, end);

    return merge(left, right);
}

ListNode* mergesort(ListNode* head) {
    if (!head || !head->next) {
        return head;
    }

    ListNode* end = head;
    while (end->next) {
        end = end->next;
    }

    return helper(head, end);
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

    head = mergesort(head);

    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << "\n";
    
    return 0;
}
