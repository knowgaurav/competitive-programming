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
  int N, K;
  cin >> N >> K;
  string res;

  for (int i = N - 2; i >= 0; i--) {
    int stringCount = (N - 1) - i;

    if (K > stringCount) {
      K -= stringCount;
    } else {
      for (int j = N - 1; j > i && K >= 1; j--, K--) {
        res.assign(N, 'a');
        res[i] = 'b';
        res[j] = 'b';
      }
    }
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
