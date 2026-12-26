#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

const int n = (1e6) + 10;
bool sieve[n];

void precompute() {
  memset(sieve, true, sizeof(sieve));
  sieve[0] = sieve[1] = false;

  for (ll i = 0; i <= n; i++) {
    if (sieve[i]) {
      for (ll j = i * i; j <= n; j += i) {
        sieve[j] = false;
      }
    }
  }
}

int sqrt(ll n) {
  ll res = -1;
  ll low = 1, high = n;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    if (mid == n / (1.0 * mid)) {
      res = mid;
      break;
    } else if (mid < n / mid) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return res;
}

void solve() {
  // actual code for problem solving
  int N;
  cin >> N;

  for (int i = 0; i < N; i++) {
    ll X;
    cin >> X;

    if (sieve[sqrt(X)]) {
      cout << "YES" << "\n";
    } else {
      cout << "NO" << "\n";
    }
  }
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  precompute();

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
