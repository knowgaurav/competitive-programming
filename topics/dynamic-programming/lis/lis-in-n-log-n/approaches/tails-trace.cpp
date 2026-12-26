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

vector<int> arr;

void solve() {
  // actual code for problem solving
  int n;
  cin >> n;
  arr.assign(n, 0);
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }

  vector<int> lis;

  for (int i = 0; i < n; i++) {
    if (lis.empty() || lis.back() < arr[i]) {
      lis.emplace_back(arr[i]);
    } else {
      auto it = lower_bound(begin(lis), end(lis), arr[i]);
      *it = arr[i];
    }

    cout << i << " : ";
    for (int l : lis) {
      cout << l << " ";
    }
    cout << endl;
  }

  cout << lis.size() << endl;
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
