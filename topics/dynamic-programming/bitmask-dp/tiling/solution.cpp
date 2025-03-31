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

// 2nd Approach

#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set                                                            \
  tree<int, null_type, less<int>, rb_tree_tag,                                 \
       tree_order_statistics_node_update>

#define int long long
#define pb push_back
#define endl '\n'
const int mod = 1e9 + 7;
const long long INF = 1e18;

void init() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int n, m;
int dp[13][13][(1 << 13) - 1];

int f(int row, int col, int mask) {

  if (row == n)
    return ((1 << m) - 1) == mask;

  if (dp[row][col][mask] != -1)
    return dp[row][col][mask];

  int currBit = ((mask >> col) & 1);
  int prevBit = -1;
  if (col) {
    prevBit = ((mask >> (col - 1)) & 1);
  }

  int newRow, newCol;
  if (col == m - 1) {
    newRow = row + 1;
    newCol = 0;
  } else {
    newRow = row;
    newCol = col + 1;
  }

  int ans = 0;

  // upper one is empty
  if (row != 0 && currBit == 0) {
    int newMask = (mask | (1 << col));
    ans += f(newRow, newCol, newMask);
  }
  // left one is empty
  else if (col && prevBit == 0) {
    int newMask = (mask | (1 << col) | (1 << (col - 1)));
    ans += f(newRow, newCol, newMask);
    newMask = (mask & (~(1 << col))); // setting the current bit to 0
    ans += f(newRow, newCol, newMask);
  }
  // both occupied
  else {
    int newMask = (mask & (~(1 << col))); // setting the current bit to 0
    ans += f(newRow, newCol, newMask);
  }

  return dp[row][col][mask] = ans;
}

void solve() {
  cin >> n >> m;

  memset(dp, -1, sizeof(dp));

  cout << f(0, 0, 0) << endl;
}

int32_t main() {

  init();
  // clock_t time_req;
  // time_req = clock();

  int _t = 1;
  cin >> _t;
  while (_t--)
    solve();

  // time_req = clock() - time_req;
  // cout << endl << "Time Taken is ";
  // cout << (float)time_req / CLOCKS_PER_SEC << " Seconds" << endl;
}