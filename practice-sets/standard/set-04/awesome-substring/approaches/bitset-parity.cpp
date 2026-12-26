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
  int longestAwesome(string s) {
    unordered_map<bitset<10>, int> mp;
    bitset<10> mask;
    int res = 0;
    mp[mask] = -1;

    for (int i = 0; i < s.length(); i++) {
      mask ^= (1 << (s[i] - '0'));

      // For even count of all the digits
      if (mp.find(mask) != mp.end()) {
        res = max(res, i - mp[mask]);
      }

      // For odd count of one of the digit
      for (int j = 0; j <= 9; j++) {
        bitset<10> temp = mask;
        temp ^= (1 << j);

        if (mp.find(temp) != mp.end()) {
          res = max(res, i - mp[temp]);
        }
      }

      if (mp.count(mask) == 0) {
        mp[mask] = i;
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
