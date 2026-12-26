#include <bits/stdc++.h>
using namespace std;

int MedianInMatrix(vector<vector<int>> &a)
{
    int N = a.size(), M = a[0].size();
    
    int low = 1;
    int high = 1e6;

    int limit = (N * M - 1) / 2;
    int res = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int cnt_less_than_mid = 0;

        for (int i = 0; i < N; i++) {
            auto it = lower_bound(a[i].begin(), a[i].end(), mid);
            cnt_less_than_mid += (it - a[i].begin());
        }

        if (cnt_less_than_mid <= limit) {
            res = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    cout << MedianInMatrix(a) << "\n";

    return 0;
}
