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

string s1, s2;
int n, m;
int dp[3030][3030];
int back[3030][3030];

int helper(int i, int j) {
  // pruining

  // basecase
  if (i == n || j == m)
    return 0;

  // cache check
  if (dp[i][j] != -1)
    return dp[i][j];

  // transitions
  int res = 0;
  if (s1[i] == s2[j]) {
    if (helper(i + 1, j + 1) + 1 > res) {
      res = helper(i + 1, j + 1) + 1;
      back[i][j] = 0;
    }
  }

  if (i < n) {
    if (helper(i + 1, j) > res) {
      res = helper(i + 1, j);
      back[i][j] = 1;
    }
  }

  if (j < m) {
    if (helper(i, j + 1) > res) {
      res = helper(i, j + 1);
      back[i][j] = 2;
    }
  }

  // save and return
  return dp[i][j] = res;
}

string printLCS(int i, int j) {
  if (i == n || j == m)
    return "";

  string res = "";

  if (back[i][j] == 0) {
    res += s1[i];
    res += printLCS(i + 1, j + 1);
  } else if (back[i][j] == 1) {
    res += printLCS(i + 1, j);
  } else {
    res += printLCS(i, j + 1);
  }

  return res;
}

void solve() {
  // actual code for problem solving
  cin >> s1 >> s2;
  n = s1.length();
  m = s2.length();

  memset(dp, -1, sizeof(dp));
  memset(back, -1, sizeof(back));

  helper(0, 0);

  cout << printLCS(0, 0) << endl;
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
