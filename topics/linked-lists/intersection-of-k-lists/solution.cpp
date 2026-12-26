// ============================================================================
// Divide and Conquer (Tournament Tree) with 2-Pointer Swap
// ----------------------------------------------------------------------------
// Strategy:
// 1. Core 2-List Primitive (getTwoIntersectionNode):
//    - Two pointers switch heads upon reaching end of list.
//    - Both pointers traverse exactly (lenA + lenB) distance to synchronize at intersection.
//    - O(1) strictly auxiliary space.
// 2. Divide and Conquer (mergeLists):
//    - Recursively splits K lists into halves, finding intersections of left and right subsets.
//    - Combines results bottom-up in O(log K) recursion tree depth.
// Time Complexity:  O(K * N)
// Auxiliary Space:  O(log K) call stack frames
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

// Two-Pointer Intersection Finder for 2 lists (O(1) Auxiliary Space)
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

// Entry point for K lists intersection using Divide and Conquer
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    if(lists.empty()) {
        return NULL;
    }
    
    return mergeLists(lists, 0, (int)lists.size() - 1);
}

// Utility: Builds K linked lists with shared confluent nodes from 2D array input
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
