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

void helper(vector<int> &arr, int &grp1, int &grp2) {
  int n = arr.size();
  int numsXor = 0;

  for (int i = 0; i < n; i++)
    numsXor ^= arr[i];

  int lastSetBit = numsXor & (~(numsXor - 1));

  for (int i = 0; i < 31; i++) {
    for (int j = 0; j < n; j++) {
      if (lastSetBit & (arr[j] & (1 << i))) {
        grp1 ^= arr[j];
      } else {
        grp2 ^= arr[j];
      }
    }
  }
}

void solve() {
  // actual code for problem solving
  vector<int> arr = {15, 10, 12, 10, 19, 19};
  int grp1 = 0, grp2 = 0;

  helper(arr, grp1, grp2);

  cout << grp1 << ' ' << grp2 << endl;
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
