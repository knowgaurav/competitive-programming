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

int N;
string t = "0100";
int dp[100100][17];

int helper(int lvl, int last3) {
  // base case
  if (lvl == N) {
    return 1;
  }

  // cache check
  if (dp[lvl][last3] != -1) {
    return dp[lvl][last3];
  }

  // transitions
  int ans = 0;
  if (lvl >= 3 && last3 == 2) {
    ans = helper(lvl + 1, 5); // 010 -> 101
  } else {
    ans = helper(lvl + 1, (last3 << 1 | 0) & 7);
    ans += helper(lvl + 1, (last3 << 1 | 1) & 7);
  }

  // save and return
  return dp[lvl][last3] = ans;
}

void solve() {
  // actual code for problem solving
  cin >> N;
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
