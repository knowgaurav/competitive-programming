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

  // {23, 5, 23, 4, 23, 4, 5, 3, 5, 4}
  // {15, 12, 15, 9, 15, 9, 9}

  // vector<int> arr = {23, 5, 23, 4, 23, 4, 5, 3, 5, 4};
  vector<int> arr = {15, 12, 15, 9, 15, 9, 9};
  int res = 0;

  for (int i = 0; i < 31; i++) {
    int bitCount = 0;

    for (int j = 0; j < arr.size(); j++) {
      //   bitCount += (arr[j] & (1 << i));
      if (arr[j] & (1 << i))
        bitCount++;
    }

    if (bitCount % 3) {
      res |= (1 << i);
    }
  }

  cout << res << endl;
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
