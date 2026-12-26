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
// #define int long long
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

vector<string> grid;
int N, M;
int dp[501][501][501];

bool isValid(int i, int j) { return i >= 0 && i < N && j >= 0 && j < M; }

int helper(int i, int j, int x) {
  int y = (N + M - 2) - i - j - x;

  if (i > x || j > y)
    return 0;
  if (grid[i][j] != grid[x][y])
    return 0;

  if (i == x && j == y)
    return 1; // odd len palindrome
  if ((i + 1 == x && j == y) || (i == x && j + 1 == y))
    return 1; // even len palindrome

  auto &ret = dp[i][j][x];
  if (ret != -1)
    return ret;

  long long res = 0;

  // right, up
  if (isValid(i, j + 1) && isValid(x - 1, y))
    res = (res + helper(i, j + 1, x - 1)) % MOD;

  // right, left
  if (isValid(i, j + 1) && isValid(x, y - 1))
    res = (res + helper(i, j + 1, x)) % MOD;

  // down, up
  if (isValid(i + 1, j) && isValid(x - 1, y))
    res = (res + helper(i + 1, j, x - 1)) % MOD;

  // down, left
  if (isValid(i + 1, j) && isValid(x, y - 1))
    res = (res + helper(i + 1, j, x)) % MOD;

  return ret = res;
}

void solve() {
  // enter code here
  cin >> N >> M;
  grid.assign(N, string(M, ' '));
  int i, j, k;
  rep(i, 0, N) {
    rep(j, 0, M) { cin >> grid[i][j]; }
  }

  rep(i, 0, N) {
    rep(j, 0, M) {
      rep(k, 0, N) { dp[i][j][k] = -1; }
    }
  }

  cout << helper(0, 0, N - 1) << endl;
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
