// Problem: Subsequence Avoidance / Prevention DP ("hard" subsequence)
// Time Complexity: O(N * 4) = O(N) where N is string length
// Space Complexity: O(N * 4) for memoization table dp[N][4] + recursion stack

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

int N;
string s;
vi cost;
// dp[lvl][matchIdx]: Minimum cost to process s[lvl..N-1] such that target "hard"
// is NEVER completed as a subsequence, given that matchIdx characters ('h','a','r','d')
// have already been matched so far.
int dp[100100][4];
string t = "hard";

int helper(int lvl, int matchIdx){
    // pruning: if all 4 characters of "hard" are matched, the state is invalid
    if(matchIdx>=4) return INF;

    // base case: processed full string without forming "hard"
    if(lvl == N){
        return 0;
    }

    // cache check
    if(dp[lvl][matchIdx]!=-1) return dp[lvl][matchIdx];

    // transitions
    int minCost = 1e9;
    if(s[lvl]==t[matchIdx]){
        // Choice 1: Delete s[lvl] (pay cost[lvl], matchIdx does not advance)
        // Choice 2: Keep s[lvl] (pay 0, advance matchIdx by 1)
        minCost = min(helper(lvl+1, matchIdx) + cost[lvl], helper(lvl+1, matchIdx+1));
    }else{
        // Character does not match the next required letter in "hard"; keep it for free
        minCost = helper(lvl+1, matchIdx);
    }

    // save & return
    return dp[lvl][matchIdx] = minCost;
}

void solve() {
  // enter code here
  cin >> N;
  cin >> s;
  cost.assign(N, 0);
  for(auto &it : cost) cin >> it;
  memset(dp, -1, sizeof(dp));
  
  cout << helper(0, 0) << endl;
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
