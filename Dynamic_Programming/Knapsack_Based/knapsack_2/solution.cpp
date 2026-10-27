/**
 *	Author: Gaurav Singh
 *	Created: Thursday 12 June 2025 02:48:05 PM IST
 *
 *  Problem: Knapsack 2 (AtCoder Educational DP Contest - Problem E)
 *  Core Technique: State Inversion / Dual Knapsack DP (Optimization by Value)
 *
 *  Key Insight:
 *  - Standard 0/1 Knapsack state is dp[item][weight] -> max value.
 *    Here W <= 10^9, making standard DP O(N * W) impossible (TLE/MLE).
 *  - However, N <= 100 and val[i] <= 1000, so total max profit <= 100 * 1000 = 100,000.
 *  - We invert the state: dp[lvl][profit_req] = minimum weight required to achieve
 *    exactly profit_req using a subset of items from lvl to N-1.
 *  - Final Answer: max profit in [0, 100000] such that dp[0][profit] <= W.
 **/
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#define int int64_t
#define pb push_back
#define sz(x) (int)(x.size())
#define ALL(x) (x).begin(), (x).end()
#define F0R(i, R) for (int i = (0); i < (R); ++i)
#define FOR(i, L, R) for (int i = (L); i <= (R); ++i)

using namespace std;
using namespace std::chrono;

template <typename T> ostream &operator<<(ostream &os, const vector<T> &v) {
  os << '{';
  string sep;
  for (const auto &x : v)
    os << sep << x, sep = ", ";
  return os << '}';
}
template <typename T, size_t size>
ostream &operator<<(ostream &os, const array<T, size> &arr) {
  os << '{';
  string sep;
  for (const auto &x : arr)
    os << sep << x, sep = ", ";
  return os << '}';
}
template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) {
  return os << '(' << p.first << ", " << p.second << ')';
}

void dbg_out() { cerr << endl; }
template <typename Head, typename... Tail> void dbg_out(Head H, Tail... T) {
  cerr << ' ' << H;
  dbg_out(T...);
}

#ifdef DEBUG
#define see(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define see(...)
#endif

template <class T> bool cmin(T &a, const T &b) { return b < a ? a = b, 1 : 0; }
template <class T> bool cmax(T &a, const T &b) { return a < b ? a = b, 1 : 0; }

struct starter {
  high_resolution_clock::time_point t1, t2;
  starter() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    t1 = high_resolution_clock::now();
  }
  ~starter() {
    t2 = high_resolution_clock::now();
    duration<double> time_span = duration_cast<duration<double>>(t2 - t1);
    cerr << "It took " << time_span.count() << " seconds.";
  }
} starter_;

const int INF = 1e18;
const int MOD = 1e9 + 7;

struct mi {
  using ll = long long;
  ll v;
  explicit operator ll() const { return v; }
  mi() { v = 0; }
  mi(ll _v) {
    v = (-MOD < _v && _v < MOD) ? _v : _v % MOD;
    if (v < 0)
      v += MOD;
  }
  friend bool operator==(const mi &a, const mi &b) { return a.v == b.v; }
  friend bool operator!=(const mi &a, const mi &b) { return !(a == b); }
  friend bool operator<(const mi &a, const mi &b) { return a.v < b.v; }
  mi &operator+=(const mi &m) {
    if ((v += m.v) >= MOD)
      v -= MOD;
    return *this;
  }
  mi &operator-=(const mi &m) {
    if ((v -= m.v) < 0)
      v += MOD;
    return *this;
  }
  mi &operator*=(const mi &m) {
    v = v * m.v % MOD;
    return *this;
  }
  mi &operator/=(const mi &m) { return (*this) *= inv(m); }

  friend mi pow(mi a, ll p) {
    mi ans = 1;
    assert(p >= 0);
    for (; p; p /= 2, a *= a)
      if (p & 1)
        ans *= a;
    return ans;
  }
  friend mi inv(const mi &a) {
    assert(a.v != 0);
    return pow(a, MOD - 2);
  }

  mi operator-() const { return mi(-v); }
  mi &operator++() { return *this += 1; }
  mi &operator--() { return *this -= 1; }
  mi operator++(int32_t) {
    mi temp;
    temp.v = v++;
    return temp;
  }
  mi operator--(int32_t) {
    mi temp;
    temp.v = v--;
    return temp;
  }
  friend mi operator+(mi a, const mi &b) { return a += b; }
  friend mi operator-(mi a, const mi &b) { return a -= b; }
  friend mi operator*(mi a, const mi &b) { return a *= b; }
  friend mi operator/(mi a, const mi &b) { return a /= b; }
  friend ostream &operator<<(ostream &os, const mi &m) {
    os << m.v;
    return os;
  }
  friend istream &operator>>(istream &is, mi &m) {
    ll x;
    is >> x;
    m.v = x;
    return is;
  }
};

typedef vector<mi> vi;
typedef vector<vi> vvi;

/*---------------------> Greedy / Constructive <---------------------*

   D   P   G   B       ⭐ D -> Decode the operation
                       ⭐ D -> Dimensional Setup
                       ⭐ G -> Greedy / Sorting
                       ⭐ T -> Think in reverse
                       ⭐ P -> Prefix or Suffix ideas
                       ⭐ B -> Bit Manipulation

*-------------------------------------------------------------------*/

void precompute() {}

vector<int> val(101, 0);
vector<int> weight(101, 0);

// dp[lvl][profit_req] stores the minimum total weight needed from items lvl...N-1
// to achieve exactly profit_req.
int dp[101][100100];
int N;

int helper(int lvl, int profit_req){
    // Base case: all items considered
    if(lvl == N){
        if(profit_req == 0) return 0;
        return INF; // impossible to achieve remaining profit_req
    }

    if(dp[lvl][profit_req] != -1){
        return dp[lvl][profit_req];
    }

    int min_weight_req = INF;

    // Option 1: Take the current item (if profit_req >= val[lvl])
    if(val[lvl] <= profit_req){
        min_weight_req = min(min_weight_req, helper(lvl+1, profit_req-val[lvl]) + weight[lvl]);
    }

    // Option 2: Do not take the current item
    min_weight_req = min(min_weight_req, helper(lvl+1, profit_req));

    return dp[lvl][profit_req] = min_weight_req;
}

void solve() {
  int W;
  cin >> N >> W;

  for(int i=0 ; i<N; i++){
    cin >> weight[i] >> val[i];
  }

  memset(dp, -1, sizeof(dp));

  int res = 0;

  // Scan all achievable profits from 1 to max possible (100 * 1000 = 100000)
  // and pick the maximum profit whose minimum required weight <= W.
  for(int profit = 1; profit <= 100000; profit++){
    int min_weight_req = helper(0, profit);
    
    if(min_weight_req <= W){
        res = profit;
    }
  }

  cout << res << endl;
}

#undef int

int main() {
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
