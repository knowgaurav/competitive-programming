#include <bits/stdc++.h>

using namespace std;

#define newl "\n"
#define MOD 1000000000
#define ll long long

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts INTEGER n as parameter.
 */

vector<int> solve(int n) {
  vector<int> res(n + 1, 1);

  for (int i = 2; i <= n; i++) {
    vector<int> curr(n + 1, 1);

    for (int j = 1; j <= i / 2; j++) {
      long long temp = (res[j - 1] + res[j]) % MOD;
      curr[j] = curr[i - j] = temp;
    }

    res = curr;
  }

  return res;
}
