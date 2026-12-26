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
#define pii pair<int, int>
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

/**
 * solve() - Solves the "Flight Details" (CSES Investigation) problem.
 * 
 * Objective:
 * Given a directed graph with positive edge weights representing flight routes
 * from city 1 to city N, compute:
 * 1. Minimum total flight cost from city 1 to city N.
 * 2. Number of distinct minimum-cost flight routes, modulo 10^9 + 7.
 * 3. Minimum number of flights (edges/hops) in a minimum-cost route.
 * 4. Maximum number of flights (edges/hops) in a minimum-cost route.
 * 
 * Core Mechanism:
 * Dijkstra's Single-Source Shortest Path coupled with Dynamic Programming on
 * the Shortest Path DAG:
 * - cost[v]: Minimum path cost from 1 to v.
 * - ways[v]: Total number of minimum-cost paths from 1 to v (mod 10^9 + 7).
 * - min_hops[v]: Minimum edge count among all minimum-cost paths from 1 to v.
 * - max_hops[v]: Maximum edge count among all minimum-cost paths from 1 to v.
 * 
 * Transitions on relaxing edge (u -> v with weight w):
 * 1. Strictly strictly shorter path found (cost[v] > cost[u] + w):
 *    - Update cost[v] = cost[u] + w
 *    - Overwrite ways[v] = ways[u]
 *    - Reset min_hops[v] = min_hops[u] + 1
 *    - Reset max_hops[v] = max_hops[u] + 1
 *    - Push {cost[v], v} to the min-priority queue.
 * 
 * 2. Equal shortest path discovered (cost[v] == cost[u] + w):
 *    - Accumulate ways[v] = (ways[v] + ways[u]) % MOD
 *    - Relax min_hops[v] = min(min_hops[v], min_hops[u] + 1)
 *    - Relax max_hops[v] = max(max_hops[v], max_hops[u] + 1)
 *    (No new PQ push is needed since cost[v] hasn't decreased).
 */
void solve() {
  // enter code here
  int N, M; cin >> N >> M;
  vector<vector<pair<int, int>>> adjL(N+1, vector<pair<int, int>>());

  for(int i=0; i<M; i++){
    int u, v, w; cin >> u >> v >> w;
    adjL[u].push_back({v, w});
  }

  vi cost(N+1, INF);
  vi ways(N+1, 0);
  vi min_hops(N+1, 0);
  vi max_hops(N+1, 0);

  priority_queue<pii, vector<pii>, greater<pii>> pq;
  
  pq.push({0, 1});
  cost[1] = 0;
  ways[1] = 1;

  while(!pq.empty()){
    pii curr = pq.top();
    pq.pop();

    int curr_city = curr.S;
    int curr_cost = curr.F;

    for(auto &neighbour : adjL[curr_city]){
        if(cost[neighbour.F] > curr_cost + neighbour.S){
            cost[neighbour.F] = curr_cost + neighbour.S;
            ways[neighbour.F] = ways[curr_city];
            min_hops[neighbour.F] = min_hops[curr_city] + 1;
            max_hops[neighbour.F] = max_hops[curr_city] + 1;

            pq.push({cost[neighbour.F], neighbour.F});
        }else if(cost[neighbour.F] == curr_cost + neighbour.S){
            ways[neighbour.F] = (ways[neighbour.F] + ways[curr_city]) % MOD;
            min_hops[neighbour.F] = min(min_hops[neighbour.F], min_hops[curr_city]+1);
            max_hops[neighbour.F] = max(max_hops[neighbour.F], max_hops[curr_city]+1);
        }
    }
  }

  if(cost[N] == INF){
    cout << -1 << endl;
  }else{
    cout << cost[N] << " " << ways[N] << " " << min_hops[N] << " " << max_hops[N] << endl;
  }
}

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
