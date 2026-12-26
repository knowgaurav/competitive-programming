#include <iostream>
#include <string>
#include <vector>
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

void solve() {
  // enter code here
  string s;
  cin >> s;
  int n = s.length();

  string temp = "#";

  for (char ch : s) {
    temp += ch;
    temp += '#';
  }

  vi p(2 * n + 1, 1);
  int l = -1, r = 0;

  // Manacher's Algorithm
  for (int i = 0; i < 2 * n + 1; i++) {
    p[i] = max(0LL, min(r - i, p[l + r - i]));

    // check for boundary extension
    while (i - p[i] >= 0 && i + p[i] < 2 * n + 1 &&
           temp[i - p[i]] == temp[i + p[i]]) {
      p[i]++;
    }

    // update boundary
    if (i + p[i] > r) {
      l = i - p[i];
      r = i + p[i];
    }
  }

  int res = 0, startIdx = -1;

  for (int i = 1; i < 2 * n + 1; i++) {
    if (p[i] > res) {
      res = p[i];
      startIdx = i;
    }
  }

  if ((res - 1) % 2) {
    cout << s.substr(1 + startIdx / 2 - res / 2, res - 1);
  } else {
    cout << s.substr(startIdx / 2 - res / 2, res - 1);
  }

  cout << endl;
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
