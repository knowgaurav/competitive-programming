#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int minimumXor(vector<int> &arr) {
  int n = arr.size();
  int res = INT_MAX;

  sort(arr.begin(), arr.end());

  for (int i = 1; i < n; i++) {
    res = min(res, arr[i] ^ arr[i - 1]);
  }

  return res;
}

void solve() {
  // actual code for problem solving
  vector<int> arr = {2, 3, 7, 6, 4};
  int ans = minimumXor(arr);
  cout << ans << endl;
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
