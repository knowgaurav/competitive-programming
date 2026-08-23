#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

int kadanes_algo(vector<int> &arr) {
    int res = -1e18, curr_sum = 0;
    int N = arr.size();

    for (int i = 0; i < N; i++) {
        curr_sum += arr[i];
        res = max(res, curr_sum);

        if (curr_sum < 0) {
            curr_sum = 0;
        }
    }

    return res;
}

void solve() {
    int N, M;
    if (!(cin >> N >> M)) return;

    vector<vector<int>> grid(N, vector<int>(M, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> grid[i][j];
        }
    }

    int res = -1e18;
    int min_dim = min(N, M);
    int max_dim = max(N, M);

    for (int i = 0; i < min_dim; i++) {
        vector<int> compressed_grid(max_dim, 0);

        for (int j = i; j < min_dim; j++) {
            for (int k = 0; k < max_dim; k++) {
                compressed_grid[k] += (N <= M ? grid[j][k] : grid[k][j]);
            }

            res = max(res, kadanes_algo(compressed_grid));
        }
    }

    cout << res << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
