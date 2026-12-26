#include <bits/stdc++.h>
using namespace std;

int N;
vector<pair<int, int>> counts;
int dp[101][101][101];

int helper(int lvl, int ones, int zeroes){
    if(lvl == N){
        return 0;
    }

    if(dp[lvl][ones][zeroes] != -1){
        return dp[lvl][ones][zeroes];
    }

    int res = 0;

    // pick
    if(counts[lvl].first <= ones && counts[lvl].second <= zeroes){
        res = max(res, 1 + helper(lvl+1, ones-counts[lvl].first, zeroes-counts[lvl].second));
    }

    // not pick
    res = max(res, helper(lvl+1, ones, zeroes));

    return dp[lvl][ones][zeroes] = res;
}

int findMaxSubset(vector<string> &v, int x, int y)
{
    N = v.size();
    counts.clear();

    for(int i=0; i<N; i++){
        int ones = 0, zeroes = 0;

        for(int j=0; j<v[i].size(); j++){
            if(v[i][j] == '1') ones++;
            else zeroes++;
        }

        counts.push_back({ones, zeroes});
    }

    memset(dp, -1, sizeof(dp));

    return helper(0, y, x);
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, x, y;
    cin >> n >> x >> y;
    vector<string> v(n);
    for (auto &i : v)
    {
        cin >> i;
    }
    cout << findMaxSubset(v, x, y) << '\n';
    return 0;
}
