#include <bits/stdc++.h>

using namespace std;

// Definition for singly-linked list node.
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// Core Primitive: Two-pointer swap technique to find the intersection node of 2 lists.
// Time Complexity:  O(L1 + L2)
// Auxiliary Space:  O(1)
// If lists merge, both pointers meet at the confluence node after swapping heads.
// If disjoint, both hit NULL simultaneously after traversing (len1 + len2) nodes.
ListNode *getTwoIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode* l1 = headA, *l2 = headB;
    while(l1 != l2) {
        l1 = (l1 == NULL) ? headB : l1->next;
        l2 = (l2 == NULL) ? headA : l2->next;
    }
    return l1;
}

// Divide and Conquer (Tournament-Tree Reduction):
// Recursively partitions K lists into two halves until single lists remain,
// then pairwise merges/intersects them back up.
// Recurrence: T(K) = 2*T(K/2) + O(N) -> Total Time: O(K * N)
// Recursion depth: O(log K) stack frames.
ListNode* mergeLists(vector<ListNode*>& lists, int l, int r) {
    if (l == r) {
        return lists[l];
    }
    
    int mid = (l + r) / 2;
    
    ListNode* head1 = mergeLists(lists, l, mid);
    ListNode* head2 = mergeLists(lists, mid + 1, r);
    
    return getTwoIntersectionNode(head1, head2);
}

// Master caller for K lists intersection using Divide and Conquer.
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    if(lists.empty()) {
        return NULL;
    }
    
    return mergeLists(lists, 0, (int)lists.size() - 1);
}

// Utility: Builds K linked lists with shared nodes from input 2D array.
// Uses a map (value -> ListNode*) to identify shared confluence nodes across lists.
// Once an existing node is encountered, links to it and terminates the branch.
vector<ListNode*> GetList(vector<vector<int>> &num, int K) {
    vector<ListNode*> head(K), cur(K);

    for(int i = 0; i < K; i++) {
        head[i] = NULL;
        cur[i] = NULL;
    }

    map <int,ListNode*> M;

    for(int i = 0; i < K; i++) {
        for(int u : num[i]) {
            if(M.find(u) != M.end()) {
                if(!head[i]) {
                    head[i] = M[u];
                    cur[i] = head[i];
                }
                else {
                    cur[i]->next = M[u]; 
                    cur[i] = cur[i]->next;
                }
                break;
            }
            else {
                ListNode* temp = new ListNode(u);
                if(!head[i]) {
                    head[i] = temp;
                    cur[i] = head[i];
                }
                else {
                    cur[i]->next = temp;
                    cur[i] = cur[i]->next;
                }
                M[u] = temp;
            }
        }
    }
    return head;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int K;
    cin >> K;

    vector<vector<int>> num(K);

    for(int i = 0; i < K; i++) {
        int n;
        cin >> n;
        for(int j = 0; j < n; j++) {
            int x;
            cin >> x;

            num[i].push_back(x);
        }
    }

    vector<ListNode*> head = GetList(num, K);

    ListNode* ans = getKIntersectionNode(head);

    if(ans) cout << ans->val << "\n";
    else cout << "-1\n";

    return 0;
}

// ============================================================================
// Optimal Approach (Divide and Conquer Tournament Tree)
// ============================================================================

#include <bits/stdc++.h>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// Two-Pointer Intersection Finder for 2 lists (O(N) Time, O(1) Space)
ListNode *getTwoIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode* l1 = headA, *l2 = headB;
    while(l1 != l2) {
        l1 = (l1 == NULL) ? headB : l1->next;
        l2 = (l2 == NULL) ? headA : l2->next;
    }
    return l1;
}

// Tournament-tree reduction across K lists
ListNode* mergeLists(vector<ListNode*>& lists, int l, int r) {
    if (l == r) {
        return lists[l];
    }
    
    int mid = (l + r) / 2;
    
    ListNode* head1 = mergeLists(lists, l, mid);
    ListNode* head2 = mergeLists(lists, mid + 1, r);
    
    return getTwoIntersectionNode(head1, head2);
}

// Entry point: Divide and conquer over list range [0, K-1]
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    if(lists.empty()) {
        return NULL;
    }
    
    return mergeLists(lists, 0, (int)lists.size() - 1);
}

// Confluent list constructor
vector<ListNode*> GetList(vector<vector<int>> &num, int K) {
    vector<ListNode*> head(K), cur(K);

    for(int i = 0; i < K; i++) {
        head[i] = NULL;
        cur[i] = NULL;
    }

    map <int,ListNode*> M;

    for(int i = 0; i < K; i++) {
        for(int u : num[i]) {
            if(M.find(u) != M.end()) {
                if(!head[i]) {
                    head[i] = M[u];
                    cur[i] = head[i];
                }
                else {
                    cur[i]->next = M[u]; 
                    cur[i] = cur[i]->next;
                }
                break;
            }
            else {
                ListNode* temp = new ListNode(u);
                if(!head[i]) {
                    head[i] = temp;
                    cur[i] = head[i];
                }
                else {
                    cur[i]->next = temp;
                    cur[i] = cur[i]->next;
                }
                M[u] = temp;
            }
        }
    }
    return head;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int K;
    cin >> K;

    vector<vector<int>> num(K);

    for(int i = 0; i < K; i++) {
        int n;
        cin >> n;
        for(int j = 0; j < n; j++) {
            int x;
            cin >> x;

            num[i].push_back(x);
        }
    }

    vector<ListNode*> head = GetList(num, K);

    ListNode* ans = getKIntersectionNode(head);

    if(ans) cout << ans->val << "\n";
    else cout << "-1\n";

    return 0;
}
