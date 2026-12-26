#include <bits/stdc++.h>
using namespace std;

string X, Y, Z;
int n, m, p;
int dp[1005][1005];

bool helper(int i, int j) {
    if (i == n && j == m) {
        return true;
    }

    if (dp[i][j] != -1) return dp[i][j];

    bool res = false;

    // Try matching character from string X
    if (i < n && X[i] == Z[i + j]) {
        res |= helper(i + 1, j);
    }

    // Try matching character from string Y
    if (!res && j < m && Y[j] == Z[i + j]) {
        res |= helper(i, j + 1);
    }

    return dp[i][j] = res;
}

void solve() {
    if (!(cin >> X >> Y >> Z)) return;
    n = X.size();
    m = Y.size();
    p = Z.size();

    // Base check: total length must match
    if (n + m != p) {
        cout << "No\n";
        return;
    }

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            dp[i][j] = -1;
        }
    }

    cout << (helper(0, 0) ? "Yes" : "No") << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
