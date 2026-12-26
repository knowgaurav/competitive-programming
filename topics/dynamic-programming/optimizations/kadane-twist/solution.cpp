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

struct arrPrefixSuffixKadane {
  int totalSum;
  int maxPrefixSum;
  int maxSuffixSum;
  int kadaneSum;

  arrPrefixSuffixKadane() {
    totalSum = maxPrefixSum = maxSuffixSum = 0;
    kadaneSum = -1e5;
  }

  void calculate(vi &arr) {
    int N = arr.size();

    for (int &num : arr) {
      totalSum += num;
    }

    int prefixSum = arr[0];
    maxPrefixSum = arr[0];
    for (int i = 1; i < N; i++) {
      prefixSum += arr[i];
      maxPrefixSum = max(maxPrefixSum, prefixSum);
    }

    int suffixSum = arr[N - 1];
    maxSuffixSum = arr[N - 1];
    for (int i = N - 2; i >= 0; i--) {
      suffixSum += arr[i];
      maxSuffixSum = max(maxSuffixSum, suffixSum);
    }

    int currSum = 0;
    for (int i = 0; i < N; i++) {
      kadaneSum = max(kadaneSum, arr[i]);

      currSum += arr[i];
      if (currSum < 0) {
        currSum = 0;
      } else {
        kadaneSum = max(kadaneSum, currSum);
      }
    }
  }
};

arrPrefixSuffixKadane merge(arrPrefixSuffixKadane &s1,
                            arrPrefixSuffixKadane &s2) {
  arrPrefixSuffixKadane res;

  res.kadaneSum =
      max({s1.kadaneSum, s2.kadaneSum, s1.maxSuffixSum + s2.maxPrefixSum});
  res.maxPrefixSum = max(s1.maxPrefixSum, s1.totalSum + s2.maxPrefixSum);
  res.maxSuffixSum = max(s2.maxSuffixSum, s2.totalSum + s1.maxSuffixSum);
  res.totalSum = s1.totalSum + s2.totalSum;

  return res;
}

vvi arr;

void solve() {
  // enter code here
  int N, M;
  cin >> N >> M;
  arr.assign(N, vi());

  for (int i = 0; i < N; i++) {
    int l;
    cin >> l;
    for (int j = 0; j < l; j++) {
      int x;
      cin >> x;
      arr[i].pb(x);
    }
  }

  arrPrefixSuffixKadane arrInfo[N];

  for (int i = 0; i < N; i++) {
    arrInfo[i].calculate(arr[i]);
  }

  arrPrefixSuffixKadane res;
  for (int i = 0; i < M; i++) {
    int idx;
    cin >> idx;
    if (i == 0) {
      res = arrInfo[idx - 1];
      continue;
    }
    res = merge(res, arrInfo[idx - 1]);
  }

  cout << res.kadaneSum << endl;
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
