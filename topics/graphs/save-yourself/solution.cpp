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

int n, m;
vector<string> grid;

bool isValid(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m; }

void solve() {
  // enter code here
  cin >> n >> m;
  queue<pair<int, int>> q1, q2;
  vvi monsterDist(n, vi(m, INT_MAX)), myDist(n, vi(m, INT_MAX));

  for (int i = 0; i < n; i++) {
    string row;
    row.resize(m);
    for (int j = 0; j < m; j++) {
      cin >> row[j];
      if (row[j] == 'M') {
        q1.push({i, j});
        monsterDist[i][j] = 0;
      } else if (row[j] == 'A') {
        q2.push({i, j});
        myDist[i][j] = 0;
      }
    }
    grid.eb(row);
  }

  // Multi-source BFS
  while (!q1.empty()) {
    int sz = q1.size();
    while (sz--) {
      pair<int, int> curr = q1.front();
      q1.pop();

      for (int k = 0; k < 4; k++) {
        int newX = curr.F + dx[k];
        int newY = curr.S + dy[k];

        if (isValid(newX, newY) &&
            (grid[newX][newY] == '.' || grid[newX][newY] == 'A')) {
          monsterDist[newX][newY] = 1 + monsterDist[curr.F][curr.S];
          grid[newX][newY] = 'm';
          q1.push({newX, newY});
        }
      }
    }
  }

  // Level-order BFS
  while (!q2.empty()) {
    int sz = q2.size();
    while (sz--) {
      pair<int, int> curr = q2.front();
      q2.pop();

      for (int k = 0; k < 4; k++) {
        int newX = curr.F + dx[k];
        int newY = curr.S + dy[k];

        if (isValid(newX, newY) &&
            (grid[newX][newY] == '.' || grid[newX][newY] == 'm')) {
          myDist[newX][newY] = 1 + myDist[curr.F][curr.S];
          grid[newX][newY] = '@';
          q2.push({newX, newY});
        }
      }
    }
  }

  int canReach = 0, minDist = INT_MAX;

  for (int i = 0; i < n; i++) {
    if (myDist[i][0] != INT_MAX) {
      if (myDist[i][0] < monsterDist[i][0]) {
        canReach = true;
        minDist = min({minDist, myDist[i][0]});
      }
    }

    if (myDist[i][m - 1] != INT_MAX) {
      if (myDist[i][m - 1] < monsterDist[i][m - 1]) {
        canReach = true;
        minDist = min({minDist, myDist[i][m - 1]});
      }
    }
  }

  for (int j = 0; j < m; j++) {
    if (myDist[0][j] != INT_MAX) {
      if (myDist[0][j] < monsterDist[0][j]) {
        canReach = true;
        minDist = min({minDist, myDist[0][j]});
      }
    }

    if (myDist[n - 1][j] != INT_MAX) {
      if (myDist[n - 1][j] < monsterDist[n - 1][j]) {
        canReach = true;
        minDist = min({minDist, myDist[n - 1][j]});
      }
    }
  }

  if (!canReach) {
    cout << "NO" << endl;
  } else {
    cout << "YES" << endl;
    cout << minDist << endl;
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
