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

int findXorOfAllSubarrays(vector<int> &arr) {
  int n = arr.size();
  int res = 0;

  for (int i = 0; i < n; i++) {
    int freqOftheElementInAllSubarrays =
        (i + 1) * (n - i); // contribution technique
    if (freqOftheElementInAllSubarrays % 2) {
      res ^= arr[i];
    }
  }

  return res;
}

void solve() {
  // actual code for problem solving
  vector<int> arr = {12, 15, 6, 7, 9, 14, 18};
  int ans = findXorOfAllSubarrays(arr);
  cout << ans << endl;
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
