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
vl dp;

bool helper(int i) {
  if (i == 0)
    return false;
  if (dp[i] != -1)
    return dp[i];

  bool res = false;

  if (i - 1 >= 0 && !helper(i - 1))
    res = true;
  if (i - 2 >= 0 && !helper(i - 2))
    res = true;
  if (i - 3 >= 0 && !helper(i - 3))
    res = true;

  return dp[i] = res;
}

// 0 1 2 3 4 5 6 7 8
// F T T T F T T T F

void solve() {
  // actual code for problem solving
  cin >> n;
  dp.assign(n + 1, -1);

  if (helper(n))
    cout << "Alice" << endl;
  else
    cout << "Bob" << endl;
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
