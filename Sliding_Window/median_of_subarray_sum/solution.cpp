#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

// Counts the number of contiguous subarrays with sum <= target_sum
// Runs in O(N) using two-pointer sliding window (valid because nums[i] >= 0)
int countSubarraysWithSumAtMost(const vector<int>& nums, int target_sum) {
  int n = nums.size();
  int start = 0;
  int curr_sum = 0;
  int count = 0;

  for (int end = 0; end < n; end++) {
    curr_sum += nums[end];

    while (start <= end && curr_sum > target_sum) {
      curr_sum -= nums[start];
      start++;
    }

    count += (end - start + 1);
  }

  return count;
}

void solve() {
  int N;
  if (!(cin >> N)) return;

  vector<int> nums(N);
  int total_sum = 0;
  int min_val = LLONG_MAX;

  for (int i = 0; i < N; i++) {
    cin >> nums[i];
    total_sum += nums[i];
    min_val = min(min_val, nums[i]);
  }

  int total_subarrays = N * (N + 1) / 2;
  int median_rank = (total_subarrays + 1) / 2;

  // Binary search on the answer space [min_element, total_sum]
  int low = min_val, high = total_sum;
  int median_sum = total_sum;

  while (low <= high) {
    int mid = low + (high - low) / 2;

    // Check if there are at least 'median_rank' subarrays with sum <= mid
    if (countSubarraysWithSumAtMost(nums, mid) >= median_rank) {
      median_sum = mid;
      high = mid - 1; // Try to find a smaller valid sum
    } else {
      low = mid + 1;  // Not enough subarrays, must increase threshold
    }
  }

  cout << median_sum << endl;
}

int32_t main() {
  init();
  int t = 1;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }
  return 0;
}
