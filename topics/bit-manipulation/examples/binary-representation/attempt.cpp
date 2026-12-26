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
  unsigned int num = 1024;

  for (int i = 31; i >= 0; i--) {
    cout << i << " ";
  }

  cout << endl;

  for (int i = 31; i >= 0; i--) {
    if (num & (1 << i)) {
      cout << '1';
    } else {
      cout << '0';
    }

    if (i <= 9)
      cout << ' ';
    else
      cout << "  ";
  }

  return 0;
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
