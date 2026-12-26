#include <bits/stdc++.h>

using namespace std;

struct Node {
  int val;
  Node *left, *right;
  Node(int x) : val(x), left(NULL), right(NULL) {}
};

int getSize(Node *root) {
  if (!root)
    return 0;
  return (1 + getSize(root->left) + getSize(root->right));
}

Node *getKthNode(Node *root, int &k) {
  if (!root)
    return NULL;

  Node *left = getKthNode(root->left, k);
  if (left)
    return left;

  k -= 1;
  if (k == 0)
    return root;

  Node *right = getKthNode(root->right, k);
  return right;
}

int getMedian(Node *root) {
  // Complete the function.
  int n = getSize(root);
  if (n == 0)
    return 0;

  int k = n / 2;

  if (n % 2) {
    k += 1;
    return getKthNode(root, k)->val;
  } else {
    int res = getKthNode(root, k)->val;
    k = n / 2 + 1;
    res += getKthNode(root, k)->val;
    return res / 2;
  }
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
    for (int i = 0; i < n; i++) {
      cin >> arr[i];
    }
    int ind = 0;
    cout << getMedian(getBinaryTree(arr, &ind)) << "\n";
  }
  return 0;
}
