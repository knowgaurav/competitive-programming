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

string S;
int cost[27][27];
int dp[101][101][27];
int K;

int helper(int lvl, int changes, int prev) {
  if (changes > K)
    return -1e9;
  if (lvl == S.length())
    return 0;

  auto &ret = dp[lvl][changes][prev + 1];
  if (ret != -1)
    return ret;

  // keep same
  int res = helper(lvl + 1, changes, S[lvl] - 'a');
  if (cost[prev + 1][S[lvl] - 'a' + 1] != -1010) {
    res += cost[prev + 1][S[lvl] - 'a' + 1];
  }

  // change curr char and check
  for (int i = 0; i < 26; i++) {
    if (i == S[lvl] - 'a')
      continue;

    int tempRes = helper(lvl + 1, changes + 1, i);
    if (cost[prev + 1][i + 1] != -1010) {
      tempRes += cost[prev + 1][i + 1];
    }

    res = max(res, tempRes);
  }

  return ret = res;
}

void solve() {
  // enter code here
  for (int i = 0; i < 27; i++) {
    for (int j = 0; j < 27; j++) {
      cost[i][j] = -1010;
    }
  }

  memset(dp, -1, sizeof(dp));

  cin >> S >> K;
  int M;
  cin >> M;
  for (int i = 0; i < M; i++) {
    char ch1, ch2;
    int c;
    cin >> ch1 >> ch2 >> c;
    cost[ch1 - 'a' + 1][ch2 - 'a' + 1] = c;
  }

  cout << helper(0, 0, -1) << endl;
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
