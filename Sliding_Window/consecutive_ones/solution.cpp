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
  int N, K;
  if (!(cin >> N >> K)) return;

  vector<int> nums(N);
  for (int i = 0; i < N; i++) {
    cin >> nums[i];
  }

  int start = 0;
  int count_zeroes = 0;
  int max_len = 0;

  for (int end = 0; end < N; end++) {
    // 1. Expand window to the right and count zeros
    if (nums[end] == 0) {
      count_zeroes++;
    }

    // 2. Shrink window from the left if zero count exceeds budget K
    while (count_zeroes > K) {
      if (nums[start] == 0) {
        count_zeroes--;
      }
      start++;
    }

    // 3. Update maximum length with current valid window [start, end]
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
