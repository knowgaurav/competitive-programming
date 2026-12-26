#include <bits/stdc++.h>
using namespace std;
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
struct TreeNode { int val; TreeNode *left, *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };
class Codec {
public:
  string encode(TreeNode *root) {
    if (!root)
      return "#";

    string res = to_string(root->val);
    res.append(",");

    res.append(encode(root->left));
    res.append(encode(root->right));

    return res;
  }

  // Encodes a tree to a single string.
  string serialize(TreeNode *root) { return encode(root); }

  TreeNode *decode(string &data) {
    if (data.size() == 0)
      return NULL;

    if (data[0] == '#') {
      data = data.substr(1);
      return NULL;
    }

    int i, currVal = 0;
    bool neg = false;

    for (i = 0; i < data.size(); i++) {
      if (data[i] == ',')
        break;
      else if (data[i] == '-')
        neg = true;
      else {
        currVal *= 10;
        currVal += (data[i] - '0');
      }
    }

    data = data.substr(i + 1);
    if (neg)
      currVal *= -1;

    TreeNode *res = new TreeNode(currVal);
    res->left = decode(data);
    res->right = decode(data);

    return res;
  }

  // Decodes your encoded data to tree.
  TreeNode *deserialize(string data) {
    if (data.size() <= 1)
      return NULL;
    return decode(data);
  }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));
