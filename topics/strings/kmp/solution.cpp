#include <iostream>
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
  string s;
  cin >> s;
  int n = s.length();
  int kmp[n + 1];

  int i = 0, j = -1;
  kmp[0] = -1;

  while (i < n) {
    while (j != -1 && s[i] != s[j])
      j = kmp[j];

    j++;
    i++;

    kmp[i] = j;
  }

  for (int i = 0; i <= n; i++) {
    cout << kmp[i] << " ";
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
