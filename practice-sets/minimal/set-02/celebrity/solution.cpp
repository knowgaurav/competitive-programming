#include <bits/stdc++.h>
using namespace std;

int FindCeleb(vector<vector<int>> &a) {
  // Complete the solution
  int N = a.size();
  vector<int> inDegree(N, 0), outDegree(N, 0);

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (a[i][j]) {
        inDegree[j]++;
        outDegree[i]++;
      }
    }
  }

  for (int i = 0; i < N; i++) {
    if (inDegree[i] == N - 1 && outDegree[i] == 0) {
      return i + 1;
    }
  }

  return -1;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  cout.tie(NULL);

  int n;
  cin >> n;

  vector<vector<int>> a(n, vector<int>(n));

  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      cin >> a[i][j];

  cout << FindCeleb(a) << '\n';
}
