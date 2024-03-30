#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define int long long
#define MOD 1'000'000'007

typedef vector<long long> vl;
typedef vector<vl> vvl;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int n;
int activites[(int)1e5 + 5][3];
int dp[(int)1e5 + 5][4];

int helper(int curr, int prev) {
  // base cache
  if (curr == n)
    return 0;

  // cache check
  if (dp[curr][prev] != -1) {
    return dp[curr][prev];
  }

  // transitions
  int res = -1e9;

  for (int k = 0; k < 3; k++) {
    if (prev != k) {
      res = max(res, activites[curr][k] + helper(curr + 1, k));
    }
  }

  return dp[curr][prev] = res;
}

void solve() {
  // actual code for problem solving
  cin >> n;
  memset(dp, -1, sizeof(dp));

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < 3; j++) {
      cin >> activites[i][j];
    }
  }

  cout << helper(0, 3) << newl;
}

signed main() {
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
