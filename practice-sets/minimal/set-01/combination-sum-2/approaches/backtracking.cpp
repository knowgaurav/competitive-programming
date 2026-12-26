#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

int sz;
vector<vector<int>> res;

void helper(int digit, int target, vector<int> &temp) {
  if (temp.size() == sz) {
    if (target == 0)
      res.push_back(temp);
    return;
  }

  for (int d = digit; d <= 9; d++) {
    if (d <= target) {
      temp.push_back(d);
      helper(d + 1, target - d, temp);
      temp.pop_back();
    }
  }
}

vector<vector<int>> combinationSum(int k, int n) {
  // write code here.
  sz = k;
  vector<int> temp;
  helper(1, n, temp);
  return res;
}

void checker() {
  int k, n;
  cin >> k >> n;
  vector<int> t;
  auto v = combinationSum(k, n);
  for (auto &x : v) {
    sort(x.begin(), x.end());
  }
  sort(v.begin(), v.end());
  for (auto x : v) {
    for (auto y : x)
      cout << y << " ";
    cout << endl;
  }
}
int main() {
  ios_base ::sync_with_stdio(0);
  cin.tie(nullptr);
  cout.tie(nullptr);
  int t = 1;
  // int i = 1;
  // cin >> t;
  while (t--) {
    // cout << "Case #" << i << ": ";
    checker();
    // i++;
  }
  return 0;
}
