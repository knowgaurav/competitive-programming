
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int FindRepeated(vector<int> &a) {
  // Complete the function
  int n = a.size();

  for (int i = 0; i < n; i++) {
    int idx = abs(a[i]) - 1;
    if (a[idx] < 0)
      return idx + 1;
    a[idx] *= -1;
  }

  return -1;
}

int main() {
  ios_base::sync_with_stdio(NULL);
  cin.tie(NULL);
  cout.tie(NULL);

  int n;
  cin >> n;

  vector<int> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  cout << FindRepeated(a) << "\n";
}
