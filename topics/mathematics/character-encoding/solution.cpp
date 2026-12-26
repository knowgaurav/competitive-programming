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

// Upper bound for combinations: maximum argument is k + n - 1 <= 200,000
const int FMAX = 200005; // largest top value is k + n - 1 <= 199999
int fact[FMAX], invFact[FMAX];

// Fast modular exponentiation: computes (base^exp) % MOD in O(log exp)
int power(int base, int exp) {
  int result = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp & 1) result = result * base % MOD;
    base = base * base % MOD;
    exp >>= 1;
  }
  return result;
}

// Computes combination C(a, b) % MOD using precomputed factorials
int nCr(int a, int b) {
  if (a < 0 || b < 0 || b > a) return 0;
  return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
}
/** ---------------------------------------- **/

// Precomputes factorials and inverse factorials using Fermat's Little Theorem
void precompute() {
  fact[0] = 1;
  for (int i = 1; i < FMAX; i++) fact[i] = fact[i - 1] * i % MOD;
  invFact[FMAX - 1] = power(fact[FMAX - 1], MOD - 2); // Fermat inverse
  for (int i = FMAX - 1; i >= 1; i--) invFact[i - 1] = invFact[i] * i % MOD;
}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

/**
 * Problem Logic:
 * Count the number of integer solutions to:
 *   x_1 + x_2 + ... + x_n = k
 * subject to the bounded constraint:
 *   0 <= x_i < m   (i.e., 0 <= x_i <= m - 1)
 *
 * Method: Principle of Inclusion-Exclusion (PIE) + Stars and Bars
 * - Unconstrained Stars and Bars for sum S across n non-negative variables: C(S + n - 1, n - 1)
 * - If j variables violate the upper bound (x_i >= m):
 *     1) Choose which j variables violate: C(n, j)
 *     2) Deduct j * m from total sum: residual = k - j * m
 *     3) Distribute residual: C(k - j * m + n - 1, n - 1)
 * - PIE alternates signs: (+ for even j, - for odd j)
 */
void solve() {
  int n, m, k;
  cin >> n >> m >> k;

  int ans = 0;
  // Iterate over j = number of variables that violate the upper bound (x_i >= m)
  for (int j = 0; j <= n && j * m <= k; j++) {
    int term = nCr(n, j) * nCr(k - j * m + n - 1, n - 1) % MOD;
    if (j % 2 == 0) ans = (ans + term) % MOD;
    else            ans = (ans - term + MOD) % MOD;
  }

  cout << ans << endl;
}

int32_t main() {
  init();
  precompute();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
