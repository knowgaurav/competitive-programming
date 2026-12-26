#include <bits/stdc++.h>
using namespace std;
#define ll int64_t

// #ifndef ONLINE_JUDGE
// #include "template.cpp"
// #else
// #define debug(...)
// #define debugArr(...)
// #endif

void solve() {
  ll n;
  cin >> n;
  string ans = "";
  while (n > 0) {
    ll r = n % 62;
    if (r < 26) {
      ans += char('a' + r);
    } else {
      if (r < 52) {
        ans += char('A' + r - 26);
      } else {
        ans += char('0' + r - 52);
      }
    }
    n /= 62;
  }
  reverse(ans.begin(), ans.end());
  cout << ans;
}
signed main() {
  // cout << setprecision(10) << fixed;
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  ll tt = 1;
  // cin >> tt;
  for (ll i = 1; i <= tt; i++) {
    solve();
    cout << "\n";
  }
  return 0;
}
