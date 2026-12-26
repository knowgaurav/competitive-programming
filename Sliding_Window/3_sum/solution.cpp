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

  // 1. Sort array to enable two-pointer inward search
  sort(nums.begin(), nums.end());

  int min_diff = LLONG_MAX;

  // 2. Fix first element nums[i]
  for (int i = 0; i < N - 2; i++) {
    // Prune duplicate fixed elements
    if (i > 0 && nums[i] == nums[i - 1]) continue;

    int low = i + 1;
    int high = N - 1;

    // 3. Two Pointers inward sweep
    while (low < high) {
      int curr_sum = nums[i] + nums[low] + nums[high];
      int diff = abs(curr_sum - K);

      min_diff = min(min_diff, diff);

      if (curr_sum == K) {
        // Optimal difference 0 reached
        cout << 0 << endl;
        return;
      } else if (curr_sum > K) {
        high--;
      } else {
        low++;
      }
    }
  }

  cout << min_diff << endl;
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
