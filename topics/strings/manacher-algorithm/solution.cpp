#include <iostream>
#include <string>
#include <vector>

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

struct Manacher {
  vector<int> p;

  void run_manacher(string s) {
    cout << s << endl;
    int n = s.length();
    p.assign(n, 1);

    int l = 1, r = 1;
    for (int i = 1; i < n; i++) {
      p[i] = max(0, min(r - i, p[l + r - 1]));

      // expanding the window
      while (i + p[i] < n && i - p[i] >= 0 && s[i - p[i]] == s[i + p[i]]) {
        p[i]++;
      }

      if (i + p[i] > r) {
        l = i - p[i];
        r = i + p[i];
      }
    }

    for (int v : p) {
      cout << v << " ";
    }
    cout << endl;
  }

  void build(string s) {
    string t;
    for (auto v : s) {
      t += string("#") + v;
    }
    run_manacher(t + "#");
  }

  // abbabba
  int getLongest(int center, bool oddIdx) {
    int pos = 2 * center + 1;
    pos += (!oddIdx); // if even take hash
    return p[pos] - 1;
  }

  bool checkPalindrome(int l, int r) {
    if ((r - l + 1) <= getLongest((l + r) / 2, l % 2 == r % 2)) {
      return 1;
    } else {
      return 0;
    }
  }

} m;

void solve() {
  // actual code for problem solving
  string s = "babbabbabc";
  m.build(s);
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
