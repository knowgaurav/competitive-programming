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

/**
 * Topological Labelling (Minimal Labels) in a DAG
 * 
 * Goal: Assign unique labels from 1..N such that for every directed edge u -> v,
 *       label[u] < label[v], and the array [label[1], label[2], ..., label[N]] 
 *       is lexicographically as small as possible.
 * 
 * Key Intuition & Invariant:
 * 1. Forward greedy (min-heap Kahn's on original graph) minimizes the topological ordering,
 *    NOT the label array! Assigning label 1 early to a candidate might trap vertex 1 behind
 *    unresolved dependencies, forcing label[1] to be huge.
 * 2. To make label[1] as small as possible, we must make the largest labels (N, N-1, ...)
 *    go to the largest available vertex indices.
 * 3. By reversing every directed edge (u -> v becomes v -> u), a vertex with in-degree 0 in the
 *    reversed graph corresponds to a sink (out-degree 0) in the original graph.
 * 4. We use a max-heap (priority_queue) to greedily pick the available vertex with the LARGEST
 *    vertex index and assign it the LARGEST remaining label (curr_label = N, N-1, down to 1).
 *    This preserves smaller labels for vertices with smaller indices.
 */
void solve() {
  // enter code here
  int N, M; cin >> N >> M;
  vvi adjL(N+1, vi());
  vi in_degree(N+1, 0);

  // Reverse every directed edge: u -> v becomes v -> u in adjL
  for(int i=0; i<M; i++){
    int u, v; cin >> u >> v;
    swap(u, v); // Edge reversal
    adjL[u].push_back(v);
    in_degree[v] += 1;
  }

  vi labels(N+1, -1);
  priority_queue<int> pq; // Max-heap by default: greedily select largest vertex index
  
  // Push all sinks of the original graph (in-degree 0 in reversed graph)
  for(int i=1; i<=N; i++){
    if(in_degree[i] == 0){
        pq.push(i);
    }
  }

  int curr_label = N; // Assign labels backwards from N down to 1

  while(!pq.empty()){
    int curr_node = pq.top(); // Largest vertex index available
    pq.pop();

    labels[curr_node] = curr_label--;

    // Relax dependencies in the reversed graph
    for(int &neighbour : adjL[curr_node]){
        in_degree[neighbour] -= 1;

        if(in_degree[neighbour] == 0){
            pq.push(neighbour);
        }
    }
  }
  
  // Output the lexicographically smallest label array: label[1], label[2], ..., label[N]
  for(int i=1; i<=N; i++){
    cout << labels[i] << " ";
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
