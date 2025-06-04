#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()

inline void init() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
}

void solve() {
  int N;
  cin >> N;
  vector<int> arr(N);
  for (int i = 0; i < N; i++) {
    cin >> arr[i];
  }

  vector<int> L(N), R(N);
  vector<int> tails;

  tails.clear();
  for (int i = 0; i < N; i++) {
    int x = arr[i];
    auto it = lower_bound(all(tails), x);
    if (it == tails.end()) {
      tails.push_back(x);
      L[i] = tails.size();
    } else {
      *it = x;
      L[i] = (it - tails.begin()) + 1;
    }
  }

  tails.clear();
  for (int i = N - 1; i >= 0; i--) {
    int x = arr[i];
    auto it = lower_bound(all(tails), x);
    if (it == tails.end()) {
      tails.push_back(x);
      R[i] = tails.size();
    } else {
      *it = x;
      R[i] = (it - tails.begin()) + 1;
    }
  }

  int bestBitonic = 0;
  for (int i = 0; i < N; i++) {
    if (L[i] > 1 && R[i] > 1) {
      bestBitonic = max(bestBitonic, L[i] + R[i] - 1);
    }
  }

  if (bestBitonic < 3) {
    cout << -1 << "\n";
  } else {
    cout << (N - bestBitonic) << "\n";
  }
}

int32_t main() {
  init();
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
