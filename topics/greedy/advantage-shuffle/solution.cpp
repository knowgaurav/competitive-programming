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

void solve() {
  // actual code for problem solving
}

class Solution {
public:
  vector<int> advantageCount(vector<int> &nums1, vector<int> &nums2) {
    multiset<int> ms(nums1.begin(), nums1.end());
    vector<int> res;

    for (int i = 0; i < nums2.size(); i++) {
      auto it = ms.upper_bound(nums2[i]);

      if (it == ms.end()) {
        res.emplace_back(*ms.begin());
        ms.erase(ms.begin());
      } else {
        res.emplace_back(*it);
        ms.erase(it);
      }
    }

    return res;
  }
};

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
