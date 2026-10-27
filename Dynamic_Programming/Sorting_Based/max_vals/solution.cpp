// ============================================================================
// Problem: Maximize Values (Choose count_a from A and count_b from B)
// File: solution.cpp
//
// Approach 1 (Lines 1-140): Baseline 3D DP — O(N * count_a * count_b)
// Approach 2 (Lines 142-290): Optimised 2D DP via Sorting — O(N * count_b)
// ============================================================================

// ----------------------------------------------------------------------------
// Approach 1: O(N^3) Baseline Solution
// State: dp[lvl][num_a][num_b]
// At each index lvl, we decide whether to:
//   1. Skip the current item
//   2. Take vals[lvl].F into group A (if num_a < count_a)
//   3. Take vals[lvl].S into group B (if num_b < count_b)
// ----------------------------------------------------------------------------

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
int count_a, count_b;
vector<pair<int, int>> vals;

int dp[1001][101][101];

int helper(int lvl, int num_a, int num_b){
    if(lvl == N){
        if(num_a == count_a && num_b == count_b){
            return 0;
        }else{
            return -INF;
        }
    }

    auto &it = dp[lvl][num_a][num_b];
    if(it != -1){
        return it;
    }

    int res = helper(lvl+1, num_a, num_b);

    if(num_a < count_a){
        res = max(res, vals[lvl].F + helper(lvl+1, num_a+1, num_b));
    }

    if(num_b < count_b){
        res = max(res, vals[lvl].S + helper(lvl+1, num_a, num_b+1));
    }

    return it = res;
}

void solve() {
  // enter code here
  cin >> N >> count_a >> count_b;
  for(int i=0; i<N; i++){
    int a1, b1; cin >> a1 >> b1;
    vals.push_back({a1, b1});
  }

  memset(dp, -1, sizeof(dp));

  cout << helper(0, 0, 0) << endl;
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


// ----------------------------------------------------------------------------
// Approach 2: Optimised O(N^2) Solution via Sorting-Based State Reduction
// Key Insight: Sort items in descending order of a_i (vals[i].first).
// If we choose num_b items for group B among the first lvl items, then the
// remaining (lvl - num_b) items not chosen for B have the largest possible a_i
// values seen so far.
// Thus, by greedy exchange, exactly min(count_a, lvl - num_b) items MUST go to A!
// State collapses to: dp[lvl][num_b] — num_a is completely deterministic.
// ----------------------------------------------------------------------------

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
int count_a, count_b;
vector<pair<int, int>> vals;

int dp[1001][101];

int helper(int lvl, int num_b){
    int num_a = min(count_a, lvl - num_b);

    if(lvl == N){
        if(num_a == count_a && num_b == count_b){
            return 0;
        }else{
            return -INF;
        }
    }

    auto &it = dp[lvl][num_b];
    if(it != -1){
        return it;
    }

    int res = -INF;

    if(num_a < count_a){
        res = max(res, vals[lvl].F + helper(lvl+1, num_b));
    }else{
        res = max(res, helper(lvl+1, num_b));
    }

    if(num_b < count_b){
        res = max(res, vals[lvl].S + helper(lvl+1, num_b+1));
    }

    return it = res;
}

void solve() {
  // enter code here
  cin >> N >> count_a >> count_b;
  for(int i=0; i<N; i++){
    int a1, b1; cin >> a1 >> b1;
    vals.push_back({a1, b1});
  }

  memset(dp, -1, sizeof(dp));

  sort(vals.begin(), vals.end(), greater<pair<int, int>>());

  cout << helper(0, 0) << endl;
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
