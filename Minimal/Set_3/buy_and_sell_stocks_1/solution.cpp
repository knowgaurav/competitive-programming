#include <bits/stdc++.h>
using namespace std;

#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);


int BuyAndSellStock(vector<int> &a) 
{
    // Complete the function
    int res = 0, best_buy_price = a[0];

    for(int i=1; i<a.size(); i++){
        res = max(res, a[i]-best_buy_price);
        best_buy_price = min(best_buy_price, a[i]);
    }

    return res;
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
