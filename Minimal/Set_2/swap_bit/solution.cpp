#include <bits/stdc++.h>
using namespace std;

// Optimal O(1) Bitwise Masking approach
unsigned int swapBits(unsigned int n) {
    // Mask for even bits: 0x55555555 (01010101010101010101010101010101)
    // Mask for odd bits:  0xAAAAAAAA (10101010101010101010101010101010)
    unsigned int even_bits = (n & 0x55555555);
    unsigned int odd_bits  = (n & 0xAAAAAAAA);

    // Shift even bits to odd positions (left by 1)
    // Shift odd bits to even positions (right by 1)
    return (even_bits << 1) | (odd_bits >> 1);
}

// Alternative Bit Iteration approach (as submitted in competitive programming format)
unsigned int swapBitsLoop(unsigned int N) {
    string num;
    for (int i = 0; i < 32; i++) {
        if ((1ULL << i) > N && N != 0) break;
        if (N & (1ULL << i)) {
            num.push_back('1');
        } else {
            num.push_back('0');
        }
    }
    if (num.empty()) num.push_back('0');
    if (num.size() % 2) num.push_back('0');

    for (size_t i = 0; i < num.size(); i += 2) {
        swap(num[i], num[i + 1]);
    }

    unsigned int res = 0;
    for (int i = (int)num.size() - 1; i >= 0; i--) {
        if (num[i] == '1') {
            res |= (1ULL << i);
        }
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    if (cin >> t) {
        while (t--) {
            unsigned int n;
            cin >> n;
            cout << swapBits(n) << "\n";
        }
    }

    return 0;
}
