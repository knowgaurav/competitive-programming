#include <bits/stdc++.h>
using namespace std;

string s;
int dp[1001][1001];

bool isPalindrome(int l, int r) {
  // base case
  if (r - l + 1 <= 1)
    return true;

  // cache check
  if (dp[l][r] != -1)
    return dp[l][r];

  // transition
  bool res = (s[l] == s[r]) && isPalindrome(l + 1, r - 1);

  // save and return
  dp[l][r] = res;
}

int main() {
  cin >> s;
  int n = (int)s.length();
  int res = 0;
  memset(dp, -1, sizeof(dp));

  for (int st = 0; st < n; st++) {
    for (int en = st; en < n; en++) {
      if (isPalindrome(st, en)) {
        res = max(res, en - st + 1);
      }
    }
  }

  cout << res << endl;

  return 0;
}
