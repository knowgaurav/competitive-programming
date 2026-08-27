#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

typedef vector<int> vi;
typedef vector<vi> vvi;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

// O(1) 2D Prefix Sum rectangle query using Inclusion-Exclusion
int squareSum(const vvi &pre, int r, int c, int side) {
  return pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
}

// Feasibility check: returns true if there is a subgrid of size `side x side` with sum <= K
bool feasible(const vvi &pre, int N, int K, int side) {
  for (int r = 0; r + side <= N; r++) {
    for (int c = 0; c + side <= N; c++) {
      if (squareSum(pre, r, c, side) <= K) {
        return true;
      }
    }
  }
  return false;
}

void solve() {
  int N, K;
  if (!(cin >> N >> K)) return;

  vvi grid(N, vi(N));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      cin >> grid[i][j];
    }
  }

  // Build 2D Prefix Sum table with 1-based indexing for zero-padding
  vvi pre(N + 1, vi(N + 1, 0));
  for (int i = 1; i <= N; i++) {
    for (int j = 1; j <= N; j++) {
      pre[i][j] = grid[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
    }
  }

  // Binary search on the side length of the subgrid
  int lo = 1, hi = N, res = 0;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (feasible(pre, N, K, mid)) {
      res = mid;
      lo = mid + 1; // Try finding a larger side length
    } else {
      hi = mid - 1;
    }
  }

  cout << res << endl;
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
