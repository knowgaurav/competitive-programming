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
  int N, D;
  if (!(cin >> N >> D)) return;

  vector<int> nums(N);
  for (int i = 0; i < N; i++) {
    cin >> nums[i];
  }

  // Sliding window of fixed size D
  unordered_map<int, int> freq;
  int min_distinct = D; // Max possible distinct in window of size D is D

  int start = 0;
  for (int end = 0; end < N; end++) {
    // 1. Add incoming element
    freq[nums[end]]++;

    // 2. Remove outgoing element when window exceeds size D
    if (end >= D) {
      freq[nums[start]]--;
      if (freq[nums[start]] == 0) {
        freq.erase(nums[start]);
      }
      start++;
    }

    // 3. Record minimum penalty once window size is exactly D
    if (end >= D - 1) {
      min_distinct = min(min_distinct, (int)freq.size());
    }
  }

  cout << min_distinct << endl;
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
