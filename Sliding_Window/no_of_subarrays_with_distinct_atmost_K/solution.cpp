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

  if (K <= 0) {
    cout << 0 << endl;
    return;
  }

  // Sliding Window with frequency map
  unordered_map<int, int> freq;
  int start = 0;
  int res = 0;

  for (int end = 0; end < N; end++) {
    freq[nums[end]]++;

    // Shrink window while distinct element count exceeds K
    while (start <= end && (int)freq.size() > K) {
      int culprit = nums[start];
      freq[culprit]--;
      if (freq[culprit] == 0) {
        freq.erase(culprit);
      }
      start++;
    }

    // Number of valid subarrays ending at 'end' with at most K distinct elements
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
