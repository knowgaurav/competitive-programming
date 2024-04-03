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

void solve() {
  // enter code here
  int n;
  cin >> n;
  int arr[n];
  int sum = 0;

  for (int i = 0; i < n; i++) {
    cin >> arr[i];
    sum += arr[i];
  }

  int pow2 = 1;
  for (int i = 0; i < n - 1; i++) {
    pow2 = (pow2 * 2) % MOD;
  }

  int ans = (pow2 * sum) % MOD;
  cout << (ans % MOD + MOD) % MOD << endl;
}

/* Helps to find sum of all subsets of an array
   Time Complexity is O(N) which far lower than the brute force where we
   generate all the subsets in O(2^n)
*/

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
