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
  set<int> unique_elements;
  for (int i = 0; i < N; i++) {
    cin >> nums[i];
    unique_elements.insert(nums[i]);
  }

  int total_unique = unique_elements.size();
  unique_elements.clear();

  // Sliding window to find shortest subarray containing all 'total_unique' elements
  unordered_map<int, int> freq;
  int start = 0;
  int min_len = N;

  for (int end = 0; end < N; end++) {
    freq[nums[end]]++;

    // When the window contains all distinct elements, minimize window from the left
    while (start <= end && (int)freq.size() == total_unique) {
      min_len = min(min_len, end - start + 1);

      freq[nums[start]]--;
      if (freq[nums[start]] == 0) {
        freq.erase(nums[start]);
      }
      start++;
    }
  }

  cout << min_len << endl;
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
