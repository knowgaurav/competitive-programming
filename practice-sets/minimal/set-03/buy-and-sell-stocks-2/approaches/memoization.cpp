#include <bits/stdc++.h>
using namespace std;

#define IOS                                                                    \
  ios::sync_with_stdio(0);                                                     \
  cin.tie(0);                                                                  \
  cout.tie(0);

vector<int> prices;
int dp[(int)1e5][2];

int helper(int i, bool flag) {
  if (i == prices.size())
    return 0;

  if (dp[i][flag] != -1)
    return dp[i][flag];

  int res = 0;

  // can buy
  if (flag) {
    res = max(res, -prices[i] + helper(i + 1, !flag));
    res = max(res, helper(i + 1, flag));
  } else { // can sell
    res = max(res, prices[i] + helper(i + 1, !flag));
    res = max(res, helper(i + 1, flag));
  }

  return dp[i][flag] = res;
}

int BuyAndSellStock(vector<int> &a) {
  // Complete the function
  memset(dp, -1, sizeof(dp));
  prices = a;
  bool flag = true;
  return helper(0, flag);
}

int main() {
  IOS

      int t;
  cin >> t;

  while (t--) {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; ++i) {
      cin >> a[i];
    }

    cout << BuyAndSellStock(a) << "\n";
  }

  return 0;
}
