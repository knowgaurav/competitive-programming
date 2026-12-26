#include <bits/stdc++.h>
using namespace std;

#define int long long

bool isPossible(int reqDiff, int arr[], int n, int k) {
  int pointReq = 0;

  for (int i = 0; i < n - 1; i++) {
    int diff = arr[i + 1] - arr[i];
    pointReq += (((diff + reqDiff - 1) / reqDiff) - 1);
  }

  return pointReq <= k;
}

void solve() {
  // enter code here
  int n, k;
  cin >> n >> k;
  int arr[n];
  for (int i = 0; i < n; i++)
    cin >> arr[i];

  sort(arr, arr + n);

  int maxDiff = 0;
  for (int i = 0; i < n - 1; i++) {
    maxDiff = max(maxDiff, arr[i + 1] - arr[i]);
  }

  int l = 1, r = maxDiff, res = -1;

  while (l <= r) {
    int m = l + (r - l) / 2;

    if (isPossible(m, arr, n, k)) {
      res = m;
      r = m - 1;
    } else {
      l = m + 1;
    }
  }

  cout << res << endl;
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

// Notes

/*
*Vivek's Recommended Template (CFFTD) for Problem note making after solving:

    C(Concept / topic used in the problem)
        ->Binary Search on Answer
        .

    F(Framework, questions that would lead to new observations / forms)
        ->Minimise something like here we have to minimise the maximum distance
    between n points after placing k extra points
        .

    F(Form, which style of problem, as discussed in various topics)
        ->Minimise something which has to be maximum among other options
        .

    T(Tactics,
      what misc idea was used to reduce the time complexity / constraint)
        ->Binary Search with check method is used here and in the check method
    we are calculating the total points that would be required to make the diff
    equal to the reqDiff and if it is less than the given K we are
    using it to reduce our search space
        .

    D(Debug issues faced, what to keep in mind next time)
        ->Value of ceil can be calculated with the formula(d + x - 1) /
    x,
    ceil and floor methods usually return float values so needs to be avoided.

*/
