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

int n, q;
int arr[200200];

struct Node {
  int sum;
  int lazyAdd;
  int lazySet;

  Node(int sum = 0, int lazyAdd = 0, int lazySet = 0) {
    this->sum = sum;
    this->lazyAdd = lazyAdd;
    this->lazySet = lazySet;
  }
};

Node merge(Node a, Node b) {
  Node temp;
  temp.sum = a.sum + b.sum;
  return temp;
}

Node segmentTree[4 * 200200];

void buildTree(int idx, int l, int r) {
  if (l == r) {
    segmentTree[idx] = Node(arr[l], 0, 0);
    return;
  }

  int mid = (l + r) >> 1;
  buildTree(idx << 1, l, mid);
  buildTree(idx << 1 | 1, mid + 1, r);
  segmentTree[idx] = merge(segmentTree[idx << 1], segmentTree[idx << 1 | 1]);
}

void pushDown(int parent, int child) {
  if (segmentTree[parent].lazySet != 0) {
    segmentTree[child].lazySet = segmentTree[parent].lazySet;
    segmentTree[child].lazyAdd = 0;
  } else {
    if (segmentTree[child].lazySet != 0) {
      segmentTree[child].lazySet += segmentTree[parent].lazyAdd;
    } else {
      segmentTree[child].lazyAdd += segmentTree[parent].lazyAdd;
    }
  }
}

void push(int idx, int l, int r) {
  if (!segmentTree[idx].lazyAdd && !segmentTree[idx].lazySet)
    return;

  if (l != r) {
    pushDown(idx, idx << 1);
    pushDown(idx, idx << 1 | 1);
  }

  if (segmentTree[idx].lazyAdd) {
    segmentTree[idx].sum += (segmentTree[idx].lazyAdd * (r - l + 1));
    segmentTree[idx].lazyAdd = 0;
  } else {
    segmentTree[idx].sum = (segmentTree[idx].lazySet * (r - l + 1));
    segmentTree[idx].lazySet = 0;
  }
}

void updateTree(int idx, int l, int r, int queryL, int queryR, int val,
                int type) {
  push(idx, l, r);
  if (queryL > r || queryR < l)
    return;
  if (queryL <= l && queryR >= r) {
    if (type == 0) {
      segmentTree[idx].lazyAdd += val;
    } else {
      segmentTree[idx].lazySet = val;
    }

    push(idx, l, r);
    return;
  }

  int mid = (l + r) >> 1;
  updateTree(idx << 1, l, mid, queryL, queryR, val, type);
  updateTree(idx << 1 | 1, mid + 1, r, queryL, queryR, val, type);
  segmentTree[idx] = merge(segmentTree[idx << 1], segmentTree[idx << 1 | 1]);
}

int queryTree(int idx, int l, int r, int queryL, int queryR) {
  push(idx, l, r);
  if (queryL > r || queryR < l)
    return 0;
  if (queryL <= l && queryR >= r)
    return segmentTree[idx].sum;

  int mid = (l + r) >> 1;
  return queryTree(idx << 1, l, mid, queryL, queryR) +
         queryTree(idx << 1 | 1, mid + 1, r, queryL, queryR);
}

void solve() {
  // enter code here
  cin >> n >> q;
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }

  buildTree(1, 0, n - 1);

  while (q--) {
    int op;
    cin >> op;
    if (op == 1) {
      int l, r, x;
      cin >> l >> r >> x;
      l--, r--;
      updateTree(1, 0, n - 1, l, r, x, 0);
    } else if (op == 2) {
      int l, r, x;
      cin >> l >> r >> x;
      l--, r--;
      updateTree(1, 0, n - 1, l, r, x, 1);
    } else {
      int l, r;
      cin >> l >> r;
      l--, r--;
      cout << queryTree(1, 0, n - 1, l, r) << endl;
    }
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
