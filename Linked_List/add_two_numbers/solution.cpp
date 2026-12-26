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
 * Approach 1: Unified Single-Loop Full Adder (Optimal & Idiomatic)
 * Time Complexity: O(max(N, M)) where N and M are the lengths of the two lists.
 * Space Complexity: O(max(N, M)) for the result list.
 * 
 * Logic:
 * Because digits are stored in REVERSE order (least significant digit at the head),
 * traversal naturally matches grade-school addition (left-to-right corresponds to ones, tens, hundreds).
 * A single loop condition `while (l1 || l2 || carry)` elegantly handles:
 * 1. Both lists having digits
 * 2. Unequal list lengths (one list finishes before the other)
 * 3. A lingering carry after both lists are exhausted (e.g., 99 + 1 = 100)
 */
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(0); // Stack-allocated sentinel dummy node (no heap leak)
    ListNode* curr = &dummy;
    int carry = 0;

    while (l1 != nullptr || l2 != nullptr || carry != 0) {
        int sum = carry;

        if (l1 != nullptr) {
            sum += l1->val;
            l1 = l1->next;
        }

        if (l2 != nullptr) {
            sum += l2->val;
            l2 = l2->next;
        }

        carry = sum / 10;
        curr->next = new ListNode(sum % 10);
        curr = curr->next;
    }

    return dummy.next;
}

/**
 * Approach 2: Multi-Pass Segmented Loop (User's Baseline)
 * Time Complexity: O(max(N, M))
 * Space Complexity: O(max(N, M))
 */
ListNode* addTwoNumbersSegmented(ListNode* n1, ListNode* n2) {
    ListNode* res = new ListNode();
    ListNode* curr = res;
    int carry = 0;

    while (n1 && n2) {
        int sum = n1->val + n2->val + carry;
        carry = sum / 10;
        curr->next = new ListNode(sum % 10);
        curr = curr->next;
        n1 = n1->next;
        n2 = n2->next;
    }

    while (n1) {
        int sum = n1->val + carry;
        carry = sum / 10;
        curr->next = new ListNode(sum % 10);
        curr = curr->next;
        n1 = n1->next;
    }

    while (n2) {
        int sum = n2->val + carry;
        carry = sum / 10;
        curr->next = new ListNode(sum % 10);
        curr = curr->next;
        n2 = n2->next;
    }

    if (carry) {
        curr->next = new ListNode(carry);
    }

    ListNode* actual_head = res->next;
    delete res; // Free dummy sentinel
    return actual_head;
}

/**
 * Helper to construct a linked list from a reversed digit string
 */
ListNode* GetList(const string &num) {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;

    // Digits are stored in reverse order in the linked list
    for (int i = (int)num.length() - 1; i >= 0; i--) {
        ListNode* temp = new ListNode(num[i] - '0');
        if (!head) {
            head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            tail = temp;
        }
    }
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string num1, num2;
    if (!(cin >> num1 >> num2)) return 0;

    ListNode* n1 = GetList(num1);
    ListNode* n2 = GetList(num2);

    ListNode* sum = addTwoNumbers(n1, n2);

    string ans = "";
    while (sum) {
        ans += to_string(sum->val);
        ListNode* temp = sum;
        sum = sum->next;
        delete temp;
    }

    // Since digits are in reverse order, reverse to display standard number
    reverse(ans.begin(), ans.end());
    cout << ans << "\n";

    return 0;
}
