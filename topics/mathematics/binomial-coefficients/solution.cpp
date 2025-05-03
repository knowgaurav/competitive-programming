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

int dp[1000100];

void preprocess() {
  dp[0] = dp[1] = 1;

  for (int i = 2; i < (int)1e6 + 1; i++) {
    dp[i] = (i * 1LL * dp[i - 1]) % MOD;
  }
}

int binPow(ll base, ll expo) {
  if (expo == 0)
    return 1;

  int temp = binPow(base, expo / 2);

  if (expo % 2 == 0) {
    temp = (temp * 1LL * temp) % MOD;
    return temp;
  }

  temp = (temp * 1LL * temp) % MOD;
  temp = (base * 1LL * temp) % MOD;
  return temp;
}

void solve() {
  // actual code for problem solving
  int A, B;
  cin >> A >> B;
  int C = binPow((dp[B] * 1LL * dp[A - B]) % MOD, MOD - 2);
  cout << (dp[A] * 1LL * C) % MOD << endl;
}

int main() {
  init();
  int t = 1;
  cin >> t;

  preprocess();

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
