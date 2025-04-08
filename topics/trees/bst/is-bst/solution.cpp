
#include <bits/stdc++.h>

using namespace std;

struct Node {
  int val;
  Node *left, *right;
  Node(int x) : val(x), left(NULL), right(NULL) {}
};

#define F first
#define S second

bool flag;

// min, max values
pair<int, int> helper(Node *root) {
  if (!root->left && !root->right)
    return {root->val, root->val};

  pair<int, int> leftRes = {1e9, -1e9};
  if (root->left)
    leftRes = helper(root->left);
  pair<int, int> rightRes = {1e9, -1e9};
  if (root->right)
    rightRes = helper(root->right);

  if (root->val <= leftRes.S || root->val >= rightRes.F) {
    flag = false;
  }

  return {min(root->val, leftRes.F), max(root->val, rightRes.S)};
}

bool isBst(Node *root) {
  // Complete the function
  flag = true;
  if (root)
    helper(root);
  return flag;
}

Node *getBinaryTree(vector<int> &num, int *ind) {
  if (num[*ind] == -1)
    return NULL;
  Node *node = new Node(num[*ind]);
  (*ind)++;
  node->left = getBinaryTree(num, ind);
  (*ind)++;
  node->right = getBinaryTree(num, ind);
  return node;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    assert(n <= 1000000);
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
      cin >> arr[i];
    int ind = 0;
    Node *tree = getBinaryTree(arr, &ind);
    if (isBst(tree)) {
      cout << "yes\n";
    } else {
      cout << "no\n";
    }
  }
  return 0;
}
