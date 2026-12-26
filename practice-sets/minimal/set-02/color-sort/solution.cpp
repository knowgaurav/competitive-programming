#include <bits/stdc++.h>
using namespace std;

void sort(int a[], int n)

{
  // add code here
  int i, j, k;
  i = j = 0;
  k = n - 1;

  while (j <= k) {
    if (a[j] == 0) {
      swap(a[i], a[j]);
      i++;
      j++;
    } else if (a[j] == 1) {
      j++;
    } else {
      swap(a[k], a[j]);
      k--;
    }
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  int n;
  cin >> n;
  int a[n];
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }
  sort(a, n);
  for (int i : a) {
    cout << i << ' ';
  }
  cout << '\n';
  return 0;
}
