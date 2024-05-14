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
  int res = 0;
  set<int> choices;

  void helper(int lvl) {
    if (lvl == 0) {
      res++;
      return;
    }

    set<int> temp = choices;
    for (const int &ch : temp) {
      if (ch % lvl == 0 || lvl % ch == 0) {
        choices.erase(ch);
        helper(lvl - 1);
        choices.insert(ch);
      }
    }
  }

  int countArrangement(int n) {
    for (int i = 1; i <= n; i++) {
      choices.insert(i);
    }

    helper(n);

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
