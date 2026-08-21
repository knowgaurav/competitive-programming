#include <bits/stdc++.h>
using namespace std;

// Function to find the length of the longest substring with at most K bad characters
int longestSubstringWithAtMostKBad(int N, int K, const string &S, const string &C)
{
    int start = 0, end = 0;
    int max_len = 0, bad_count = 0;

    while (end < N) {
        // Check if current character S[end] is a bad character
        int idx = S[end] - 'a';
        if (C[idx] == '0') {
            bad_count++;
        }

        // Shrink the window from the left if bad character count exceeds K
        while (bad_count > K && start <= end) {
            int prev_idx = S[start] - 'a';
            if (C[prev_idx] == '0') {
                bad_count--;
            }
            start++;
        }

        // Update maximum valid window size
        max_len = max(max_len, end - start + 1);
        end++;
    }

    return max_len;
}

void solve()
{
    int N, K;
    if (!(cin >> N >> K)) return;
    string S, C;
    cin >> S >> C;

    cout << longestSubstringWithAtMostKBad(N, K, S, C) << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t = 1;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
