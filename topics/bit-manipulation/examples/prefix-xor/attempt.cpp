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

int getXorUptoN(int n) {
  int rem = n % 4;

  switch (rem) {
  case 0:
    return n;
  case 1:
    return 1;
  case 2:
    return n + 1;
  case 3:
    return 0;
  }
}

void solve() {
  // actual code for problem solving

  // in O(1)
  int l = 2, r = 6;
  if (l == 0) {
    cout << getXorUptoN(r) << endl;
  } else {
    cout << getXorUptoN(r) - getXorUptoN(l - 1) << endl;
  }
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
