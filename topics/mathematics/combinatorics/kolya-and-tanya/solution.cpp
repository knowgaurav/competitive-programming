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
