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
  int N, M;
  if (!(cin >> N >> M)) return;

  vector<int> nums_a(N);
  vector<int> nums_b(M);

  for (int i = 0; i < N; i++) cin >> nums_a[i];
  for (int i = 0; i < M; i++) cin >> nums_b[i];

  // If B is longer than A, B cannot be a subsequence of A
  if (M > N) {
    cout << "NO" << endl;
    return;
  }

  // Two Pointers Greedy Matching
  int i = 0, j = 0;
  while (i < N && j < M) {
    if (nums_a[i] == nums_b[j]) {
      j++; // Matched current element of B
    }
    i++; // Always advance in A
  }

  cout << (j == M ? "YES" : "NO") << endl;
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
