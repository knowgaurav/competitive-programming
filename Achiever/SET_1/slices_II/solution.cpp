#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long findArithmeticSeq(int a[], int n)
{
    if (n < 3) return 0;

    // dp[i][diff] stores the number of arithmetic subsequences of length >= 2
    // ending at index i with common difference diff
    vector<unordered_map<long long, int>> dp(n);
    long long res = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            long long diff = (long long)a[i] - a[j];

            int count_at_j = 0;
            auto it = dp[j].find(diff);
            if (it != dp[j].end()) {
                count_at_j = it->second;
            }

            // Each sequence of length >= 2 ending at j becomes length >= 3 when appending a[i]
            res = (res + count_at_j) % MOD;

            // Update dp[i][diff]: extend previous sequences + add new pair (a[j], a[i])
            dp[i][diff] = (dp[i][diff] + count_at_j + 1) % MOD;
        }
    }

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
