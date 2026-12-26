#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int N;
    if (!(cin >> N)) return;

    vector<int> nums(N, 0);
    for (auto &it : nums) cin >> it;

    int count_2 = 0, count_5 = 0;
    int mod_10 = 1;

    for (int i = 0; i < N; i++) {
        int num = nums[i];

        if (num == 0) {
            cout << -1 << endl;
            return;
        }

        while (num % 2 == 0) {
            count_2 += 1;
            num /= 2;
        }

        while (num % 5 == 0) {
            count_5 += 1;
            num /= 5;
        }

        mod_10 = (mod_10 * (num % 10)) % 10;
    }

    int common = min(count_2, count_5);
    count_2 -= common;
    count_5 -= common;

    for (int i = 0; i < count_2; i++) mod_10 = (mod_10 * 2) % 10;
    for (int i = 0; i < count_5; i++) mod_10 = (mod_10 * 5) % 10;

    cout << mod_10 << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    // cin >> t;

    for (int i = 0; i < t; i++) {
        solve();
    }

    return 0;
}
