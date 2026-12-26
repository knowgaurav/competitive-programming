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

// O(1) 2D Prefix Sum query for side x side subgrid with top-left corner (r, c)
int squareSum(const vvi &pre, int r, int c, int side) {
  return pre[r + side][c + side] - pre[r][c + side] - pre[r + side][c] + pre[r][c];
}

// Feasibility predicate: true when EVERY side x side subgrid fits under maxSum
bool allSquaresFit(const vvi &pre, int N, int maxSum, int side) {
  for (int r = 0; r + side <= N; r++) {
    for (int c = 0; c + side <= N; c++) {
      if (squareSum(pre, r, c, side) > maxSum) {
        return false;
      }
    }
  }
  return true;
}

void solve() {
  int N, maxSum;
  if (!(cin >> N >> maxSum)) return;

  // Stream-build 2D prefix sums directly on-the-fly to save memory (no raw grid storage needed)
  vvi pre(N + 1, vi(N + 1, 0));
  for (int i = 1; i <= N; i++) {
    for (int j = 1; j <= N; j++) {
      int x;
      cin >> x;
      pre[i][j] = x + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
    }
  }

  // Binary search on side length [1, N]
  int lo = 1, hi = N, res = 0;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (allSquaresFit(pre, N, maxSum, mid)) {
      res = mid;
      lo = mid + 1; // Try finding a larger valid side length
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
