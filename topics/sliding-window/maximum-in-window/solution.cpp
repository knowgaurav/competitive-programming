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

  // Deque stores INDICES in strictly decreasing order of their corresponding values
  deque<int> dq;

  for (int end = 0; end < N; end++) {
    // 1. Maintain Monotonic Decreasing Property:
    // Discard elements smaller than or equal to current element nums[end].
    // Using '<=' removes older duplicates because the newer element at 'end'
    // has identical value but stays in future windows longer (strictly dominates).
    while (!dq.empty() && nums[dq.back()] <= nums[end]) {
      dq.pop_back();
    }

    // 2. Insert current element's index
    dq.push_back(end);

    // 3. Evict elements that have fallen outside the sliding window [end - K + 1, end]
    // An element at index 'dq.front()' is expired if dq.front() <= end - K
    while (!dq.empty() && dq.front() <= end - K) {
      dq.pop_front();
    }

    // 4. Record/Output maximum once the first full window of size K is formed
    if (end >= K - 1) {
      cout << nums[dq.front()] << " ";
    }
  }

  cout << endl;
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
