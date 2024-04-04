#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define int long long
#define endl "\n"
#define MOD 1'000'000'007
#define F first
#define S second

typedef vector<int> vi;
typedef vector<vi> vvi;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

// Can work up to n<=40

// Using zig-zag multiplication and division
int precisenCr(int n, int r) {
  if (r < 0 || r > n)
    return 0;
  int res = 1;

  for (int i = 0; i < r; i++) {
    res *= (n - i);
    res /= (i + 1);
  }

  return res;
}

void solve() {
  // enter code here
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
