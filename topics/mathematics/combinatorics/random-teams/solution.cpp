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
  ll N, M;
  cin >> N >> M;

  // Min Pairs
  ll Q = N / M;
  ll R = N % M;

  ll tRes1 = R * (Q * (Q + 1) / 2);
  tRes1 += (M - R) * (Q * (Q - 1) / 2);

  // Max Pairs
  ll rem = N - (M - 1);
  ll tRes2 = rem * (rem - 1) / 2;

  cout << tRes1 << " " << tRes2 << endl;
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
