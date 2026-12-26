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
string T = "010";
int dp[100100][4];

int helper(int lvl, int prefixMatch) {
  // pruning
  if (prefixMatch == 3)
    return 0;

  // base case
  if (lvl == N)
    return 1;

  // cache check
  if (dp[lvl][prefixMatch] != -1)
    return dp[lvl][prefixMatch];

  // transitions
  int res = 0;
  res +=
      helper(lvl + 1,
             prefixMatch + 1); // if current choice matches with T[prefixMatch]
  res += helper(
      lvl + 1,
      prefixMatch); // if current choice doesn't matches with T[prefixMatch]

  // save and return
  return dp[lvl][prefixMatch] = res;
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
