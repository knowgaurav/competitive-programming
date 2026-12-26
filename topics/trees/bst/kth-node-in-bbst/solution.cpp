#include <bits/stdc++.h>

using namespace std;

struct Node {
  int val, leftSz, rightSz;
  Node *left, *right;
  bool szSet;
  Node(int x)
      : val(x), left(NULL), right(NULL), leftSz(0), rightSz(0), szSet(false) {}
};

int setSz(Node *node) {
  if (!node)
    return 0;

  node->leftSz = setSz(node->left);
  node->rightSz = setSz(node->right);
  node->szSet = true;

  return 1 + node->leftSz + node->rightSz;
}

Node *getKthNode(Node *root, int K) {
  if (!root)
    return NULL;

  if (root->leftSz + 1 == K)
    return root;
  else if (K <= root->leftSz)
    return getKthNode(root->left, K);
  else
    return getKthNode(root->right, K - root->leftSz - 1);
}

int getKthElement(Node *node, int k) {
  // Complete the function
  if (!node->szSet)
    setSz(node);

  Node *res = getKthNode(node, k);
  return res ? res->val : 0;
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
    int n, q;
    cin >> n >> q;
    assert(n <= 1000000);
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
      cin >> arr[i];
    }
    int ind = 0;
    Node *tree = getBinaryTree(arr, &ind);

    for (int i = 0; i < q; i++) {
      int k;
      cin >> k;
      cout << getKthElement(tree, k) << " ";
    }
    cout << "\n";
  }
  return 0;
}
