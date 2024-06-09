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
vl nums;
int dp[1001][101];

int helper(int i, int x) {
  // base case
  if (i == -1) {
    if (x == 0)
      return 0;
    else
      return 1e9;
  }

  // cache check
  if (dp[i][x] != -1)
    return dp[i][x];

  // transition
  int res = 1e9;
  int minSeen = nums[i];
  for (int j = i - 1; j >= -1; j--) {
    res = min(res, helper(j, x - 1) + minSeen);
    minSeen = min(minSeen, (int)nums[j]);
  }

  // save and return
  return dp[i][x] = res;
}

void solve() {
  // actual code for problem solving
  int k;
  cin >> n >> k;
  nums.assign(n, 0);
  memset(dp, -1, sizeof(dp));

  for (int i = 0; i < n; i++)
    cin >> nums[i];

  cout << helper(n - 1, k) << endl;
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
