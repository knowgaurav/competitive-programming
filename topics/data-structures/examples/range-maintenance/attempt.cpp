#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define F first
#define S second
#define MOD 1'000'000'007

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;
typedef pair<int, int> pii;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

struct rangeMaintenance {
  set<pii> st;

  void fillRange(int l, int r) {
    auto it = st.upper_bound({l, 1e9});
    if (it != st.begin()) {
      it--;
      if (it->second >= l) {
        l = it->first;
        r = max(r, it->second);
        st.erase(it);
      }
    }

    it = st.upper_bound({r, 1e9});
    if (it != st.begin()) {
      it--;
      if (it->second >= r) {
        r = it->second;
        l = min(l, it->first);
        st.erase(it);
      }
    }

    while (1) {
      it = lower_bound({l, 0});
      if (it == st.end() || (it->first > r))
        break;
      else
        st.erase(it);
    }

    st.insert({l, r});
  }

  bool checkPoint(int x) { // Example: {(2,4)(6,8)} x = 3
    auto it = st.upper_bound({x, 1e9});
    if (it == st.begin()) {
      return 0;
    } else {
      it--;
      if (it->S >= x) {
        return 1;
      } else {
        return 0;
      }
    }
  }

  bool checkRangeAny(int x, int y) { // Convers some part of the range x to y
    auto it = st.upper_bound({x, 1e9});
    if (it != st.end()) {
      if (it->F <= y) {
        return true;
      }
    }

    return checkPoint(x);
  }

  bool checkRangeAll(int x, int y) { // Covers the entire range x to y
    auto it = st.upper_bound({x, 1e9});
    if (it == st.begin()) {
      return 0;
    } else {
      it--;
      if (it->S >= y) {
        return true;
      } else {
        return false;
      }
    }
  }
};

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
