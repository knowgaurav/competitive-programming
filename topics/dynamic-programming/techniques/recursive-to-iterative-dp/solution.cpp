// Difficulty: Pro
// Tags: DP, State Rotation, Iterative DP
// Time: O(a*b)
// Space: O(a*b)
// Note: This is a conversion of a recursive DP solution to an iterative one.

#include <bits/stdc++.h>
using namespace std;

int dp[1001][1001];
int a, b;

// int rec (int x, int y) {
//     // pruning

//     // base case
//     if (x == 0 and y == 0) return 0;
//     // cache check
//     if (dp[x][y] != -1) return dp[x][y];
//     // transition
//     int ans = 0;
//     for (int z = 0; z < x; z++) {
//         if (rec (z, x) == 0) {
//             ans = 1;
//             break;
//         }
//     }

//     for (int z = 0; z < y; z++) {
//         if (rec (z, y) == 0) {
//             ans = 1;
//             break;
//         }
//     }

//     for (int z = 0; z < min(x, y); z++) {
//         if (rec (x - z, y - z) == 0) {
//             ans = 1;
//             break;
//         }
//     }

//     // save and return
//     return dp[x][y] = ans;
// }

void solve() {
  cin >> a >> b;

  for (int x = 0; x <= a; x++) {
    for (int y = 0; y <= b; y++) {

      if (x == 0 and y == 0)
        dp[x][y] = 0;

      int ans = 0;
      for (int z = 0; z < x; z++) {
        if (dp[z][y] == 0) {
          ans = 1;
          break;
        }
      }

      for (int z = 0; z < y; z++) {
        if (dp[z][y] == 0) {
          ans = 1;
          break;
        }
      }

      for (int z = 0; z < min(x, y); z++) {
        if (dp[x - z][y - z] == 0) {
          ans = 1;
          break;
        }
      }
      dp[x][y] = ans;
    }
  }

  cout << dp[a][b] << "\n";
}

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  // int t; cin>>t; while(t--)
  solve();

  return 0;
}
