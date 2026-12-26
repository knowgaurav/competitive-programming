#include <bits/stdc++.h>
using namespace std;

void moveZeroes(vector<int>& nums) {
    int l = 0, r = 0;
    int n = nums.size();

    while (r < n) {
        if (nums[r] != 0) {
            if (l != r) {
                swap(nums[l], nums[r]);
            }
            l++;
            r++;
        } else {
            r++;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> nums(n);
    for (auto &i : nums)
        cin >> i;

    moveZeroes(nums);

    for (int i = 0; i < n; i++)
        cout << nums[i] << (i == n - 1 ? "" : " ");
    cout << "\n";

    return 0;
}
