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

int N, M;

bool is_valid(int x, int y) {
  return x >= 0 && x < N && y >= 0 && y < M;
}
/** ---------------------------------------- **/

void precompute() {}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

/**
 * solve() - Solves the "One Punch Man" / "Stronger Takahashi" (ABC 213 E) problem.
 * 
 * Objective:
 * Given an N x M grid of open cells ('.') and obstacle walls ('#'), find the
 * minimum number of punches required to travel from (0, 0) to (N-1, M-1).
 * 
 * Movement Rules:
 * 1. Normal Walk (Cost = 0):
 *    Walk 1 step orthogonally (up, down, left, right) to an adjacent '.' cell.
 *    Since this costs 0 punches, the new state is pushed to the FRONT of the deque.
 * 
 * 2. Punch Movement (Cost = 1):
 *    A punch can destroy a 2x2 subgrid of walls. From current position (x, y),
 *    destroying any 2x2 square touching/near (x, y) allows reaching any cell
 *    (nx, ny) within Chebyshev/Manhattan punch reach:
 *    di, dj in [-2, 2] excluding the 4 extreme outer corners (|di| == 2 && |dj| == 2).
 *    This spans a diamond-box of 21 cells reachable in 1 punch.
 *    Since this costs 1 punch, the new state is pushed to the BACK of the deque.
 * 
 * Algorithm:
 * 0-1 BFS (Zero-One Breadth-First Search) using std::deque:
 * - dist[x][y]: Minimum punch count to reach cell (x, y).
 * - done[x][y]: Visited boolean flag to avoid re-expanding processed cells.
 * - Time Complexity: O(N * M * 25) = O(N * M), strictly linear in grid size!
 * - Space Complexity: O(N * M) auxiliary deque and distance table.
 */
void solve() {
  cin >> N >> M;
  vector<string> town(N);
  for (auto &row : town) cin >> row;

  vvi dist(N, vi(M, INF));
  vector<vector<bool>> done(N, vector<bool>(M, false));
  deque<pair<int, int>> dq;

  dist[0][0] = 0;
  dq.push_back({0, 0});

  while (!dq.empty()) {
    int x = dq.front().F;
    int y = dq.front().S;
    dq.pop_front();

    if (done[x][y]) continue;
    done[x][y] = true;

    // Transition 1: Walk to an adjacent '.' cell (Cost = 0)
    for (int k = 0; k < 4; k++) {
      int nx = x + dx[k];
      int ny = y + dy[k];
      if (!is_valid(nx, ny) || town[nx][ny] != '.') continue;
      if (dist[x][y] < dist[nx][ny]) {
        dist[nx][ny] = dist[x][y];
        dq.push_front({nx, ny});
      }
    }

    // Transition 2: Punch a 2x2 wall block and land on any cell in reach (Cost = 1)
    for (int di = -2; di <= 2; di++) {
      for (int dj = -2; dj <= 2; dj++) {
        // Exclude the four diagonal corner extremes: (+-2, +-2)
        if (abs(di) == 2 && abs(dj) == 2) continue;
        int nx = x + di;
        int ny = y + dj;
        if (!is_valid(nx, ny)) continue;
        if (dist[x][y] + 1 < dist[nx][ny]) {
          dist[nx][ny] = dist[x][y] + 1;
          dq.push_back({nx, ny});
        }
      }
    }
  }

  cout << dist[N - 1][M - 1] << endl;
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
