#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define int long long
#define endl "\n"
#define MOD 1'000'000'007
#define F first
#define S second

typedef vector<int> vi;
typedef vector<vi> vvi;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  // enter code here
  int n;
  cin >> n;
  int arr[n];
  for (int i = 0; i < n; i++)
    cin >> arr[i];

  int res = 0;

  for (int i = 0; i < n; i++) {
    res = (res + ((arr[i] * (i + 1) % MOD) * (n - i) % MOD) % MOD) % MOD;
  }

  cout << (res % MOD + MOD) % MOD << endl;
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
