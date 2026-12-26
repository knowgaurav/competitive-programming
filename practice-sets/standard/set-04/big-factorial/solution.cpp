#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Multiplies the big-integer (stored in reverse digit order) by integer 'num'
void multiply(vector<int> &digits, int num) {
    int carry = 0;
    int n = digits.size();

    for (int i = 0; i < n; i++) {
        int prod = digits[i] * num + carry;
        digits[i] = prod % 10;
        carry = prod / 10;
    }

    while (carry > 0) {
        digits.push_back(carry % 10);
        carry /= 10;
    }
}

void solve() {
    int N;
    if (!(cin >> N)) return;

    vector<int> fact;
    fact.push_back(1); // 0! = 1

    for (int i = 1; i <= N; i++) {
        multiply(fact, i);
    }

    for (int i = (int)fact.size() - 1; i >= 0; i--) {
        cout << fact[i];
    }
    cout << endl;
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
