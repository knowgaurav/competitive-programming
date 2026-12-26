#include <bits/stdc++.h>
using namespace std;

// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// template <typename T> using ordered_set = tree<T, null_type, less<T>,
// rb_tree_tag, tree_order_statistics_node_update>; template <typename T,
// typename R> using ordered_map = tree<T, R, less<T>, rb_tree_tag,
// tree_order_statistics_node_update>;
/*
    *s.find_by_order(k)     // kth element;
    s.order_of_key(k)       // number of elements less than k (first elements in
   case of map)
*/

long double PI = acos(-1.0);
const long double EPS = 1e-9;
const long long INF = 1e18;
const int MAXN = 1e6 + 1;

// clang-format off
#define int long long
#define endl '\n'
#define MOD 1'000'000'007
#define F first
#define S second
#define B begin()
#define E end()
#define pb push_back
#define eb emplace_back
#define sz(v) (int)((v).size())
#define rep(i, s, f) for (i = s; i < f; i++)
#define print(v) for(auto &z:v){cout<<z<<' ';cout<<'\n'}
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sortall(x) sort(all(x))
//<<fixed << setprecision(9)
// clang-format on

// Operator overloads
template <typename T1, typename T2>
istream &operator>>(istream &istream, pair<T1, T2> &p) {
  return (istream >> p.first >> p.second);
}
template <typename T> istream &operator>>(istream &istream, vector<T> &v) {
  for (auto &it : v)
    cin >> it;
  return istream;
}
template <typename T1, typename T2>
ostream &operator<<(ostream &ostream, const pair<T1, T2> &p) {
  return (ostream << p.first << " " << p.second);
}
template <typename T>
ostream &operator<<(ostream &ostream, const vector<T> &c) {
  for (auto &it : c)
    cout << it << " ";
  return ostream;
}

int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

typedef vector<int> vi;
typedef vector<vi> vvi;

/** --- Add Global Variables & Functions --- **/
string yes = "YES\n", no = "NO\n";
/** ---------------------------------------- **/

void precompute() {}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

struct TrieNode {
  int goodCount = 0;
  int badCount = 0;
  int prefixCount = 0;
  int endCount = 0;

  int children[26];

  TrieNode() {
    for (int i = 0; i < 26; i++) {
      children[i] = -1;
    }
  }
};

class Trie {
  vector<TrieNode> nodes;
  int type[26];

public:
  Trie() {
    TrieNode root;
    nodes.push_back(root);
  }

  void setType(string &inp) {
    for (int i = 0; i < 26; i++) {
      type[i] = (inp[i] == '1');
    }
  }

  void insert(int start, string s) {
    int currNodeIdx = 0;

    for (int i = start; i < s.length(); i++) {
      int currIdx = s[i] - 'a';
      if (nodes[currNodeIdx].children[currIdx] == -1) {
        TrieNode newNode;

        if (type[currIdx])
          newNode.goodCount++;
        else
          newNode.badCount++;

        if (currNodeIdx != 0) {
          newNode.goodCount += nodes[currNodeIdx].goodCount;
          newNode.badCount += nodes[currNodeIdx].badCount;
        }

        nodes.push_back(newNode); // insert new node
        nodes[currNodeIdx].children[currIdx] =
            nodes.size() - 1; // update its index in the curr children array
      }

      // go to the next node
      currNodeIdx = nodes[currNodeIdx].children[currIdx];
    }

    nodes[currNodeIdx].endCount += 1;
  }

  int getDistinctSubstrWithKBads(int k) {
    int res = 0;

    for (int i = 1; i < nodes.size(); i++) {
      if (nodes[i].badCount <= k) {
        // cout << nodes[i].prefixStr << endl;
        res += 1;
      }
    }

    return res;
  }
};

void solve() {
  // enter code here
  Trie t;
  string s;
  cin >> s;

  string type;
  cin >> type;
  t.setType(type);

  for (int i = 0; i < s.length(); i++) {
    t.insert(i, s);
  }

  int k;
  cin >> k;
  cout << t.getDistinctSubstrWithKBads(k) << endl;
}

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
