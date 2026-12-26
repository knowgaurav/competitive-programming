#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

class Solution {
public:
  int findNumberOfLIS(vector<int> &nums) {
    int n = nums.size();
    vector<int> lis(n, 1);
    vector<int> count(n, 1);

    int maxLen = 1, resIdx = 0;

    for (int i = 1; i < n; i++) {
      for (int j = 0; j < i; j++) {
        if (nums[j] < nums[i]) {
          if (lis[j] + 1 > lis[i]) { // new lis
            lis[i] = lis[j] + 1;
            count[i] = count[j];

            if (lis[i] > maxLen) {
              maxLen = lis[i];
            }
          } else if (lis[j] + 1 == lis[i]) { // previously seem lis
            count[i] += count[j];
          }
        }
      }
    }

    int res = 0;

    for (int i = 0; i < n; i++) {
      if (lis[i] == maxLen) {
        res += count[i];
      }
    }

    return res;
  }
};

void solve() {
  // actual code for problem solving
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
