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

string S, T;
int dp[1001][1001];

int helper(int i, int j) {
  if (i >= S.length())
    return INT_MAX;
  if (j >= T.length())
    return 1;

  if (dp[i][j] != -1)
    return dp[i][j];

  int res = helper(i + 1, j);

  int idx = T.find(S[i], j);

  if (idx == string::npos) {
    return 1;
  } else {
    res = min(res, 1 + helper(i + 1, idx + 1));
  }

  return dp[i][j] = res;
}

void solve() {
  // enter code here
  cin >> S >> T;
  memset(dp, -1, sizeof(dp));
  int res = helper(0, 0);
  cout << (res == INT_MAX ? -1 : res) << endl;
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

// Optimization:

//     for (int i = 0; i < n; i++) {
//         int p = -1;
//         for (int j = 0; j < m; j++) {
//             if (s1[i] == s2[j])p = j;
//             pre[i][j] = p;
//         }
//     }

// Great question — you're looking at a **preprocessing technique** used to
// **track the most recent occurrence of characters** in a string. Here's a
// breakdown of what it's doing:

// ---

// ### 🔍 **Purpose of the Code**

// This block builds a 2D array `pre[i][j]` where:

// * `s1` is a string of length `n`
// * `s2` is a string of length `m`
// * `pre[i][j]` stores the **last (latest from the left) index ≤ `j` in `s2`
// where `s1[i]` appeared**.

// ---

// ### 💡 **What's the Use of `pre[i][j]`?**

// It's used in dynamic programming (especially top-down or bottom-up DP) for
// problems involving subsequences or alignments. Specifically, it helps
// **quickly find whether a character in `s1` exists in a prefix of `s2` and
// where**.

// This helps you avoid scanning `s2` again and again inside your recursive
// function — making it efficient (from O(n×m²) to O(n×m)).

// ---

// ### ✅ **What This Technique Is Called**

// This is a type of:

// > **Preprocessing for character tracking / last occurrence lookup**.

// In competitive programming or DP-heavy problems, it's commonly known as
// **last occurrence precomputation** or **"prefix index caching"**.

// It enables constant-time queries like:
// **"Where is the last time `s1[i]` occurred in `s2[0..j]`?"**

// ---

// Let me know if you want to integrate this into the shortest non-subsequence
// problem!
