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

string s;
int n;

void solve() {
  // actual code for problem solving
  cin >> n;
  cin >> s;

  int dp[n + 1];
  int sum[n + 1];
  int lastSeen[26];

  dp[0] = 1;
  sum[0] = 1;
  memset(lastSeen, 0, sizeof(lastSeen));

  for (int i = 1; i <= n; i++) {
    dp[i] = sum[i - 1];

    if (lastSeen[s[i - 1] - 'a'] > 0) {
      dp[i] -= sum[lastSeen[s[i - 1] - 'a'] - 1];
    }

    sum[i] = dp[i] + sum[i - 1];
    lastSeen[s[i - 1] - 'a'] = i;
  }

  cout << sum[n] << endl;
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
