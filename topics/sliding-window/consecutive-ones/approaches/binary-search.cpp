#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, k;
int arr[100001];

bool isPossible(int sz, int k) {
  int zeroes = 0;
  bool flag = false;

  for (int start = 0, end = 0; end < n; end++) {
    if (arr[end] == 0)
      zeroes++;

    while (end - start + 1 > sz) {
      if (arr[start++] == 0)
        zeroes--;
    }

    if (end - start + 1 == sz) {
      if (zeroes <= k)
        flag = true;
    }
  }

  return flag;
}

void solve() {
  // enter code here
  cin >> n >> k;
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }

  int lo = 0, hi = n;
  int res = 0;

  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;

    if (isPossible(mid, k)) {
      res = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }

  cout << res << endl;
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
