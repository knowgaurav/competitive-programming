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

/*
Solution Approach: (Source - Greedy Algorithm/Dijkstra)

if(n<=m) then O(n^2) solution is acceptable as m<=1000

when n>m then there is very beautiful observation based on Pigeon Hole Principle

when we have 'n' number of array elements where n>m
then C_i_j = (ai-aj)
when we have to do product of all C_i_j's such that i<j and take modulo with m
then we can look at this as
C_i_j=(((ai%m)-(aj%m))+m)%m;
so for calculation of C_i_j we do (ai%m - aj%m)
when n<=m then all n array elements can have different remainders ranging from
0......m-1

But

when n>m then what we observe is a[i]%m can only have m diff values from 0 ...
to....m-1 so other n-m elements will have repeated remainders from range 0 to
m-1 so lets assume n>m and a[i]%m = x and a[i+m]%m = x as well where x is in b/w
0 to m-1 so when we form C_i_j using these two array elements then that C_i_j=0
hence when we take product of C_i_j's then product value becomes = 0
*/

void solve() {
  // enter code here
  int n, m;
  cin >> n >> m;

  if (n > m)
    cout << 0 << endl;
  else {
    vi arr(n, 0);
    for (auto &it : arr)
      cin >> it;
    int i, j, res = 1;

    rep(i, 0, n) {
      rep(j, i + 1, n) {
        int diff = abs(arr[i] - arr[j]);
        res = (res * diff) % m;
      }
    }

    cout << res << endl;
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
