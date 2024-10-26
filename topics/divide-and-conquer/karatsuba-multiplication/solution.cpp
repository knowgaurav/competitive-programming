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

vector<int> helper(vector<int> &A, vector<int> &B) {
  int degree = A.size();

  if (degree == 1)
    return {A[0] * B[0]};
  if (degree == 2) {
    return {A[0] * B[0], A[0] * B[1] + A[1] * B[0], A[1] * B[1]};
  }

  int mid = degree / 2;
  vi aLeft(A.begin(), A.begin() + mid);
  vi aRight(A.begin() + mid, A.end());
  vi bLeft(B.begin(), B.begin() + mid);
  vi bRight(B.begin() + mid, B.end());

  vi resLeft = helper(aLeft, bLeft);
  vi resRight = helper(aRight, bRight);

  vi aSum(mid), bSum(mid);
  for (int i = 0; i < mid; i++) {
    aSum[i] = aLeft[i] + aRight[i];
    bSum[i] = bLeft[i] + bRight[i];
  }

  vi resMid = helper(aSum, bSum);

  for (int i = 0; i < resMid.size(); i++) {
    if (i < resLeft.size())
      resMid[i] -= resLeft[i];
    if (i < resRight.size())
      resMid[i] -= resRight[i];
  }

  vi res(2 * degree - 1);

  for (int i = 0; i < resLeft.size(); i++) {
    res[i] += resLeft[i];
  }
  for (int i = 0; i < resMid.size(); i++) {
    res[i + mid] += resMid[i];
  }
  for (int i = 0; i < resRight.size(); i++) {
    res[2 * mid + i] += resRight[i];
  }

  return res;
}

void solve() {
  // enter code here
  int N;
  cin >> N;
  vi A(N + 1), B(N + 1);
  for (auto &it : A)
    cin >> it;
  for (auto &it : B)
    cin >> it;

  vi res = helper(A, B);

  for (auto &it : res)
    cout << it << " ";
  cout << endl;
  return;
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
