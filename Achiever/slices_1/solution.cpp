#include <bits/stdc++.h>
using namespace std;

long long findArithmeticSeq(int a[], int n)
{
    if (n < 3) return 0;

    int dp[100010];
    memset(dp, 0, sizeof(dp));

    for (int i = 2; i < n; i++) {
        if ((long long)a[i] - a[i - 1] == (long long)a[i - 1] - a[i - 2]) {
            dp[i] = dp[i - 1] + 1;
        } else {
            dp[i] = 0;
        }
    }

    long long res = 0;
    res = accumulate(dp, dp + n, 0LL);
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n;
    if (!(cin >> n)) return 0;
    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    cout << findArithmeticSeq(a, n) << '\n';
    return 0;
}
