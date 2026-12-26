#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int N;
    int dp[501][501];

    int helper(int i, int j, string &s){
        if(j<i) return 0;
        if(i==j) return 1;

        auto &ret = dp[i][j];
        if(ret!=-1) return ret;

        int res = 0;

        if(s[i] == s[j]){
            res = 2 + helper(i+1, j-1, s);
        }else{
            res = max(res, helper(i+1, j, s));
            res = max(res, helper(i, j-1, s));
        }

        return ret = res;
    }

    int minInsertions(string s) {
        N = s.length();
        int maxLPS = 0;
        memset(dp, -1, sizeof(dp));

        maxLPS = max(maxLPS, helper(0, N-1, s));

        return N-maxLPS;
    }
};
