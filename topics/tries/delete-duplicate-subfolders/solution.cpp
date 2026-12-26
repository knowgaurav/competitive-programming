#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
  struct TrieNode {
    string folderName;
    bool isIdentical;
    map<string, TrieNode *> children;

    TrieNode(string s) {
      folderName = s;
      isIdentical = false;
    }
  };

  struct Trie {
    TrieNode *root;
    map<string, TrieNode *> mark;
    vector<vector<string>> res;

    Trie() { root = new TrieNode("/"); }

    void insert(vector<string> &path) {
      TrieNode *curr = root;

      for (auto &p : path) {
        if (curr->children.find(p) == curr->children.end()) {
          curr->children[p] = new TrieNode(p);
        }

        curr = curr->children[p];
      }
    }

    void removeDuplicates() {
      TrieNode *curr = root;
      removeDuplicatesHelper(curr);
    }

    string removeDuplicatesHelper(TrieNode *root) {
      string subFolders = "";
      for (auto &child : root->children) {
        subFolders += removeDuplicatesHelper(child.second);
      }

      if (subFolders.size()) {
        if (mark.count(subFolders)) {
          mark[subFolders]->isIdentical = true;
          root->isIdentical = true;
        } else {
          mark[subFolders] = root;
        }
      }

      return "[" + root->folderName + subFolders + "]";
    }

    void dfs(TrieNode *root, vector<string> &path) {
      if (root->isIdentical)
        return;

      path.push_back(root->folderName);
      res.push_back(path);

      for (auto &child : root->children) {
        dfs(child.second, path);
      }

      path.pop_back();
    }

    vector<vector<string>> getAllValidPaths() {
      TrieNode *curr = root;

      for (auto &child : curr->children) {
        vector<string> path;
        dfs(child.second, path);
      }

      return res;
    }
  };

  vector<vector<string>> deleteDuplicateFolder(vector<vector<string>> &paths) {
    Trie t;

    for (auto &path : paths) {
      t.insert(path);
    }

    t.removeDuplicates();
    return t.getAllValidPaths();
  }
};
