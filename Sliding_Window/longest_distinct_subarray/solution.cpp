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
  int N;
  if (!(cin >> N)) return;

  vector<int> nums(N);
  for (int i = 0; i < N; i++) {
    cin >> nums[i];
  }

  // Optimal Jump-to-Index Sliding Window using last seen positions
  unordered_map<int, int> last_seen;
  int start = 0;
  int max_len = 0;

  for (int end = 0; end < N; end++) {
    // If element was seen previously within the current window [start, end],
    // jump start to (last_seen + 1)
    if (last_seen.count(nums[end])) {
      start = max(start, last_seen[nums[end]] + 1);
    }

    last_seen[nums[end]] = end;
    max_len = max(max_len, end - start + 1);
  }

  cout << max_len << endl;
}

int32_t main() {
  init();
  int t = 1;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }
  return 0;
}
