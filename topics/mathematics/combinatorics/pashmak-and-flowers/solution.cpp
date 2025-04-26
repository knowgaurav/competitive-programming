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
  int N;
  cin >> N;
  map<int, int> freq;

  for (int i = 0; i < N; i++) {
    int B;
    cin >> B;
    freq[B]++;
  }

  auto lastPair = prev(freq.end());
  int maxDiff = lastPair->first - freq.begin()->first;
  int res = 0;

  for (auto &[key, val] : freq) {
    int target = maxDiff - key;
    if (freq.find(target) != freq.end()) {
      res += val * freq[target];
    }
  }

  cout << res / 2 << endl;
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
