#include <bits/stdc++.h>
using namespace std;

void MovingZeros(vector<int> &nums) {
  int n = nums.size();
  int i = 0;

  for (int k = 0; k < n; k++) {
    if (nums[k] != 0)
      swap(nums[k], nums[i++]);
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int n;
  cin >> n;
  vector<int> nums(n);
  for (auto &i : nums)
    cin >> i;
  MovingZeros(nums);
  for (auto i : nums)
    cout << i << " ";
}
