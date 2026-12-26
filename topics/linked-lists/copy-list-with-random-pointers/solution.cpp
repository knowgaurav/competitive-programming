#include <bits/stdc++.h>

using namespace std;

// Definition for a Node with a next and random pointer.
struct ListNode {
    int val;
    ListNode *next;
    ListNode *random;
    ListNode() : val(0), next(nullptr), random(nullptr) {}
    ListNode(int x) : val(x), next(nullptr), random(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next), random(nullptr) {}
    ListNode(int x, ListNode *next, ListNode *random) : val(x), next(next), random(random) {}
};

/**
 * Copies a linked list with next and random pointers in O(1) auxiliary space
 * using the three-pass node interweaving technique.
 */
ListNode* copyRandomList(ListNode* head) {
    // Complete the function
    if(!head) return head;

    ListNode* curr = head;

    // -------------------------------------------------------------------------
    // PASS 1: Create clone nodes and interweave them directly after original nodes.
    // Original: A -> B -> C
    // Weaved:   A -> A' -> B -> B' -> C -> C'
    // -------------------------------------------------------------------------
    while(curr){
        ListNode* temp = new ListNode(curr->val);
        temp->next = curr->next;
        curr->next = temp;

        curr = temp->next;
    }

    curr = head;

    // -------------------------------------------------------------------------
    // PASS 2: Assign random pointers for the cloned nodes.
    // Because each clone node is curr->next, its random target clone is curr->random->next!
    // -------------------------------------------------------------------------
    while(curr){
        ListNode* temp = curr->next;
        temp->random = curr->random ? curr->random->next : nullptr;
        curr = curr->next->next;
    }

    curr = head;
    head = curr->next;

    // -------------------------------------------------------------------------
    // PASS 3: Unweave the copied list from the original list.
    // Relink copy nodes together and deallocate original nodes.
    // -------------------------------------------------------------------------
    while(curr){
        ListNode* temp = curr;
        ListNode* temp2 = curr->next->next;

        if(curr->next->next)
            curr->next->next = curr->next->next->next;

        curr = temp2;
        delete temp;
    }

    return head;
}

// Helper to construct a linked list with random pointers from index pairs
ListNode* GetList(vector<pair<int,int>> &num) {
    int n = (int)num.size();
    vector<ListNode*> copy(n);

    ListNode* head = NULL;
    ListNode* cur = NULL;

    for(int i = 0; i < n; i++) {
        ListNode* temp = new ListNode(num[i].first);
        copy[i] = temp;
        if(!head) {
            head = temp;
            cur = temp;
        }
        else {
            cur->next = temp;
            cur = cur->next;
        }
    }

    for(int i = 0; i < n; i++) {
        if(num[i].second == -1) continue;
        copy[i]->random = copy[num[i].second];
    }

    return head;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n;
    cin >> n;

    vector<pair<int,int>> num(n);

    for(int i = 0; i < n; i++) {
        cin >> num[i].first >> num[i].second;
    }

    ListNode* head = GetList(num);

    ListNode* ans = copyRandomList(head);

    while(ans) {
        cout << ans->val << " ";
        if(ans->random) cout << ans->random->val << "\n";
        else cout << "-1\n";
        ans = ans->next;
    }
    
    return 0;
}
