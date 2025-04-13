
#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;
  TreeNode(int x) {
    this->data = x;
    this->left = nullptr;
    this->right = nullptr;
  }
};

class Solution {
public:
  typedef pair<int, int> pii;

  vector<int> smallestRange(vector<vector<int>> &nums) {
    int k = nums.size();
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    int currMax = -1e9;

    for (int i = 0; i < k; i++) {
      pq.push({nums[i][0], i});
      currMax = max(currMax, nums[i][0]);
    }

    vector<int> processed(k, 0);
    vector<int> res = {(int)-1e9, (int)1e9};

    while (!pq.empty()) {
      pii curr = pq.top();
      pq.pop();
      int currNum = curr.first;
      int currRow = curr.second;
      int nextCol = ++processed[currRow];

      if (currMax - currNum < res[1] - res[0]) {
        res[0] = currNum;
        res[1] = currMax;
      }

      if (nextCol == nums[currRow].size())
        break;

      pq.push({nums[currRow][nextCol], currRow});
      currMax = max(currMax, nums[currRow][nextCol]);
    }

    return res;
  }

  pair<int, int> shortestRangeBST(TreeNode *root) {
    // write code here.
    vector<vector<int>> nums;

    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty()) {
      int sz = q.size();
      vector<int> lvl;

      while (sz--) {
        TreeNode *curr = q.front();
        q.pop();

        if (curr->left)
          q.push(curr->left);
        if (curr->right)
          q.push(curr->right);

        lvl.push_back(curr->data);
      }

      nums.push_back(lvl);
    }

    vector<int> res = smallestRange(nums);
    return {res[0], res[1]};
  }
};

TreeNode *deserialize(string data) {
  if (data.size() == 0)
    return nullptr;
  vector<string> dat;
  string t;
  for (auto c : data) {
    if (c == ',') {
      dat.push_back(t);
      t.clear();
    } else
      t.push_back(c);
  }
  dat.push_back(t);
  int i = 0;
  queue<TreeNode *> q;
  TreeNode *root = new TreeNode(stoll(dat[0]));
  q.push(root);
  auto cur = root;
  i++;
  while (!q.empty()) {
    auto x = q.front();
    q.pop();
    if (dat[i] != "x") {
      x->left = new TreeNode(stoll(dat[i]));
      q.push(x->left);
    }
    i++;
    if (dat[i] != "x") {
      x->right = new TreeNode(stoll(dat[i]));
      q.push(x->right);
    }
    i++;
  }
  return root;
}

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;
  auto root = deserialize(s);
  Solution sol;
  auto ans = sol.shortestRangeBST(root);
  cout << ans.first << " " << ans.second << endl;
}
int main() {
  ios_base ::sync_with_stdio(0);
  cin.tie(nullptr);
  cout.tie(nullptr);

#ifdef Mastermind_
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);
#endif
  int t = 1;
  // int i = 1;
  cin >> t;
  while (t--) {
    // cout << "Case #" << i << ": ";
    solve();
    // i++;
  }
  return 0;
}
