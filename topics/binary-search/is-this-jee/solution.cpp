#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define int long long
#define endl "\n"
#define MOD 1000000007

double b, c;

double evaluate(double x) {
  // f(x)=(x^2+b∗x+c)/sin(x)
  cout << setprecision(11);
  return (x * x + b * x + c) / sin(x);
}

void solve() {
  // enter code here
  cin >> b >> c;

  double l = 0;
  double h = PI / 2;

  while ((h - l) > 0.000001) {
    double m1 = l + ((h - l) / 3);
    double m2 = h - ((h - l) / 3);

    double fm1 = evaluate(m1);
    double fm2 = evaluate(m2);

    if (fm1 > fm2)
      l = m1;
    else if (fm1 < fm2)
      h = m2;
    else {
      l = m1;
      h = m2;
    }
  }

  cout << evaluate(l) << endl;
}

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int t = 1;
  cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
