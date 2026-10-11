#include <bits/stdc++.h>
using namespace std;

// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// template <typename T> using ordered_set = tree<T, null_type, less<T>,
// rb_tree_tag, tree_order_statistics_node_update>; template <typename T,
// typename R> using ordered_map = tree<T, R, less<T>, rb_tree_tag,
// tree_order_statistics_node_update>;
/*
    *s.find_by_order(k)     // kth element;
    s.order_of_key(k)       // number of elements less than k (first elements in
   case of map)
*/

long double PI = acos(-1.0);
const long double EPS = 1e-9;
const long long INF = 1e18;
const int MAXN = 1e6 + 1;

// clang-format off
#define int long long
#define endl '\n'
#define MOD 1'000'000'007
#define F first
#define S second
#define B begin()
#define E end()
#define pb push_back
#define eb emplace_back
#define sz(v) (int)((v).size())
#define rep(i, s, f) for (i = s; i < f; i++)
#define print(v) for(auto &z:v){cout<<z<<' ';cout<<'\n'}
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sortall(x) sort(all(x))
//<<fixed << setprecision(9)
// clang-format on

// Operator overloads
template <typename T1, typename T2>
istream &operator>>(istream &istream, pair<T1, T2> &p) {
  return (istream >> p.first >> p.second);
}
template <typename T> istream &operator>>(istream &istream, vector<T> &v) {
  for (auto &it : v)
    cin >> it;
  return istream;
}
template <typename T1, typename T2>
ostream &operator<<(ostream &ostream, const pair<T1, T2> &p) {
  return (ostream << p.first << " " << p.second);
}
template <typename T>
ostream &operator<<(ostream &ostream, const vector<T> &c) {
  for (auto &it : c)
    cout << it << " ";
  return ostream;
}

int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

typedef vector<int> vi;
typedef vector<vi> vvi;

/** --- Add Global Variables & Functions --- **/
string yes = "YES\n", no = "NO\n";
/** ---------------------------------------- **/

void precompute() {}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

// Global graph structures
// adjL: Adjacency list storing undirected repairable roads
// visited: Visited flag array for DFS component traversal
vvi adjL;
vi visited;

/**
 * dfs(node) - Explores the connected component containing `node`.
 * 
 * Traverses all reachable, unvisited neighboring cities via existing roads.
 * Computes and returns the total number of cities (component_size) in this
 * connected component.
 * 
 * Time Complexity: O(V_comp + E_comp)
 * Space Complexity: O(V_comp) auxiliary recursion stack
 */
int dfs(int node){
    visited[node] = 1;

    int count = 1;

    for(int &neighbour : adjL[node]){
        if(!visited[neighbour]){
            count += dfs(neighbour);
        }
    }

    return count;
}

/**
 * solve() - Processes a single test case for Gotham Rises / Roads & Libraries.
 * 
 * Variables:
 * - N: Number of cities (nodes 1..N)
 * - M: Number of potential roads (edges)
 * - c: Cost to build a library/facility in a city
 * - r: Cost to repair a single road
 * 
 * Core Decision Logic:
 * 1. If road repair cost (r) > facility cost (c):
 *    Repairing roads is strictly more expensive than building a facility directly.
 *    The optimal strategy is purely greedy: build a facility in every city.
 *    Cost = component_size * c (or globally N * c). No roads are repaired.
 * 
 * 2. If road repair cost (r) <= facility cost (c):
 *    Repairing roads is cheaper than or equal to building facilities.
 *    For every connected component of size S:
 *    - Build exactly 1 facility in the component (cost = c).
 *    - Connect the remaining (S - 1) cities using a Spanning Tree of roads
 *      (cost = (S - 1) * r).
 *    - Total component cost = c + (S - 1) * r.
 *    Citizens cannot travel across disjoint components, so each component
 *    requires at least one facility.
 * 
 * 64-bit Safety:
 * Handled via `#define int long long` to prevent overflow when N * c ~ 10^10.
 */
void solve() {
  // enter code here
  int N, M, r, c; cin >> N >> M >> c >> r;
  adjL.assign(N+1, vi());

  for(int i=0; i<M; i++){
    int u, v; cin >> u >> v;
    adjL[u].push_back(v);
    adjL[v].push_back(u);
  }

  visited.assign(N+1, 0);
  int res = 0;

  for(int i=1; i<=N; i++){
    if(!visited[i]){
        int component_size = dfs(i);
        
        if(r > c){
            res += (component_size * c);
        }else{
            res += (c + (component_size - 1) * r);
        }
    }
  }

  cout << res << endl;
}

int32_t main() {
  init();
  int t = 1;
  cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
