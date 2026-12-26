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

class WeightedDSU {
    vector<pair<int, int>> parent; // {parent, weight_diff}
    vi size;

public:
    WeightedDSU() {
        parent.assign(MAXN, {0, 0});
        size.assign(MAXN, 1);
        for (int i = 0; i < MAXN; i++) {
            parent[i].first = i;
        }
    }

    pair<int, int> findParent(int X) {
        if (parent[X].first == X) {
            return {X, 0};
        }
        int par = parent[X].first;
        pair<int, int> rootInfo = findParent(par);
        
        // Path Compression: Point directly to root
        parent[X].first = rootInfo.first;
        // Update weight: Dist to parent + Dist parent to root
        parent[X].second += rootInfo.second; 
        
        return parent[X];
    }

    void relate(int X, int Y, int Z) {
        auto rx = findParent(X);
        auto ry = findParent(Y);
        
        int rootX = rx.first;
        int rootY = ry.first;
        int distX = rx.second;
        int distY = ry.second;

        if (rootX != rootY) {
            if (size[rootX] > size[rootY]) {
                swap(rootX, rootY);
                swap(distX, distY);
                Z = -Z;
            }
            // Attach rootX to rootY
            parent[rootX].first = rootY;
            parent[rootX].second = distY - distX - Z;
            size[rootY] += size[rootX];
        }
    }

    void diff(int X, int Y) {
        auto rx = findParent(X);
        auto ry = findParent(Y);

        if (rx.first != ry.first) {
            cout << "?" << endl;
        } else {
            // Val[Y] - Val[X] = (Val[Root] + distY) - (Val[Root] + distX)
            cout << ry.second - rx.second << endl;
        }
    }
};

void solve() {
  // enter code here
  int N, Q;
  cin >> N >> Q;

  WeightedDSU wdsu;

  while(Q--){
    int op, X, Y, Z; cin >> op;

    if(op == 0){
      cin >> X >> Y >> Z;
      wdsu.relate(X, Y, Z);
    }else{
      cin >> X >> Y;
      wdsu.diff(X, Y);
    }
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
