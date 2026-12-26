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
  string S;
  if (!(cin >> S)) return;

  // 1D Prefix Sum to avoid O(N^2) stack memory allocation
  vector<int> pref(N + 1, 0);
  for (int i = 0; i < N; i++) {
    pref[i + 1] = pref[i] + (S[i] - '0');
  }

  int max_len = 0;

  // Check all even lengths 2 * k
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j += 2) {
      int len = j - i + 1;
      int mid = i + len / 2;

      int left_sum = pref[mid] - pref[i];
      int right_sum = pref[j + 1] - pref[mid];

      if (left_sum == right_sum) {
        max_len = max(max_len, len);
      }
    }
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
