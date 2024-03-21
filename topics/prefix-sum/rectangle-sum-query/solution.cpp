#include <bits/stdc++.h>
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
ll arr[1001][1001];
int n, m, q;
int calcSubmatSum(int x1, int y1, int x2, int y2){
    ll res = arr[x2][y2];
    if(y1-1 >= 0) res -= arr[x2][y1-1];
    if(x1-1>=0) res -= arr[x1-1][y2];
    if(x1-1>=0 && y1-1>=0) res += arr[x1-1][y1-1];
    res = res%MOD;
    if(res < 0) res += MOD;
    return res;
}
void solve() {
  // actual code for problem solving
  cin >> n >> m >> q;
  for(int i=0; i<n; i++){
    for(int j=0; j<m; j++){
        cin >> arr[i][j];
    }
  }
  for(int i=0; i<n; i++){
    for(int j=1; j<m; j++){
        arr[i][j] += arr[i][j-1];
    }
  }
  for(int j=0; j<m; j++){
    for(int i=1; i<n; i++){
        arr[i][j] += arr[i-1][j];
    }
  }
  while(q--){
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    cout << calcSubmatSum(x1-1, y1-1, x2-1, y2-1) << endl;
  }
}
int main() {
  init();
  int t = 1;
//   cin >> t;
  for (int i = 0; i < t; i++) {
    solve();
  }
  return 0;
}
