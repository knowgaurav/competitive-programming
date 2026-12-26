#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
const int MOD = 1'000'000'007;

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

void solve() {
  int N;
  if (!(cin >> N)) return;
  string S;
  if (!(cin >> S)) return;

  // 4 running state counts across all generated string universes:
  // cnt_strings: total string permutations formed so far (3^count(?))
  // cnt_A: total "a" subsequences
  // cnt_AB: total "ab" subsequences
  // cnt_ABC: total "abc" subsequences
  int cnt_strings = 1;
  int cnt_A = 0;
  int cnt_AB = 0;
  int cnt_ABC = 0;

  for (int i = 0; i < N; i++) {
    if (S[i] == 'a') {
      cnt_A = (cnt_A + cnt_strings) % MOD;
    } else if (S[i] == 'b') {
      cnt_AB = (cnt_AB + cnt_A) % MOD;
    } else if (S[i] == 'c') {
      cnt_ABC = (cnt_ABC + cnt_AB) % MOD;
    } else if (S[i] == '?') {
      // '?' can be 'a', 'b', or 'c'.
      // Update in reverse order (or use temp vars) to preserve previous state values.
      int next_ABC = (3 * cnt_ABC + cnt_AB) % MOD;
      int next_AB  = (3 * cnt_AB + cnt_A) % MOD;
      int next_A   = (3 * cnt_A + cnt_strings) % MOD;
      int next_strings = (3 * cnt_strings) % MOD;

      cnt_ABC = next_ABC;
      cnt_AB  = next_AB;
      cnt_A   = next_A;
      cnt_strings = next_strings;
    }
  }

  cout << cnt_ABC << endl;
}

int32_t main() {
  init();
  int t = 1;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }
  return 0;
}
