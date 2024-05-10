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

void helper(unsigned int num) {
  if (num > 1) {
    // helper(num/2); // recursive call to rest of the bits
    helper(num >> 1); // right shift by 2 or divide by 2 both are same
  }

  cout << (num % 2) << " "; // print the last bit
}

void solve() {
  // actual code for problem solving
  unsigned int num = 1024;
  helper(num);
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
