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

vector<string> grid(9, string(9, '.'));

bool validRow(int row, char &val) {
  for (int col = 0; col < 9; col++) {
    if (grid[row][col] == val)
      return false;
  }

  return true;
}

bool validCol(int col, char &val) {
  for (int row = 0; row < 9; row++) {
    if (grid[row][col] == val)
      return false;
  }

  return true;
}

int startX[] = {0, 3, 6};
int startY[] = {0, 3, 6};
int endX[] = {2, 5, 8};
int endY[] = {2, 5, 8};

bool validSubBox(int row, int col, char &val) {
  int rangeX = row / 3, rangeY = col / 3;

  for (int i = startX[rangeX]; i <= endX[rangeX]; i++) {
    for (int j = startY[rangeY]; j <= endY[rangeY]; j++) {
      if (grid[i][j] == val) {
        return false;
      }
    }
  }

  return true;
}

bool helper() {
  bool flag = true;

  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (grid[i][j] == '.') {
        flag = false;

        for (char ch = '1'; ch <= '9'; ch++) {
          if (validRow(i, ch) && validCol(j, ch) && validSubBox(i, j, ch)) {
            grid[i][j] = ch;
            if (helper())
              return true;
            grid[i][j] = '.';
          }
        }

        return false;
      }
    }
  }

  if (flag) {
    for (int i = 0; i < 9; i++) {
      for (int j = 0; j < 9; j++) {
        cout << grid[i][j];
      }
      cout << endl;
    }
  }

  return flag;
}

void solve() {
  // enter code here
  for (auto &row : grid) {
    for (auto &cell : row)
      cin >> cell;
  }

  helper();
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
