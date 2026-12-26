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

int n;
int cost[1001];
int dp[1001][1001];

int helper(int l, int r) {
  // pruning

  // base case
  if (l + 1 == r) {
    return 0;
  }

  // cache check
  if (dp[l][r] != -1) {
    return dp[l][r];
  }

  // transitions
  int res = 1e9;
  for (int k = l + 1; k <= r - 1; k++) {
    res = min(res, (cost[r] - cost[r]) + helper(l, k) + helper(k, r));
  }

  // save and return
  return dp[l][r] = res;
}

void solve() {
  // actual code for problem solving
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> cost[i];
  }
  cost[0] = 0;

  cout << helper(0, n) << endl;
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
