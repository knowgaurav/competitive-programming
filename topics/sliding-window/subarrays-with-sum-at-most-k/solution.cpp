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

  // Two-pointer sliding window for non-negative integers
  int start = 0;
  int curr_sum = 0;
  int res = 0;

  for (int end = 0; end < N; end++) {
    curr_sum += nums[end];

    // Shrink window while sum exceeds K
    while (start <= end && curr_sum > K) {
      curr_sum -= nums[start];
      start++;
    }

    // Number of valid subarrays ending at 'end' is (end - start + 1)
    res += (end - start + 1);
  }

  cout << res << endl;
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
