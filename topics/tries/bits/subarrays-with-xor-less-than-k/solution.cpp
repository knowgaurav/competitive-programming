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
  int cnt;
  TrieNode *children[2];

  TrieNode() {
    cnt = 0;
    children[0] = children[1] = NULL;
  }
};

class Trie {
  TrieNode *root;

public:
  Trie() { root = new TrieNode(); }

  void insert(int num) {
    TrieNode *curr = root;

    for (int i = 31; i >= 0; i--) {
      int bit = (num & (1 << i)) ? 1 : 0;

      if (curr->children[bit] == NULL) {
        curr->children[bit] = new TrieNode();
      }

      curr = curr->children[bit];
      curr->cnt += 1;
    }
  }

  int getNoOfSubarraysLessThanK(int num, int k) {
    TrieNode *curr = root;
    int res = 0;

    // for(int i=31; i>=0; i--){
    //     if(!curr) break;

    // int n1 = (num & (1<<i)) ? 1 : 0;
    // int k1 = (k & (1<<i)) ? 1 : 0;

    //     // if both bits are same
    //     if(n1 == k1){
    //         // k1 is one
    //         if(k1 == 1){
    //             // all of them can be taken
    //             if(curr->children[1]){
    //                 res += curr->children[1]->cnt;
    //             }

    //             // check for left
    //             curr = curr->children[0];
    //         }
    //         // if they are different
    //         else{
    //             // if k1 == 1, then n1 == 0, we can take all nums with 1
    //             if(k1){
    //                 if(curr->children[0]){
    //                     res += curr->children[0]->cnt;
    //                 }
    //             }

    //             // check for right, if any other bit can make bigger XOR
    //             curr = curr->children[1];
    //         }
    //     }
    // }

    for (int i = 31; i >= 0; i--) {
      if (!curr)
        break;

      int b = (num & (1 << i)) ? 1 : 0;
      int kbit = (k & (1 << i)) ? 1 : 0;

      if (kbit == 1) {
        // If k's bit is 1, we can add all numbers in the branch with the same
        // bit as num.
        if (curr->children[b])
          res += curr->children[b]->cnt;
        // Then continue with the branch that is the opposite of b.
        curr = curr->children[1 - b];
      } else {
        // If k's bit is 0, we must follow the branch that matches b.
        curr = curr->children[b];
      }
    }

    return res;
  }
};

void solve() {
  // enter code here
  int N, k;
  cin >> N >> k;
  vi nums(N);
  for (auto &it : nums)
    cin >> it;

  Trie t;
  t.insert(0);
  int prefix = 0, res = 0;

  for (int &n : nums) {
    prefix ^= n;
    res += t.getNoOfSubarraysLessThanK(prefix, k);
    t.insert(prefix);
  }

  cout << res << endl;
}

int32_t main() {
  init();
  int t = 1;
  cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
