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

int n, k;
int arr[1010];
int pre[1010];

int dp[1010][1010];
int done[1010][1010];

int rec(int i, int k) {
  // pruning
  if (k < 0)
    return -1e9;

  // base case
  if (i < 0) {
    if (k == 0)
      return 0;
    return -1e9;
  }

  // cache check
  if (done[i][k])
    return dp[i][k];

  // transitions
  int res = 0;
  // take
  for (int j = 1; j <= i + 1; j++) {
    res = max(res, rec(i - j, k - 1) + pre[i + 1] - pre[i - j + 1]);
  }
  // skip
  res = max(res, rec(i - 1, k));

  // save and return
  done[i][k] = 1;
  return dp[i][k] = res;
}

void solve() {
  // actual code for problem solving
  cin >> n >> k;
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }

  for (int i = 1; i <= n; i++) {
    pre[i] = arr[i - 1] + pre[i - 1];
  }

  cout << rec(n - 1, k) << endl;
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
