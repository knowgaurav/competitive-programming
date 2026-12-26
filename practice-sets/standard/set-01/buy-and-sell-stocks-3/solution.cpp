#include <bits/stdc++.h>
using namespace std;

#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

long long dp[100100][2][3];
int N;

long long get_max_profit(vector<int> &prices, int day, int flag, int count){
    if(day == N){
        return 0;
    }

    if(dp[day][flag][count] != -1){
        return dp[day][flag][count];
    }

    long long res = 0LL;

    // can buy
    if(!flag){
        if(count < 2){
            res = max(res, get_max_profit(prices, day+1, !flag, count) - prices[day]);
        }
    }else{ // sell
        if(count < 2){
            res = max(res, get_max_profit(prices, day+1, !flag, count+1) + prices[day]);
        }
    }

    res = max(res, get_max_profit(prices, day+1, flag, count));

    return dp[day][flag][count] = res;
}

long long BuyAndSellStock(vector<int> &a) 
{
    //Complete the function
    N = a.size();
    memset(dp, -1, sizeof(dp));
    return get_max_profit(a, 0, 0, 0);
}


int main(){
   IOS
   
   int t;
   cin>>t;
   
   while(t--){
       int n;
       cin>>n;
       
       vector<int> a(n);

       for (int i = 0; i < n; ++i) {
           cin>>a[i];
       }
       
       cout << BuyAndSellStock(a) << "\n";
   }

   return 0;
}
