// 0 <= i <= n and n+i=n^i
/*
    Sum with carry == sum without carry
*/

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
  int countUnset = 0;
  int n;
  cin >> n;

  while (n > 0) {
    if ((n & 1) == 0) {
      countUnset++;
    }

    n >>= 1;
  }

  cout << countUnset << endl;

  cout << (1 << countUnset) << endl;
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
