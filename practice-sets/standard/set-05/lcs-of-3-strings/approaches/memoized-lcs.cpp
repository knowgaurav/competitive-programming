#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int n, m, o;
string x, y, z;
vector<vvl> dp;

int helper(int i, int j, int k) {
  // base case
  if (i >= n || j >= m || k >= o)
    return 0;

  // cache check
  if (dp[i][j][k] != -1)
    return dp[i][j][k];

  // transitions
  int res = 0;

  if (x[i] == y[j] && y[j] == z[k]) {
    res = 1 + helper(i + 1, j + 1, k + 1);
  } else {
    res = max(res, helper(i + 1, j, k));
    res = max(res, helper(i, j + 1, k));
    res = max(res, helper(i, j, k + 1));
  }

  // save and return
  return dp[i][j][k] = res;
}

void solve() {
  // actual code for problem solving
  cin >> n >> m >> o;
  cin >> x >> y >> z;

  dp.assign(n, vvl(m, vl(o, -1)));

  cout << helper(0, 0, 0) << endl;
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
