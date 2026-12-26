#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

struct TrieNode {
  map<char, TrieNode *> children;
  bool isEnd = false;
};

class Trie {
private:
  TrieNode *root;

  void dfs(TrieNode *node, string &currentSuffix, vector<string> &results,
           int K) {
    if (results.size() >= K)
      return;
    if (node->isEnd) {
      results.push_back(currentSuffix);
    }
    for (auto &pair : node->children) {
      currentSuffix.push_back(pair.first);
      dfs(pair.second, currentSuffix, results, K);
      currentSuffix.pop_back();
      if (results.size() >= K)
        return;
    }
  }

public:
  Trie() { root = new TrieNode(); }

  void insert(string word) {
    TrieNode *current = root;
    for (char c : word) {
      if (current->children.find(c) == current->children.end()) {
        current->children[c] = new TrieNode();
      }
      current = current->children[c];
    }
    current->isEnd = true;
  }

  vector<string> getTopKStrings(string prefix, int K) {
    vector<string> results;
    TrieNode *current = root;
    for (char c : prefix) {
      if (current->children.find(c) == current->children.end()) {
        return results; // Prefix not found
      }
      current = current->children[c];
    }

    string suffix;
    dfs(current, suffix, results, K);

    // Prepend the prefix to each suffix to form the full strings
    for (string &s : results) {
      s = prefix + s;
    }

    // Ensure only top K elements are returned (in case K < results.size())
    if (results.size() > K) {
      results.resize(K);
    }
    return results;
  }
};

void solve() {
  // actual code for problem solving
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
