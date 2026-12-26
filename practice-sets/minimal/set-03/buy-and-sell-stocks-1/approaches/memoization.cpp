#include <bits/stdc++.h>
using namespace std;

#define IOS                                                                    \
  ios::sync_with_stdio(0);                                                     \
  cin.tie(0);                                                                  \
  cout.tie(0);

vector<int> prices;
int dp[(int)1e5][2][2];

int helper(int i, int count, bool flag) {
  if (i == prices.size())
    return 0;

  if (dp[i][count][flag] != -1)
    return dp[i][count][flag];

  int res = 0;

  // can buy
  if (flag) {
    res = max(res, -prices[i] + helper(i + 1, count, !flag));
    res = max(res, helper(i + 1, count, flag));
  } else {
    if (count < 1) {
      res = max(res, prices[i] + helper(i + 1, count + 1, !flag));
    }
    res = max(res, helper(i + 1, count, flag));
  }

  return dp[i][count][flag] = res;
}

int BuyAndSellStock(vector<int> &a) {
  // Complete the function
  memset(dp, -1, sizeof(dp));
  prices = a;
  int count = 0;
  bool flag = true;
  return helper(0, count, flag);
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
