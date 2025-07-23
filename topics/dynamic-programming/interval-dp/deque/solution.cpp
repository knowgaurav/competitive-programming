

#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define endl '\n'
#define pb push_back
#define mp make_pair
#define sp(x) fixed << setprecision(x)
#define fast_io                                                                \
  ios_base::sync_with_stdio(false);                                            \
  cin.tie(NULL);                                                               \
  cout.tie(NULL);
#define s 3003
using namespace std;

ll dp[s][s];

ll solve(vector<ll> &a, ll i, ll j) {
  // Base case
  if (i > j)
    return 0;

  // Lookup
  if (dp[i][j] != -1)
    return dp[i][j];

  // Rec Case
  ll op1 = a[i] + min(solve(a, i + 1, j - 1), solve(a, i + 2, j));
  ll op2 = a[j] + min(solve(a, i + 1, j - 1), solve(a, i, j - 2));

  return dp[i][j] = max(op1, op2);
}

int main() {
  fast_io;

  ll n;
  cin >> n;
  vector<ll> a(n + 1);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  memset(dp, -1, sizeof(dp));
  ll X = solve(a, 0, n - 1);

  ll sum = 0;
  for (ll j = 0; j < a.size(); j++)
    sum += a[j];

  ll Y = sum - X;
  cout << X - Y << endl;

  return 0;
}

// Approach 2:

/**
 *	Author: Gaurav Singh
 *	Created: Thursday 12 June 2025 02:48:05 PM IST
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
const int N = 5e5 + 5;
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

inline mi min_mi(const mi &a, const mi &b) { return (a.v < b.v ? a : b); }
inline mi max_mi(const mi &a, const mi &b) { return (a.v > b.v ? a : b); }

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

void solve() {
  // enter code here
  int N;
  cin >> N;
  vi arr(N);
  int i;
  F0R(i, N) cin >> arr[i];

  vvi dp(N, vi(N));
  F0R(i, N) { dp[i][i] = arr[i]; }

  int gap;
  FOR(gap, 1, N - 1) {
    for (int i = 0; i < N - gap; i++) {
      int j = i + gap;
      if (gap == 1) {
        dp[i][j] = max_mi(arr[i], arr[j]);
      } else {
        //   // A pick's first and B picks either first or last
        //   dp[i][j] = arr[i] + min(dp[i+2][j], dp[i+1][j-1]);

        //   // A pick's last and B picks either first or last of the remaning
        //   elements dp[i][j] = max(dp[i][j], arr[j] + min(dp[i][j-2],
        //   dp[i+1][j-1]));

        mi pick_i =
            arr[i] + min_mi((i + 2 <= j ? dp[i + 2][j] : mi(0)),
                            (i + 1 <= j - 1 ? dp[i + 1][j - 1] : mi(0)));

        mi pick_j =
            arr[j] + min_mi((i <= j - 2 ? dp[i][j - 2] : mi(0)),
                            (i + 1 <= j - 1 ? dp[i + 1][j - 1] : mi(0)));

        dp[i][j] = max_mi(pick_i, pick_j);
      }
    }
  }

  long long res = dp[0][N - 1].v;
  long long opp = min(dp[1][N - 1].v, dp[0][N - 2].v);
  cout << res - opp << endl;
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
