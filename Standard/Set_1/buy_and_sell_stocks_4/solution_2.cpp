#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);


ll rec(ll lvl, ll sell, ll left){



}

long long BuyAndSellStock(vector<ll> &a, ll k)
{
    ll n = a.size();

    ll dp[2][2][k+1];
    for(ll lvl = n;lvl>=0;lvl--){
        for(ll sell = 0;sell<2;sell++){
            for(ll left = 0;left<=k;left++){
                if(lvl == n){
                    dp[lvl%2][sell][left] = 0;
                    continue;
                }
                dp[lvl%2][sell][left] = 0;
                if(sell){
                    dp[lvl%2][sell][left] = max(dp[(lvl+1)%2][sell][left], a[lvl] + dp[(lvl+1)%2][1 - sell][left]);
                }else if(left >0){
                    dp[lvl%2][sell][left] = max(dp[(lvl+1)%2][sell][left],- a[lvl] + dp[(lvl+1)%2][1 - sell][left-1]);
                }
            }
        }
    }

    return dp[0][0][k];
}


signed main()
{
    IOS ll t;
    cin >> t;
    while (t--)
    {
        long long n, k;
        cin >> n >> k;

        vector<ll> a(n);
        for (long long i = 0; i < n; ++i)
            cin >> a[i];

        cout << BuyAndSellStock(a, k) << "\n";
    }
    return 0;
}​‌
