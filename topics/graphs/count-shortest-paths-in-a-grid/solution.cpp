#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);

#define newl "\n"
#define MOD 1'000'000'007

#define F first
#define S second

typedef long long int ll;
typedef vector<ll> vl;
typedef vector<vl> vvl;

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int n, m;
vector<vector<char>> mat;
vvl dist;
vvl numPaths;

int dx[] = {+1, -1, 0, 0};
int dy[] = {0, 0, +1, -1};

/*
6 6
S . # . . .
. . # . . .
# . # . # .
. . . . # .
# # # # . .
F . . . . .
*/

bool isValid(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m; }

void solve() {
  // actual code for problem solving
  cin >> n >> m;
  mat.assign(n, vector<char>(m));
  dist.assign(n, vl(m, 1e9));
  numPaths.assign(n, vl(m, 0));

  pair<int, int> st, en;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> mat[i][j];
      if (mat[i][j] == 'S')
        st = {i, j};
      if (mat[i][j] == 'F')
        en = {i, j};
    }
  }

  queue<pair<int, int>> q;
  q.push(st);
  dist[st.F][st.S] = 0;
  numPaths[st.F][st.S] = 1;

  while (!q.empty()) {
    auto curr = q.front();
    q.pop();

    for (int k = 0; k < 4; k++) {
      int nI = curr.F + dx[k];
      int nJ = curr.S + dy[k];

      if (isValid(nI, nJ) && mat[nI][nJ] != '#') {
        if (dist[curr.F][curr.S] + 1 < dist[nI][nJ]) {
          dist[nI][nJ] = dist[curr.F][curr.S] + 1;
          numPaths[nI][nJ] = numPaths[curr.F][curr.S];
          q.push({nI, nJ});
        } else if (dist[curr.F][curr.S] + 1 == dist[nI][nJ]) {
          numPaths[nI][nJ] += numPaths[curr.F][curr.S];
        }
      }
    }
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cout << dist[i][j] << ',' << numPaths[i][j] << "  ";
    }
    cout << endl;
  }

  cout << numPaths[en.F][en.S] << endl;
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
