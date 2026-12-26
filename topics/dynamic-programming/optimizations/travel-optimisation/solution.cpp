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

struct monotoneDeque {
  deque<int> dq;

  void clear() { dq.clear(); }

  void insert(int X) {
    while (!dq.empty() && dq.back() > X) {
      dq.pop_back();
    }

    dq.push_back(X);
  }

  void erase(int X) {
    if (!dq.empty() && dq.front() == X) {
      dq.pop_front();
    }
  }

  int getMin() {
    if (!dq.empty())
      return dq.front();
    return INF;
  }
};

int N, M, K;
vi arr, brr;
vvi dp;

void solve() {
  // enter code here
  cin >> N >> M >> K;
  arr.assign(N, 0);
  brr.assign(N, 0);
  for (auto &it : arr)
    cin >> it;
  for (auto &it : brr)
    cin >> it;

  dp.assign(N + 1, vi(M + 1, INF));

  vector<monotoneDeque> dqs(M + 1);
  for (int p = 1; p <= M; p++)
    dqs[p].clear();

  for (int city = 1; city <= N; city++) {
    for (int plane = 0; plane <= M; plane++) {
      if (city == 1) {
        if (plane == 0)
          dp[city][plane] = 0;
        else
          dp[city][plane] = INF;
        continue;
      }

      dp[city][plane] =
          min(dp[city][plane], dp[city - 1][plane] + arr[city - 2]);

      if (plane > 0) {
        int cost = dp[city - 1][plane - 1] + brr[city - 2];
        dqs[plane].insert(cost);

        if (city - K > 1) {
          dqs[plane].erase(dp[city - K - 1][plane - 1] + brr[city - K - 2]);
        }

        dp[city][plane] =
            min(dp[city][plane], dqs[plane].getMin() + brr[city - 1]);
      }
    }
  }

  long long ans = INF;
  for (int plane = 0; plane <= M; plane++)
    ans = min(ans, dp[N][plane]);
  cout << ans << "\n";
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
