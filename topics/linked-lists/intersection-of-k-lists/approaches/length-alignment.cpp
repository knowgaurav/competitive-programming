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

// ============================================================================
// Approach 1: Length Alignment & Lockstep Scan
// ----------------------------------------------------------------------------
// Strategy:
// 1. Traverse all K lists to determine each list's length and find min_len.
// 2. Since any common intersection tail shared by ALL K lists can be at most
//    min_len nodes long, advance pointers of longer lists forward by (len[i] - min_len).
// 3. March all lists in lockstep, checking when all K lists coincide.
// Time Complexity:  O(K * N) where N is the maximum list length
// Auxiliary Space:  O(K) for storing list lengths
// ============================================================================
ListNode* getKIntersectionNode(vector<ListNode*>& lists) {
    // Complete the function
    int N = lists.size();
    vector<int> len(N, 0);
    int min_len = INT_MAX;

    // Step 1: Compute length of each list and identify the shortest list length
    for(int i=0; i<N; i++){
        ListNode* curr = lists[i];

        while(curr){
            len[i] += 1;
            curr = curr->next;
        }

        min_len = min(min_len, len[i]);
    }

    // Step 2: Fast-forward longer lists so all lists have equal remaining length (min_len)
    for(int i=0; i<N; i++){
        int move_req = len[i] - min_len;

        while(move_req--){
            lists[i] = lists[i]->next;
        }
    }

    // Step 3: Advance all lists forward simultaneously and compare values/nodes
    ListNode* curr = lists[0];

    while(curr){
        int count = 1;

        // Check if all other (N - 1) lists match at the current aligned position
        for(int i=1; i<N; i++){
            if(curr->val == lists[i]->val){
                count += 1;
            }

            lists[i] = lists[i]->next;
        }

        // If all N lists agree on the current node, intersection found
        if(count == N){
            return curr;
        }

        curr = curr->next;
    }

    return nullptr;
}

// Utility: Builds K linked lists with shared confluent nodes from 2D array input.
// Re-uses existing nodes when an already-encountered value is seen.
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
