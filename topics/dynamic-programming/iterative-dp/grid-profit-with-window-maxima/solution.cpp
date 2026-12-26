#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define f(i,a,b) for (long long i=(a); i<=(b); ++i)
#define fastio() ios::sync_with_stdio(false); cin.tie(nullptr)
#define pb push_back
/*

Problem: See DP_plus_Data_structure.jpg

Eg:

3 3 1

1 3 1

2 1 3

1 1 4

o/p: 8 = (2 + 3 + 3)



4 3 2

1 2 3

2 3 4

3 4 5

4 5 6

o/p: 15 = (6 + 5 + 4)



Soln:

    (1) Form 2

    (2) dp(i, j): max profit that we can get in [0...j] days s.t. the person is
@ ith place on jth day

    (3) dp(i, j) = ∀x∈[i-k, i+k]: max(profit[i][j] + dp(x,j - 1))

    (4) T.C. = O(n.m.k)

    (5) j : 0 -> n-1

        i : any order

    (6) CODE!!!

*/

#define int ll

#define INF 1e18

int n, m, k;

void solve() // O(n.m.k)

{

  cin >> n >> m >> k;

  int profit[n][m];

  f(i, 0, n - 1) f(j, 0, m - 1) { cin >> profit[i][j]; }

  vector<vector<int>> dp(n, vector<int>(m, -INF));

  f(i, 0, n - 1) { // for (j == 0)

    dp[i][0] = profit[i][0];
  }

  f(j, 1, m - 1) {

    f(i, 0, n - 1) {

      int &ans = dp[i][j] = -INF;

      f(x, max(0LL, i - k), min(n - 1, i + k)) {

        ans = max(ans, profit[i][j] + dp[x][j - 1]);
      }
    }
  }

  // debvmat(dp);

  int ans = -INF;

  f(i, 0, n - 1) { ans = max(ans, dp[i][m - 1]); }

  cout << ans << endl;
}

/*

C ->

F ->

F ->

T -> {DP + Data structure}

D -> {

    Made a mistake of doing inplace update in dp[0..n-1][j] with its
corresponding window max. values.

    Fixed by using temp[] to store window max. values separately.



    ⭐ We cannot do inplace update in the array for which we are finding window
max/min using mdq.

        because for shifting the window we need to erase leftmost el. of
original arr[] from current window

        which would get destroyed if we do inplace update.

}

*/

struct monotone_deque {

  deque<int> dq;

  void insert(int x) {

    while (dq.size() and dq.back() < x)
      dq.pop_back();

    dq.pb(x);
  }

  void erase(int x) {
    if (dq[0] == x)
      dq.pop_front();
  }

  int getMax() { return dq[0]; }
};

void build_window_max(int j, vector<vector<int>> &dp) {

  // dp[0..n-1][j]

  vector<int> temp(n); // ⭐ Imp, temp[i] = dp[i][j]

  monotone_deque mt;

  f(i, 0, k) {

    temp[0] = max(temp[0], dp[i][j]);

    mt.insert(dp[i][j]);
  }

  f(i, 1, n - 1) {

    if (i - k - 1 >= 0)
      mt.erase(dp[i - k - 1][j]);

    if (i + k < n)
      mt.insert(dp[i + k][j]);

    temp[i] = mt.getMax();
  }

  f(i, 0, n - 1) dp[i][j] = temp[i];
}

void solve1() // O(n.m)

{

  cin >> n >> m >> k;

  int profit[n][m];

  f(i, 0, n - 1) f(j, 0, m - 1) { cin >> profit[i][j]; }

  vector<vector<int>> dp(n, vector<int>(m, -INF));

  f(i, 0, n - 1) { dp[i][0] = profit[i][0]; }

  build_window_max(0, dp);

  f(j, 1, m - 1) {

    f(i, 0, n - 1) {

      int &ans = dp[i][j] = -INF;

      ans = max(ans, profit[i][j] + dp[i][j - 1]);
    }

    build_window_max(j, dp);
  }

  int ans = -INF;

  f(i, 0, n - 1) { ans = max(ans, dp[i][m - 1]); }

  cout << ans << endl;
}

signed main()

{

  fastio();

  // solve();

  solve1();

  return 0;
}
