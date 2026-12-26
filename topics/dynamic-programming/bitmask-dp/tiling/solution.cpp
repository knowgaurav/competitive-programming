#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 998244353;
const int MAXN = 20;

// void init_code() {
// #ifndef ONLINE_JUDGE
//     freopen("inputf.txt", "r", stdin);
//     freopen("outputf.txt", "w", stdout);
//     freopen("error.txt", "w", stderr);
// #endif
// }

int n, m;
int dp[13][1 << 13];

void generateall(int j, int prevmask, int new_mask, vector<int> &combinations) {
  if (j == m) {
    combinations.push_back(new_mask);
    return;
  }
  int copymask = prevmask;
  if (copymask & (1 << j)) {
    generateall(j + 1, prevmask, new_mask, combinations);
  }
  if (!(copymask & (1 << j))) {
    generateall(j + 1, prevmask, new_mask | (1 << j), combinations);
  }
  if (j + 1 < m && !(copymask & (1 << j)) && !(copymask & (1 << (j + 1)))) {
    generateall(j + 2, prevmask, new_mask, combinations);
  }
}

int rec(int i, int mask) {
  if (i == n) {
    if (mask == 0)
      return 1;
    else
      return 0;
  }
  if (dp[i][mask] != -1) {
    return dp[i][mask];
  }
  int ans = 0;
  vector<int> combinations;
  generateall(0, mask, 0, combinations);
  for (auto it : combinations) {
    ans = (ans + rec(i + 1, it));
  }
  return dp[i][mask] = ans;
}

void solve() {
  cin >> n >> m;
  memset(dp, -1, sizeof(dp));
  cout << rec(0, 0) << endl;
}

signed main() {
  // init_code();
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
