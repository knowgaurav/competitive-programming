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
  int N, K, D;
  if (!(cin >> N >> K >> D)) return;

  vector<int> nums(N);
  for (int i = 0; i < N; i++) {
    cin >> nums[i];
  }

  // Precompute prefix sums: prefix[i] = sum(nums[0 ... i-1]), prefix[0] = 0
  vector<int> prefix(N + 1, 0);
  for (int i = 1; i <= N; i++) {
    prefix[i] = prefix[i - 1] + nums[i - 1];
  }

  // multiset holds prefix[l] for all currently valid left endpoints l in [start, r]
  multiset<int> ms;
  int start = 0;
  int odd_count = 0;
  int max_sum = LLONG_MIN;
  bool found = false;

  for (int r = 0; r < N; r++) {
    // 1. Check if current element is odd (safe for negative numbers)
    if (abs(nums[r]) % 2 == 1) {
      odd_count++;
    }

    // 2. l = r is now a candidate left boundary (subarray sum = prefix[r+1] - prefix[r])
    ms.insert(prefix[r]);

    // 3. Shrink window from the left while odd count exceeds K
    while (odd_count > K) {
      // Must erase by iterator to drop only ONE instance of prefix[start]
      auto del = ms.find(prefix[start]);
      if (del != ms.end()) {
        ms.erase(del);
      }
      if (abs(nums[start]) % 2 == 1) {
        odd_count--;
      }
      start++;
    }

    // 4. Subarray sum S = prefix[r + 1] - prefix[l] <= D  =>  prefix[l] >= prefix[r + 1] - D
    // To maximize S, we must minimize prefix[l] subject to prefix[l] >= prefix[r + 1] - D
    int limit = prefix[r + 1] - D;
    auto it = ms.lower_bound(limit); // Member function: O(log N)

    if (it != ms.end()) {
      int cand_sum = prefix[r + 1] - *it;
      if (!found || cand_sum > max_sum) {
        max_sum = cand_sum;
        found = true;
      }
    }
  }

  if (!found) {
    cout << "IMPOSSIBLE" << endl;
  } else {
    cout << max_sum << endl;
  }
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
