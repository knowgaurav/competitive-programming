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

vvl graph(100100);
vl depth(100100);
vl parent(100100);
vi subtreeSz(100100);
vl isLeaf(100100);
vl numChild(100100);

void dfs(int node, int parent, int depth) {
  depth[node] = depth;
  parent[node] = parent;
  numChild[node] = 0;
  subtreeSz[node] = 1;

  for (int v : graph[node]) {
    if (v != parent) {
      numChild[node]++;
      dfs(v, node, depth + 1);
      subtreeSz[node] += subtreeSz[v];
    }
  }

  if (numChild[node] == 0) {
    isLeaf[node] = 1;
  }
}

void solve() {
  // actual code for problem solving
  int n;
  cin >> n;

  // if there are n nodes then the tree will contain n-1 edges. Hence, m=n-1;
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    graph[u].emplace_back(v);
    graph[v].emplace_back(u);
  }

  dfs(1, 0, 0); // srcNode, parent, depth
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
