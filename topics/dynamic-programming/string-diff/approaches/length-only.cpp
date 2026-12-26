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

int n, m;
string s1, s2;

int dp[5050][5050];

int helper(int i, int j) {
  // pruining

  // base case
  if (i == n && j == m)
    return 0;

  // cache check
  if (dp[i][j] != -1)
    return dp[i][j];

  // transitions
  int res = 1e9;
  if (i < n) {
    res = min(res, helper(i + 1, j) + 1); // -char
  }

  if (j < m) {
    res = min(res, helper(i, j + 1) + 1); // +char
  }

  if (i < n && j < m && s1[i] == s2[j]) { // same char
    res = min(res, helper(i + 1, j + 1) + 1);
  }

  // save and return
  return dp[i][j] = res;
}

void solve() {
  // actual code for problem solving
  cin >> s1 >> s2;
  n = s1.length();
  m = s2.length();

  memset(dp, -1, sizeof(dp));

  cout << helper(0, 0) << endl;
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
