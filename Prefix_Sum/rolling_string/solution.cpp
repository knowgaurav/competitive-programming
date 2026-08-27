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
  string S;
  if (!(cin >> S)) return;
  int N = S.length();
  
  int Q;
  if (!(cin >> Q)) return;

  // Difference array to record range updates in O(1)
  vector<int> diff(N + 1, 0);

  while (Q--) {
    int L, R;
    char type;
    cin >> L >> R >> type;

    int shift = (type == 'R' ? 1 : -1);
    diff[L] += shift;
    diff[R + 1] -= shift;
  }

  // Compute prefix sum to get net shift for each index
  int running_shift = 0;
  for (int i = 0; i < N; i++) {
    running_shift += diff[i];
    // Normalize shift to positive range [0, 25]
    int net_shift = ((running_shift % 26) + 26) % 26;
    S[i] = 'a' + (S[i] - 'a' + net_shift) % 26;
  }

  cout << S << endl;
}

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
