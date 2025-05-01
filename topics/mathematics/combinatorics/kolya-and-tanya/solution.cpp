#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1000000007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

ll binPow(ll base, ll expo) {
  if (expo == 0)
    return 1;

  ll temp = binPow(base, expo / 2);

  if (expo % 2 == 0) {
    return (temp * temp) % MOD;
  }

  return (base * ((temp * temp) % MOD) % MOD);
}

void solve() {
  // actual code for problem solving
  ll N;
  cin >> N;
  cout << (binPow(3, 3LL * N) - binPow(7, N) + MOD) % MOD << endl;
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}

// Solution 2

#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1000000007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

ll binPow(int base, int expo) {
  if (expo == 0)
    return 1;

  ll temp = binPow(base, expo / 2);

  if (expo % 2 == 0) {
    return (temp * temp) % MOD;
  }

  return (base * ((temp * temp) % MOD) % MOD);
}

// Compute nCk for small n and k (no modulo)
int binom(int n, int k) {
  if (k < 0 || k > n)
    return 0;
  if (k == 0 || k == n)
    return 1;
  int res = 1;
  for (int i = 1; i <= k; ++i) {
    res *= (n - i + 1);
    res /= i;
  }
  return res;
}

// Count number of integer solutions to:
// X1 + X2 + ... + r = n where 0 <= Xi <= a using inclusion-exclusion
int boundedStarsBars(int r, int n, int a) {
  int total = 0;
  for (int k = 0; k <= r; ++k) {
    int sign = (k % 2 == 0) ? 1 : -1;
    int sum = n - (a + 1) * k;
    if (sum < 0)
      continue;
    total += sign * binom(r, k) * binom(sum + r - 1, r - 1);
  }
  return total;
}

void solve() {
  // actual code for problem solving
  int N;
  cin >> N;
  int r = 3;
  int n = 3;
  int a = 2;

  ll total = binPow(3, 3 * N);

  // per‐triangle invalid count:
  int per = boundedStarsBars(3, 3, 2); // = 7

  // all N triangles invalid simultaneously:
  ll invalid = binPow(per, N); // = 7^N

  // answer = total − invalid  (mod MOD)
  ll ans = (total - invalid + MOD) % MOD;
  cout << ans << "\n";
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}