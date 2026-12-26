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

vector<vector<int>> graph;
vector<int> A;
vector<int> maxSubtreeLen;
vector<int> ans;

void preDFS(int curr, int par) {
  maxSubtreeLen[curr] = A[curr];
  int tempMaxi = 0;

  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    preDFS(child, curr);
    tempMaxi = max(tempMaxi, maxSubtreeLen[child]);
  }

  maxSubtreeLen[curr] += tempMaxi;
}

void dfs(int curr, int par, int upLen) {
  int max1 = 0, max2 = 0;
  int node1 = 0, node2 = 0;

  // consider subtrees
  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    if (max1 < maxSubtreeLen[child]) {
      max2 = max1;
      max1 = maxSubtreeLen[child];
      node2 = node1;
      node1 = child;
    } else if (max2 < maxSubtreeLen[child]) {
      max2 = maxSubtreeLen[child];
      node2 = child;
    }
  }

  // consider parent
  if (max1 < upLen) {
    max2 = max1;
    node2 = node1;
    max1 = upLen;
    node1 = par;
  } else if (max2 < upLen) {
    max2 = upLen;
    node2 = par;
  }

  ans[curr] = max1 + max2 + A[curr];

  for (int child : graph[curr]) {
    if (child == par) {
      continue;
    }

    int newUpLen = 0;

    if (node1 != child) {
      newUpLen = max1 + A[curr];
    } else {
      newUpLen = max2 + A[curr];
    }

    newUpLen = max(newUpLen, A[curr]);

    dfs(child, curr, newUpLen);
  }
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
  maxSubtreeLen.assign(n + 1, 0);
  ans.assign(n + 1, 0);
  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }

  preDFS(1, -1);
  dfs(1, -1, 0);

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << endl;
  }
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
