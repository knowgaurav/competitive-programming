#include <bits/stdc++.h>
using namespace std;

struct Response {
    bool isValid;
    long long int integer;

    Response() : isValid(true), integer(0) {}
    Response(bool isValid, long long int integer) : isValid(isValid), integer(integer) {}
};

Response STOI(string s) {
    long long int res = 0;
    int neg = 1;
    bool isValid = true;
    int startIdx = 0, n = s.length();

    if (n == 0) return Response(isValid, res);

    if (s[0] == '-') {
        neg = -1;
        startIdx = 1;
    } else if (s[0] == '+') {
        neg = 1;
        startIdx = 1;
    }

    // Single sign '+' or '-' without digits is invalid
    if (n == 1 && startIdx == 1) return Response(!isValid, res);

    for (int i = startIdx; i < n; i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            // Prevent 64-bit integer overflow
            int digit = s[i] - '0';
            if (res > (LLONG_MAX - digit) / 10) {
                isValid = false;
                break;
            }
            res = res * 10 + digit;
        } else {
            isValid = false;
            break;
        }
    }

    res *= neg;
    return Response(isValid, res);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int test_cases;
    if (cin >> test_cases) {
        while (test_cases--) {
            string s;
            cin >> s;
            Response response = STOI(s);
            if (!response.isValid)
                cout << "Invalid\n";
            else
                cout << response.integer << "\n";
        }
    }

    return 0;
}
