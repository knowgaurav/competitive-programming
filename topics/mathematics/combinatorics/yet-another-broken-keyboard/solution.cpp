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
  int N, K;
  cin >> N >> K;
  string S;
  cin >> S;
  set<char> St;

  for (int i = 0; i < K; i++) {
    char ch;
    cin >> ch;
    St.insert(ch);
  }

  ll res = 0, currLen = 0;

  for (int i = 0; i < N; i++) {
    if (St.find(S[i]) != St.end()) {
      currLen++;
    } else {
      res += ((currLen * (currLen + 1)) / 2);
      currLen = 0;
    }
  }

  res += ((currLen * (currLen + 1)) / 2);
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
