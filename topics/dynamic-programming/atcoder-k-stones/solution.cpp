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

int N, K;
vector<int> A, dp;

int helper(int stonesLeft) {
  // base case
  if (stonesLeft == 0)
    return 0;

  // cache check
  if (dp[stonesLeft] != -1)
    return dp[stonesLeft];

  // transitions
  int res = 0;
  for (int i = 0; i < N; i++) {
    if (A[i] <= stonesLeft) {
      if (helper(stonesLeft - A[i]) == 0) {
        res = 1;
      }
    }
  }

  // save and return
  return dp[stonesLeft] = res;
}

void solve() {
  // actual code for problem solving
  cin >> N >> K;
  A.assign(N, 0);
  dp.assign(K + 1, -1);
  for (int i = 0; i < N; i++) {
    cin >> A[i];
  }

  if (helper(K))
    cout << "First" << endl;
  else
    cout << "Second" << endl;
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
