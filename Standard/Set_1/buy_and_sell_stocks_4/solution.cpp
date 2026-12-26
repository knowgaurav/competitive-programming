#include <bits/stdc++.h>
using namespace std;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

int N, K;
vector<vector<vector<long long>>> dp;

long long get_max_profit(vector<int> &prices, int day, int flag, int count){
    if(count > K) return -1e9;

    if(day == N){
        return 0;
    }

    if(dp[day][flag][count] != -1){
        return dp[day][flag][count];
    }

    long long res = 0;

    if(flag){
        res = max(res, get_max_profit(prices, day+1, !flag, count) - prices[day]);
    }else{
        res = max(res, get_max_profit(prices, day+1, !flag, count+1) + prices[day]);
    }

    res = max(res, get_max_profit(prices, day+1, flag, count));

    return dp[day][flag][count] = res;
}

long long BuyAndSellStock(vector<int> &a, int k)
{
    // Complete the function
    N = a.size(), K = k;
    dp.assign(N+1, vector<vector<long long>>(2, vector<long long>(K+1, -1)));
    return get_max_profit(a, 0, 1, 0);
}


int main()
{
    IOS int t;
    cin >> t;
    while (t--)
    {
        long long n, k;
        cin >> n >> k;

        vector<int> a(n);
        for (long long i = 0; i < n; ++i)
            cin >> a[i];

        cout << BuyAndSellStock(a, k) << "\n";
    }
    return 0;
}



