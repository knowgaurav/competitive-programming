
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
  map<pair<int, int>, multiset<int>> mp;

  void helper(TreeNode *root, int row, int col) {
    if (!root)
      return;

    mp[{row, col}].insert(root->data);
    helper(root->left, row + 1, col - 1);
    helper(root->right, row + 1, col + 1);
  }

  vector<vector<int>> verticalTraversal(TreeNode *root) {
    // write code here.
    if (!root)
      return {{}};

    helper(root, 0, 0);

    int maxC = 0, minC = 1e9;
    for (auto it : mp) {
      maxC = max(maxC, it.first.second);
      minC = min(minC, it.first.second);
    }
    int len = maxC - minC + 1;
    vector<vector<int>> res(len, vector<int>());

    for (auto &it : mp) {
      int row = it.first.first;
      int col = it.first.second;
      int idx = col + abs(minC);

      for (auto it = mp[{row, col}].begin(); it != mp[{row, col}].end(); it++) {
        res[idx].push_back(*it);
      }
    }

    return res;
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
  string tr;
  cin >> tr;
  Solution sol;
  auto root = deserialize(tr);
  auto ans = sol.verticalTraversal(root);
  for (auto x : ans) {
    for (auto y : x)
      cout << y << " ";
    cout << endl;
  }
  cout << endl;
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
