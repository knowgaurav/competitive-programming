#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

vector<vector<int>> graph;
vector<vector<int>> dp;
vector<int> A;

void dfs(int curr, int par) {
  dp[curr][0] = 0;
  dp[curr][1] = A[curr];

  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    dfs(child, curr);

    dp[curr][0] += max(dp[child][0], dp[child][1]);
    dp[curr][1] += dp[child][0];
  }
}

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  // actual code for problem solving
  int n;
  cin >> n;

  graph.resize(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;

    graph[u].push_back(v);
    graph[v].push_back(u);
  }

  A.resize(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }

  // dp: n x 2
  dp.resize(n + 1, vector<int>(2, -1));

  dfs(1, -1);

  cout << max(dp[1][0], dp[1][1]) << endl;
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
