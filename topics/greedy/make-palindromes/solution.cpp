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

string s;
int n, q;
vvi prefix;

void processString() {
  prefix.clear();
  prefix.resize(26, vi(n + 1, 0));

  for (int i = 1; i <= n; i++) {
    prefix[s[i - 1] - 'a'][i] = 1;
  }

  for (int i = 0; i < 26; i++) {
    for (int j = 1; j <= n; j++) {
      prefix[i][j] += prefix[i][j - 1];
    }
  }
}

void solve() {
  cin >> s;
  n = s.length();
  cin >> q;

  processString();
  string res = "";

  while (q--) {
    int l, r, k;
    cin >> l >> r >> k;
    int req = 0;

    for (int i = 0; i < 26; i++) {
      if ((prefix[i][r] - prefix[i][l - 1]) % 2 == 1) {
        req++;
      }
    }

    // Decrement req by 1 if the length of the substring is odd
    if ((r - l + 1) % 2 == 1)
      req--;

    if ((req / 2) <= k)
      res += '1';
    else
      res += '0';
  }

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
