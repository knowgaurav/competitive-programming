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

int pow(int base, int exponent) {
  if (exponent == 0)
    return 1;

  int temp = pow(base, exponent / 2) % MOD;

  if (exponent % 2) {
    temp = (temp * 1LL * temp) % MOD;
    temp = (temp * 1LL * base) % MOD;
    return temp;
  }

  return (temp * 1LL * temp) % MOD;
}

void solve() {
  // actual code for problem solving
  int N;
  cin >> N;
  long long res = 0;
  for (int i = 1; i <= N; i++) {
    res += pow(2, N);
  }
  cout << res << endl;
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
