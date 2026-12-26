#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

void solve() {
  int N, L;
  if (!(cin >> N >> L)) return;

  vector<pair<int, int>> intervals;
  intervals.reserve(2 * N);

  for (int i = 0; i < N; i++) {
    int l, r;
    cin >> l >> r;
    intervals.push_back({l, +1});
    intervals.push_back({r, -1});
  }

  // Sort events by coordinate ascending; tie-break by delta (-1 before +1)
  sort(all(intervals));

  int minimum_coverage = N + 1;
  int current_coverage = 0;

  for (int i = 0; i < 2 * N - 1; i++) {
    current_coverage += intervals[i].second;

    // Evaluate coverage in the non-empty open segment between distinct coordinates
    if (intervals[i].first != intervals[i + 1].first) {
      minimum_coverage = min(minimum_coverage, current_coverage);
    }
  }

  // Pigeonhole Principle: K = N - minimum_coverage + 1
  cout << N - minimum_coverage + 1 << endl;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int t = 1;
  // cin >> t;
  while (t--) {
    solve();
  }

  return 0;
}
