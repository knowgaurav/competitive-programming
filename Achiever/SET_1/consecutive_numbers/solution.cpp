#include <bits/stdc++.h>
using namespace std;

bool isPossibleDivide(const vector<int>& nums, int k) {
    int n = nums.size();
    if (n % k != 0) return false;
    if (k == 1) return true;

    map<int, int> freq;
    for (int x : nums) {
        freq[x]++;
    }

    while (!freq.empty()) {
        int curr_min = freq.begin()->first;
        int count = freq.begin()->second;

        for (int j = curr_min; j < curr_min + k; j++) {
            auto it = freq.find(j);
            if (it == freq.end() || it->second < count) {
                return false;
            }
            it->second -= count;
            if (it->second == 0) {
                freq.erase(it);
            }
        }
    }

    return true;
}

void solve() {
    int n, k;
    if (!(cin >> n >> k)) return;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    cout << (isPossibleDivide(a, k) ? "Yes" : "No") << '\n';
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
