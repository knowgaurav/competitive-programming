#include <bits/stdc++.h>
using namespace std;

// Function to find the maximum length of a subarray whose sum is divisible by K
int longestSubarrayDivisibleByK(const vector<long long> &nums, long long K)
{
    int N = nums.size();
    long long total_sum = 0;
    int max_len = 0;

    // Stores the first occurrence index of each remainder modulo K
    // If K is large, unordered_map is used; base case remainder 0 seen before index 0
    unordered_map<long long, int> first_seen;
    first_seen[0] = -1;

    for (int i = 0; i < N; i++) {
        total_sum += nums[i];

        // Normalize modulo for negative sums
        long long mod_val = ((total_sum % K) + K) % K;

        if (first_seen.find(mod_val) != first_seen.end()) {
            max_len = max(max_len, i - first_seen[mod_val]);
        } else {
            first_seen[mod_val] = i;
        }
    }

    return max_len;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N;
    long long K;
    if (cin >> N >> K) {
        vector<long long> nums(N);
        for (int i = 0; i < N; i++) {
            cin >> nums[i];
        }

        cout << longestSubarrayDivisibleByK(nums, K) << "\n";
    }

    return 0;
}
