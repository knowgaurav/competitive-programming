#include <bits/stdc++.h>
using namespace std;
#define int long long
void solve() {
  // enter code here
  int n, m; cin >> n >> m;
  int arr[n][m];
  for(int i=0; i<n; i++){
    for(int j=0; j<m; j++){
        cin >> arr[i][j];
    }
  }
  for(int i=0; i<n; i++){
    for(int j=0; j<=m/2; j++){
        swap(arr[i][j], arr[i][m-j-1]);
    }
  }
  for(int i=0; i<n; i++){
    for(int j=0; j<m; j++){
        cout << arr[i][j] << " ";
    }
    cout << endl;
  }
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
