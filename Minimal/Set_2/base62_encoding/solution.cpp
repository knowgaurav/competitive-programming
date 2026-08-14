#include <bits/stdc++.h>
using namespace std;

// Base62 character mapping:
// [0..25] -> 'a'..'z', [26..51] -> 'A'..'Z', [52..61] -> '0'..'9'
const string BASE62_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Base62 Encoding (Integer ID to Base62 Short String)
string encodeBase62(long long N) {
    if (N == 0) return "a";

    string res = "";
    while (N > 0) {
        int rem = N % 62;
        res.push_back(BASE62_CHARS[rem]);
        N /= 62;
    }

    reverse(res.begin(), res.end());
    return res;
}

// Base62 Decoding (Base62 Short String back to Integer ID)
long long decodeBase62(const string& s) {
    long long id = 0;
    for (char c : s) {
        int val = 0;
        if (c >= 'a' && c <= 'z') val = c - 'a';
        else if (c >= 'A' && c <= 'Z') val = c - 'A' + 26;
        else if (c >= '0' && c <= '9') val = c - '0' + 52;

        id = id * 62 + val;
    }
    return id;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long N;
    if (cin >> N) {
        cout << encodeBase62(N) << "\n";
    }

    return 0;
}
