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

int sp[(int)1e6 + 5]; // smallest prime

void precompute() {
  int n = (int)1e6 + 5;

  for (int i = 1; i < n; i++) {
    sp[i] = i;
  }

  for (int i = 2; i < n; i++) {
    if (sp[i] == i) {
      for (int j = 2 * i; j < n; j += i) {
        if (sp[j] == j) {
          sp[j] = i;
        }
      }
    }
  }
}

void solve() {
  // actual code for problem solving
  ll N;
  cin >> N;
  unordered_map<int, int> mp;
  for (int i = 0; i < N; i++) {
    int X;
    cin >> X;
    mp[X]++;
  }

  int res = 0;

  for (auto &[key, val] : mp) {
    if (val > 1)
      continue;
    if (sp[key] == key)
      res++;
    else {
      int temp = key, multiples = 1;
      bool flag = true;
      while (temp > 0) {
        int smallestPrime = sp[temp];

        if (mp.find(smallestPrime) != mp.end()) {
          flag = false;
          break;
        }

        if (smallestPrime == 1)
          break;

        while (temp % smallestPrime == 0) {
          multiples *= smallestPrime;
          if (multiples < key && mp.find(multiples) != mp.end()) {
            flag = false;
            break;
          }
          temp /= smallestPrime;
        }
      }
      if (flag)
        res++;
    }
  }

  cout << res << endl;
}

int main() {
  init();
  int t = 1;
  // cin >> t;

  precompute();

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
