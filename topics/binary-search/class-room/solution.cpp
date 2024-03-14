#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, k;
int arr[100001];

bool isPossible(int distLimit, int k) {
  int prev = arr[0];
  int count = 1;

  for (int i = 0; i < n; i++) {
    if (arr[i] - prev >= distLimit) {
      prev = arr[i];
      count++;
    }
  }

  return count >= k;
}

void solve() {
  // enter code here
  cin >> n >> k;
  for (int i = 0; i < n; i++)
    cin >> arr[i];
  sort(arr, arr + n);

  int lo = 1, hi = arr[n - 1] - arr[0]; // Changed initialization of lo to 1
  int res = -1;

  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (isPossible(mid, k)) {
      res = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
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
