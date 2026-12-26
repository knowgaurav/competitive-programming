#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
  const int MOD = 1e9 + 7;

  int distinctSubseqII(string s) {
    int N = s.length();
    int dp[2002] = {0};
    int prefixSum[2002] = {0}; // prefix sum of dp[0...i]
    int lastSeen[26];
    memset(lastSeen, -1, sizeof(lastSeen));

    dp[0] = prefixSum[0] = 1;

    for (int i = 1; i <= N; i++) {
      dp[i] = prefixSum[i - 1];

      if (lastSeen[s[i - 1] - 'a'] != -1) {
        dp[i] -= prefixSum[lastSeen[s[i - 1] - 'a']];
        dp[i] = (dp[i] + MOD) % MOD;
      }

      lastSeen[s[i - 1] - 'a'] = i - 1;
      prefixSum[i] = (prefixSum[i - 1] + dp[i]) % MOD;
    }

    return (prefixSum[N] - 1 + MOD) % MOD; // remove prefixSum[0] i.e. 1
  }
};
