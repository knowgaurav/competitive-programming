#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1000000007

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
  int N, K, Q;
  cin >> N >> K >> Q;
  ll res = 0;
  int currCount = 0, valid = 0;

  for (int i = 0; i < N; i++) {
    int X;
    cin >> X;

    if (X <= Q) {
      currCount++;
    } else {
      valid = 0;
      currCount = 0;
    }

    if (currCount >= K)
      valid++;
    res += valid;
  }

  cout << res << endl;
}

int main() {
  init();
  int t = 1;
  cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
