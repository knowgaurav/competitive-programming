#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define int long long
#define endl "\n"
#define MOD 1000000007

void solve() {
  // enter code here
  int n;
  cin >> n;
  vector<pair<int, int>> segments;

  for (int i = 0; i < n; i++) {
    int l, r;
    cin >> l >> r;
    segments.push_back({l, +1});
    segments.push_back({r, -1});
  }

  sort(segments.begin(), segments.end());

  int uni = 0, inter = 0; // length of union & intersection
  int cnt = 0;

  for (int i = 0; i < segments.size() - 1; i++) {
    cnt += segments[i].second;

    if (cnt > 0) {
      // found a valid segment
      uni += (segments[i + 1].first - segments[i].first);
    }

    if (cnt == n) {
      inter += (segments[i + 1].first - segments[i].first);
    }
  }

  cout << uni << " " << inter << endl;
}

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
