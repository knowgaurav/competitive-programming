#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  int N, L;
  if (!(cin >> N >> L)) return;

  vector<pair<int, int>> intervals(N);
  for (int i = 0; i < N; i++) {
    cin >> intervals[i].first >> intervals[i].second;
  }

  // 1. Sort intervals by start time ascending
  sort(intervals.begin(), intervals.end());

  int count = 0;
  int last_reached = 0;
  int curr_reached = 0;
  int i = 0;

  // 2. Greedily extend coverage from 0 to L
  while (last_reached < L) {
    // Check all intervals starting at or before current covered boundary
    while (i < N && intervals[i].first <= last_reached) {
      curr_reached = max(curr_reached, intervals[i].second);
      i++;
    }

    // If no interval could advance coverage beyond last_reached, a gap exists
    if (curr_reached == last_reached) {
      cout << -1 << endl;
      return;
    }

    last_reached = curr_reached;
    count++;
  }

  cout << count << endl;
}

int32_t main() {
  init();
  int t = 1;
  // If multiple test cases exist, adjust accordingly:
  // if (cin >> t) { while (t--) solve(); }
  solve();
  return 0;
}
