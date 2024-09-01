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
  string strWithout3a3b(int a, int b, char first = 'a', char second = 'b') {
    if (b > a)
      return strWithout3a3b(b, a, 'b', 'a');

    string res = "";

    while (a > 0 || b > 0) {
      bool writeB = false;
      int l = res.size();
      if ((l >= 2 && res[l - 2] == res[l - 1])) {
        if (res[l - 1] == first) {
          writeB = true;
        }
      } else {
        if (b >= a) {
          writeB = true;
        }
      }

      if (writeB) {
        res += second;
        b--;
      } else {
        res += first;
        a--;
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
