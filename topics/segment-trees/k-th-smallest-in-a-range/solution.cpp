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

struct Node {
  vi vals;
  Node(const vector<int> &v = vector<int>()) { vals = v; }
};

int n, q;
vi arr;

vi mergeTreeNodes(vi &a, vi &b) {
  vi res;
  int i = 0, j = 0;

  while (i < a.size() && j < b.size()) {
    if (a[i] <= b[j]) {
      res.emplace_back(a[i]);
      i++;
    } else {
      res.emplace_back(b[j]);
      j++;
    }
  }

  while (i < a.size()) {
    res.emplace_back(a[i]);
    i++;
  }

  while (j < b.size()) {
    res.emplace_back(b[j]);
    j++;
  }

  return res;
}

Node merge(Node &a, Node &b) { return Node(mergeTreeNodes(a.vals, b.vals)); }

class SegmentTree {
  int n;
  vector<Node> tree;

  void buildTree(int idx, int l, int r) {
    if (l == r) {
      tree[idx] = Node(vi(1, arr[l]));
      return;
    }

    int mid = (l + r) / 2;
    buildTree(2 * idx, l, mid);
    buildTree(2 * idx + 1, mid + 1, r);
    tree[idx] = merge(tree[2 * idx], tree[2 * idx + 1]);
  }

  int queryTree(int idx, int l, int r, int queryL, int queryR, int x) {
    if (l > queryR || r < queryL)
      return 0;
    if (queryL <= l && queryR >= r) {
      // return numElements <=x in [st, en]
      return upper_bound(tree[idx].vals.begin(), tree[idx].vals.end(), x) -
             tree[idx].vals.begin();
    }

    int mid = (l + r) / 2;
    return queryTree(2 * idx, l, mid, queryL, queryR, x) +
           queryTree(2 * idx + 1, mid + 1, r, queryL, queryR, x);
  }

public:
  SegmentTree(vector<int> &arr) {
    n = arr.size();
    tree.resize(4 * n);
    buildTree(1, 0, n - 1);
  }

  int query(int l, int r, int x) { return queryTree(1, 0, n - 1, l, r, x); }
};

void solve() {
  // enter code here
  cin >> n >> q;
  arr.resize(n, 0);
  for (int i = 0; i < n; i++)
    cin >> arr[i];

  SegmentTree segTree(arr);

  while (q--) {
    int l, r, k;
    cin >> l >> r >> k;
    l--, r--;

    int lo = 1, hi = 1e9;
    int res = -1;

    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;

      if (segTree.query(l, r, mid) >= k) {
        res = mid;
        hi = mid - 1;
      } else {
        lo = mid + 1;
      }
    }

    cout << res << endl;
  }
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
