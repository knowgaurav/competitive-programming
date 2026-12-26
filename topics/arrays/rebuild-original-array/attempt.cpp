#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define int long long
#define endl '\n'
#define MOD 1'000'000'007
#define F first
#define S second
#define B begin()
#define E end()
#define pb push_back
#define all(v) v.B, v.E
#define sz(v) (int)((v).size())
#define rep(i, s, f) for (i = s; i < f; i++)
// #define print(v) for(auto &z:v) cout<<z<<' ';cout<<'\n'
//<<fixed << setprecision(9)

typedef vector<int> vi;
typedef vector<vi> vvi;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  // enter code here
  int n, i, j;
  cin >> n;
  int m = 1 << n;
  int arr[m];
  rep(i, 0, m) { cin >> arr[i]; }

  sort(arr, arr + m);

  vi res;
  vi subsetSums;
  unordered_map<int, int> freq;
  freq[0] = 1;

  rep(i, 0, m) {
    int curr = arr[i];
    if (freq.count(curr)) {
      freq[curr]--;
    } else {
      res.pb(curr);

      int k = sz(subsetSums);
      rep(j, 0, k) {
        subsetSums.pb(subsetSums[j] + curr);
        freq[subsetSums[j] + curr]++;
      }

      subsetSums.pb(curr);
    }
  }

  print(res);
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
