#include <bits/stdc++.h>
using namespace std;

#define endl '\n'

// Bitwise addition using Half-Adder Carry Propagation
int bitwiseAdd(int A, int B) {
    unsigned a = static_cast<unsigned>(A);
    unsigned b = static_cast<unsigned>(B);

    while (b != 0) {
        unsigned carry = (a & b) << 1;
        a = a ^ b;
        b = carry;
    }

    return static_cast<int32_t>(a);
}

// Bit-by-bit Ripple-Carry Full Adder Simulation
int bitByBitAdd(int A, int B) {
    unsigned a = static_cast<unsigned>(A);
    unsigned b = static_cast<unsigned>(B);
    unsigned res = 0, carry = 0;

    for (int i = 0; i < 32; i++) {
        unsigned mask = 1u << i;

        if ((a & mask) && (b & mask)) {
            if (carry) res |= mask;
            else carry = 1;
        } else if ((a & mask) || (b & mask)) {
            if (!carry) res |= mask;
        } else if (carry) {
            res |= mask;
            carry = 0;
        }
    }

    return static_cast<int32_t>(res);
}

void solve() {
    int A, B;
    if (!(cin >> A >> B)) return;

    cout << bitwiseAdd(A, B) << '\n';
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
