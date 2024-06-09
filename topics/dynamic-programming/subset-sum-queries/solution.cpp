#include <bits/stdc++.h>
using namespace std;

#define ll int64_t

vector<int> arr;
const int N = 1e5 + 10;
int dp[101][N];
int n;

bool isSubsetPresent(int i, int sum) {
  // pruning
  if (sum < 0)
    return false;

  // base case
  if (i == n) {
    if (sum == 0)
      return true;
    return false;
  }

  // cache check
  if (dp[i][sum] != -1)
    return dp[i][sum];

  // transitions
  bool take = isSubsetPresent(i + 1, sum - arr[i]);
  bool notTake = isSubsetPresent(i + 1, sum);

  return dp[i][sum] = (take || notTake);
}

vector<int> subset;

void getSubset(int i, int sum) {
  if (i == n)
    return;

  if (isSubsetPresent(i + 1, sum)) {
    getSubset(i + 1, sum);
  } else if (isSubsetPresent(i + 1, sum - arr[i])) {
    subset.push_back(i);
    getSubset(i + 1, sum - arr[i]);
  }
}

vector<vector<int>> subset_queries(vector<int> &nums, vector<int> &queries) {
  // Write code here.
  vector<vector<int>> res;
  arr = nums;
  n = nums.size();
  memset(dp, -1, sizeof(dp));

  for (int q : queries) {
    subset.clear();
    if (isSubsetPresent(0, q)) {
      getSubset(0, q);
      res.push_back(subset);

      // for(int ele : subset) cout << ele << ' ';
      // cout << endl;
    } else {
      res.push_back({-1});
    }
  }

  return res;
}

void solve() {
  int N, Q;
  cin >> N >> Q;
  vector<int> arr(N);
  for (int i = 0; i < N; i++)
    cin >> arr[i];
  vector<int> queries(Q);
  for (int i = 0; i < Q; i++)
    cin >> queries[i];
  auto ans = subset_queries(arr, queries);

  // checker.
  if (ans.size() != Q) {
    cout << 101 << endl;
    return;
  }
  for (int i = 0; i < Q; i++) {
    auto x = ans[i];
    if (x.size() == 0) {
      cout << 101 << endl;
      continue;
    }
    if (x.size() == 1 && x[0] == -1) {
      cout << -1 << endl;
      continue;
    }
    ll sum = 0, p = -10;
    for (auto y : x) {
      if (y < 0 || y >= N || p >= y) { // valid 0-indexed.
        sum = -1111;
        break;
      }
      p = y;
      sum += arr[y];
    }
    if (sum == queries[i]) {
      cout << 1 << endl;
    } else
      cout << 101 << endl;
  }
}
int main() {
  ios_base ::sync_with_stdio(0);
  cin.tie(nullptr);
  cout.tie(nullptr);

#ifdef Mastermind_
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);
#endif
  int t = 1;
  // int i = 1;
  // cin >> t;
  while (t--) {
    // cout << "Case #" << i << ": ";
    solve();
    // i++;
  }
  return 0;
}
