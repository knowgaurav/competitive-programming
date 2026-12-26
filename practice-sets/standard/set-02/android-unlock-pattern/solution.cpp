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

int mid[9][9];

void precompute() {
    for(int i=0; i<9; i++){
        for(int j=0; j<9; j++){
            int x1 = i/3, y1=i%3, x2=j/3, y2=j%3;

            if((x1+x2)%2==0 && (y1+y2)%2==0){
                mid[i][j] = ((x1+x2)/2)*3 + (y1+y2)/2;
            }else{
                mid[i][j] = -1;
            }
        }
    }
}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int N;
vector<int> visited(9);

int helper(int curr, int steps){
    if(steps == 0) return 1;

    visited[curr] = 1;

    int res = 0;

    for(int next=0; next<9; next++){
        if(curr == next || visited[next]) continue;
        int m = mid[curr][next];
        if(m != -1 && !visited[m]) continue;
        res += helper(next, steps-1); 
    }

    visited[curr] = 0;

    return res;
}

void solve() {
  // enter code here
  cin >> N;
  int res = 0;

  for(int curr=0; curr<9; curr++){
    res += helper(curr, N-1);
  }

  cout << res << endl;
}

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  precompute();

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
