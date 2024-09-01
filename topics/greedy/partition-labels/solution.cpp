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
  vector<int> partitionLabels(string s) {
    map<char, int> lastSeen;
    for (int i = 0; i < s.length(); i++)
      lastSeen[s[i]] = i;

    vector<int> res;
    int start = 0;
    int maxIdx = 0;

    for (int end = 0; end < s.length(); end++) {
      maxIdx = max(maxIdx, lastSeen[s[end]]);

      if (end + 1 > maxIdx) {
        res.push_back(end - start + 1);
        start = end + 1;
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
