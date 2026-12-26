#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

// Check if all non-zero frequencies are equal
bool is_good(const vector<int> &freq) {
  int common_freq = -1;
  for (int i = 0; i < 26; i++) {
    if (freq[i] > 0) {
      if (common_freq == -1) {
        common_freq = freq[i];
      } else if (freq[i] != common_freq) {
        return false;
      }
    }
  }
  return true;
}

void solve() {
  string S;
  if (!(cin >> S)) return;
  int N = S.length();
  int res = 0;

  for (int i = 0; i < N; i++) {
    vector<int> freq(26, 0);
    for (int j = i; j < N; j++) {
      freq[S[j] - 'a']++;
      if (is_good(freq)) {
        res++;
      }
    }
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
