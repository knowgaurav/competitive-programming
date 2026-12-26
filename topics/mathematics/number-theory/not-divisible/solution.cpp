#include <bits/stdc++.h>
using namespace std;

const int MAX_A = 1e6 + 1;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;
  vector<int> A(N);
  vector<int> freq(MAX_A, 0);
  int maxVal = 0;

  for (int i = 0; i < N; ++i) {
    cin >> A[i];
    freq[A[i]]++;
    maxVal = max(maxVal, A[i]);
  }

  vector<bool> isDivisible(MAX_A, false);

  for (int i = 1; i <= maxVal; ++i) {
    if (freq[i] == 0)
      continue;

    // If a number appears more than once, it's divisible by another instance
    if (freq[i] > 1) {
      isDivisible[i] = true;
    }

    // Mark all multiples of i as divisible
    for (int j = 2 * i; j <= maxVal; j += i) {
      if (freq[j] > 0) {
        isDivisible[j] = true;
      }
    }
  }

  int result = 0;
  for (int i = 0; i < N; ++i) {
    if (!isDivisible[A[i]]) {
      result++;
    }
  }

  cout << result << '\n';
  return 0;
}
