#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, m, k;
int arr[1000001], brr[1000001];

bool isPossible(int num, int k) {
  int count = 0;

  for (int i = 0; i < n; i++) {
    int rem = upper_bound(brr, brr + m, num - arr[i]) - brr;
    count += rem;
  }

  return count >= k;
}

void solve() {
  // enter code here
  cin >> n >> m >> k;
  for (int i = 0; i < n; i++)
    cin >> arr[i];
  for (int j = 0; j < m; j++)
    cin >> brr[j];

  sort(arr, arr + n);
  sort(brr, brr + m);

  int lo = arr[0] + brr[0];
  int hi = arr[n - 1] + brr[m - 1];
  int res = -1;

  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;

    if (isPossible(mid, k)) {
      res = mid;
      hi = mid - 1;
    } else {
      lo = mid + 1;
    }
  }

  cout << res << "\n";
}

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int t = 1;
  cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
