#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  int N;
  if (!(cin >> N)) return;

  vector<int> nums(N);
  for (auto &it : nums) cin >> it;

  int X, Y;
  cin >> X >> Y;

  // Reduce X and Y by their GCD to keep running sums minimal
  int g = std::gcd(X, Y);
  if (g > 0) {
    X /= g;
    Y /= g;
  }

  // Hash map to store frequencies of prefix sums
  unordered_map<long long, int> freq;
  long long running_sum = 0;
  int res = 0;
  freq[0] = 1; // Base case: prefix sum of 0 before processing any elements

  for (int i = 0; i < N; i++) {
    // 0 contributes +Y, 1 contributes -X
    running_sum += (nums[i] == 0 ? +Y : -X);

    if (freq.find(running_sum) != freq.end()) {
      res += freq[running_sum];
    }

    freq[running_sum]++;
  }

  cout << res << endl;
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
