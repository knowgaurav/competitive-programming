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

vvi graph;
vi vals;
vi subTreeSum;

// returns cost as well
int preDFS(int curr, int par, int depth = 0LL) {
  subTreeSum[curr] = vals[curr];
  int res = vals[curr] * depth;

  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    res += preDFS(child, curr, depth + 1);
    subTreeSum[curr] += subTreeSum[child];
  }

  return res;
}

int maxRes;
int minRes;

void reRootDFS(int curr, int par, int currCost) {

  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    int childCost = (currCost + subTreeSum[1] - (2LL * subTreeSum[child]));

    maxRes = max(maxRes, childCost);
    minRes = min(minRes, childCost);

    reRootDFS(child, curr, childCost);
  }
}

void solve() {
  // enter code here
  int N;
  cin >> N;

  vals.assign(N + 1, 0);
  graph.assign(N + 1, vector<int>());
  subTreeSum.assign(N + 1, 0);

  for (int i = 1; i <= N; i++)
    cin >> vals[i];

  for (int i = 0; i < N - 1; i++) {
    int u, v;
    cin >> u >> v;
    graph[u].push_back(v);
    graph[v].push_back(u);
  }

  int cost1 = preDFS(1, 0);

  minRes = cost1;
  maxRes = cost1;

  reRootDFS(1, 0, cost1);

  cout << maxRes << " " << minRes << endl;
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
