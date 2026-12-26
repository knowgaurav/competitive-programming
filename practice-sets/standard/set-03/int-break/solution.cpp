#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9+7;

int bin_pow(int num, int pow){
    if(pow == 0){
        return 1;
    }

    int bin_pow_res = bin_pow(num, pow/2);
    bin_pow_res = (bin_pow_res * 1LL * bin_pow_res)%MOD;

    if(pow % 2){
        bin_pow_res = (bin_pow_res * 1LL * num) % MOD;
    }

    return bin_pow_res;
}

int findMaxProd(int N)
{
    if(N==2) return 1;
    if(N==3) return 2;

    if(N%3 == 0){
        return bin_pow(3, N/3);
    }else if(N%3 == 1){
        return (bin_pow(3, N/3-1)*4LL)%MOD;
    }else{
        return (bin_pow(3, N/3)*2LL)%MOD;
    }
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        cout << findMaxProd(n) << '\n';
    }
    return 0;
}
