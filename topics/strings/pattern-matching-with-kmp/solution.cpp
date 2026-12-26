#include <iostream>
#include <string>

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

void KMP(string &s) {
  int n = s.length();

  // i points to new characters
  // j points to previous or already seen characters
  int i = 0, j = -1;

  int kmp[n + 1];
  kmp[0] = -1;

  while (i < n) {
    while (j != -1 && s[i] != s[j])
      j = kmp[j];

    // characters are matching or j is at the start
    i++;
    j++;

    // update kmp value for current character
    kmp[i] = j;
  }

  for (int i = 0; i <= n; i++) {
    cout << kmp[i] << " ";
  }

  cout << endl;
}

void solve() {
  // actual code for problem solving
  /*
      Input :
      P = "aba"
      T = "abaabba"
      in O(P + T) time

      S = P + "#" + T
   */

  string p = "aba";
  //   string t = "abaabba";
  string t = "abaababa";
  string s = p + "#" + t;
  // 012345678910
  // aba#abaabba
  //-100101231201

  KMP(s);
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
