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

void print_binary(int num){
    for(int bit=63; bit>=0; bit--){
        if(num & (1LL << bit)) cout << 1;
        else cout << 0;
    }
    cout << endl;
}

long long msb(long long num){
    if(num == 0) return -1;
    else if(num < 0) return 63;
    else{
        int bit;
        for(bit=63; bit>=0; bit--){
            if(num & (1LL << bit)) break;
        }
        return bit;
    }
}

long long rsb(long long num){
    if(num == 0) return -1;
    else return msb(num^(num-1));
}

bool power_of_2( long long num){
    int cnt = 0;
    for(int bit=63; bit>=0; bit--){
        if(num & (1LL << bit)) cnt++;
    }

    if(num > 1) return cnt == 1;
    else return false;
}

long long max_pow_2_divisor(long long num){
    if(num == 0) return -1;
    else{
        return (1LL << rsb(num));
    }
}

long long smallest_2_k_number_greater_than_n(long long num){
    if(num <= 1) return 2;
    else{
        long long res = 1LL << msb(num);
        return ((res) < num ? (1LL << (msb(num)+1)) : res);
    }
}

void solve() {
  // enter code here
  long long N; cin >> N;

  print_binary(N);
  cout << msb(N) << endl;
  cout << rsb(N) << endl;
  cout << power_of_2(N) << endl;
  cout << max_pow_2_divisor(N) << endl;
  cout << smallest_2_k_number_greater_than_n(N) << endl;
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
