// #include <bits/stdc++.h>
// using namespace std;

// // #include<ext/pb_ds/assoc_container.hpp>
// // #include<ext/pb_ds/tree_policy.hpp>
// // using namespace __gnu_pbds;
// // template <typename T> using ordered_set = tree<T, null_type, less<T>,
// // rb_tree_tag, tree_order_statistics_node_update>; template <typename T,
// // typename R> using ordered_map = tree<T, R, less<T>, rb_tree_tag,
// // tree_order_statistics_node_update>;
// /*
//     *s.find_by_order(k)     // kth element;
//     s.order_of_key(k)       // number of elements less than k (first elements
//     in
//    case of map)
// */

// long double PI = acos(-1.0);
// const long double EPS = 1e-9;
// const long long INF = 1e18;
// const int MAXN = 1e6 + 1;

// // clang-format off
// #define int long long
// #define endl '\n'
// #define MOD 1'000'000'007
// #define F first
// #define S second
// #define B begin()
// #define E end()
// #define pb push_back
// #define eb emplace_back
// #define sz(v) (int)((v).size())
// #define rep(i, s, f) for (i = s; i < f; i++)
// #define print(v) for(auto &z:v){cout<<z<<' ';cout<<'\n'}
// #define all(x) (x).begin(), (x).end()
// #define rall(x) (x).rbegin(), (x).rend()
// #define sortall(x) sort(all(x))
// //<<fixed << setprecision(9)
// // clang-format on

// // Operator overloads
// template <typename T1, typename T2>
// istream &operator>>(istream &istream, pair<T1, T2> &p) {
//   return (istream >> p.first >> p.second);
// }
// template <typename T> istream &operator>>(istream &istream, vector<T> &v) {
//   for (auto &it : v)
//     cin >> it;
//   return istream;
// }
// template <typename T1, typename T2>
// ostream &operator<<(ostream &ostream, const pair<T1, T2> &p) {
//   return (ostream << p.first << " " << p.second);
// }
// template <typename T>
// ostream &operator<<(ostream &ostream, const vector<T> &c) {
//   for (auto &it : c)
//     cout << it << " ";
//   return ostream;
// }

// int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
// int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

// typedef vector<int> vi;
// typedef vector<vi> vvi;

// /** --- Add Global Variables & Functions --- **/
// string yes = "YES\n", no = "NO\n";
// /** ---------------------------------------- **/

// void precompute() {}

// inline void init() {
//   ios_base::sync_with_stdio(0);
//   cin.tie(0);
//   cout.tie(0);
// }

// void solve() {
//   // enter code here
//   int L, R, M; cin >> L >> R >> M;
//   int res = 0;

//   int len = R-L+1;

//   // count first partials
//   int startMod = L%M;
//   int firstBlockSize = min(M-startMod, len); // min to check whether entire
//   remaining are mods can be taken or not as the len can be less int sum1 =
//   firstBlockSize%MOD; sum1 = (sum1 * ((startMod +
//   (firstBlockSize-1))%MOD))%MOD;

//   if(sum1%2==0){
//     sum1 = (sum1/2)%MOD;
//   }else{
//     sum1 = (sum1 * ((MOD + 1) / 2)) % MOD; // Multiply by modular inverse of
//     2
//   }

//   if(sum1<0){
//     sum1 += MOD;
//     sum1 %= MOD;
//   }

//   len -= firstBlockSize;

//   // count total overlap
//   int totalOverlaps = len/M;
//   int sum2 = 0;
//   if(totalOverlaps>0){
//     sum2 = totalOverlaps;
//     sum2 = (sum2*((((M-1)*M)/2)%MOD))%MOD;
//     len %= M;
//   }

//   if(sum2<0){
//     sum2 += MOD;
//     sum2 %= MOD;
//   }

//   // count remaining partials
//   int remBlockSize = len;
//   int sum3 = 0;

//   if(remBlockSize>0){
//     sum3 = remBlockSize;
//     sum3 = (sum3 * (0+(remBlockSize-1)))%MOD;

//     if(sum3%2==0){
//       sum3 = (sum3/2)%MOD;
//     }else{
//       sum3 = (sum3 * ((MOD + 1) / 2)) % MOD; // Multiply by modular inverse
//       of 2
//     }
//   }

//   if(sum3<0){
//     sum3 += MOD;
//     sum3 %= MOD;
//   }

//   res = (((sum1 + sum2)%MOD)+sum3)%MOD;
//   cout << res << endl;
// }

// int32_t main() {
//   init();
//   int t = 1;
//   cin >> t;

//   for (int i = 0; i < t; i++) {
//     solve();
//   }

//   return 0;
// }

#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);
const long double EPS = 1e-9;
const long long INF = 1e18;
const int MAXN = 1e6 + 1;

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
#define print(v)                                                               \
  for (auto &z : v) {                                                          \
    cout << z << ' ';                                                          \
    cout << '\n'                                                               \
  }
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sortall(x) sort(all(x))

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

string yes = "YES\n", no = "NO\n";

void precompute() {}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int mod_sum(int a, int d, int n) {
  int temp = (2 * a % MOD + (n - 1) * d % MOD) % MOD;
  int res = (n % MOD) * temp % MOD;
  return (res * ((MOD + 1) / 2)) % MOD;
}

void solve() {
  int L, R, M;
  cin >> L >> R >> M;
  int res = 0;
  int len = R - L + 1;

  int startMod = L % M;
  int firstBlockSize = min(M - startMod, len);
  int sum1 = mod_sum(startMod, 1, firstBlockSize);
  len -= firstBlockSize;

  int totalOverlaps = len / M;
  int msum = (M % MOD * ((M - 1) % MOD)) % MOD;
  msum = (msum * ((MOD + 1) / 2)) % MOD;
  int sum2 = (totalOverlaps % MOD * msum) % MOD;
  len %= M;

  int sum3 = mod_sum(0, 1, len);
  res = (sum1 + sum2 + sum3) % MOD;
  cout << res << endl;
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
