#include <bits/stdc++.h>
using namespace std;

// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// template <typename T> using ordered_set = tree<T, null_type, less<T>,
// rb_tree_tag, tree_order_statistics_node_update>; template <typename T,
// typename R> using ordered_map = tree<T, R, less<T>, rb_tree_tag,
// tree_order_statistics_node_update>;
/*
    *s.find_by_order(k)     // kth element;
    s.order_of_key(k)       // number of elements less than k (first elements in
   case of map)
*/

long double PI = acos(-1.0);
const long double EPS = 1e-9;
const long long INF = 1e18;
const int MAXN = 1e6 + 1;

// clang-format off
#define int long long
#define endl '\n'
#define MOD 1'000'000'007
#define F first
#define S second
#define B begin()
#define E end()
#define pb push_back
#define eb emplace_back
#define sz(v) (int)((v).size())
#define rep(i, s, f) for (i = s; i < f; i++)
#define print(v) for(auto &z:v){cout<<z<<' ';cout<<'\n'}
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sortall(x) sort(all(x))
//<<fixed << setprecision(9)
// clang-format on

// Operator overloads
template <typename T1, typename T2>
istream &operator>>(istream &istream, pair<T1, T2> &p) {
  return (istream >> p.first >> p.second);
}
template <typename T> istream &operator>>(istream &istream, vector<T> &v) {
  for (auto &it : v)
    cin >> it;
  return istream;
}
template <typename T1, typename T2>
ostream &operator<<(ostream &ostream, const pair<T1, T2> &p) {
  return (ostream << p.first << " " << p.second);
}
template <typename T>
ostream &operator<<(ostream &ostream, const vector<T> &c) {
  for (auto &it : c)
    cout << it << " ";
  return ostream;
}

int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

typedef vector<int> vi;
typedef vector<vi> vvi;

/** --- Add Global Variables & Functions --- **/
string yes = "YES\n", no = "NO\n";
/** ---------------------------------------- **/

void precompute() {}

inline void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
}

int N, M; 
vi arr;

// L1: Stores subset sums modulo M for the first half of the array [0 ... N/2 - 1]
// L2: Stores subset sums modulo M for the second half of the array [N/2 ... N - 1]
map<int, int> L1, L2;

/**
 * helper:
 * Exhaustively explores all 2^(end - lvl) subsets for a half of the array.
 * At each index `lvl`:
 *   - Branch 1: Include arr[lvl] into the running sum, maintaining modulo M.
 *   - Branch 2: Exclude arr[lvl] from the sum.
 * When reaching `lvl == end`:
 *   - If end == N: records sum into L2 (second half).
 *   - Else: records sum into L1 (first half).
 */
void helper(int lvl, int end, int sum){
    if(lvl == end){
        if(end == N){
            L2[sum] += 1;
        }else{
            L1[sum] += 1;
        }

        return;
    }

    // Branch 1: Include current element
    helper(lvl+1, end, (sum+arr[lvl]) % M);
    
    // Branch 2: Exclude current element
    helper(lvl+1, end, sum);
}

/**
 * solve:
 * Finds the maximum possible subsequence sum modulo M.
 *
 * Meet-in-the-Middle Strategy:
 * 1. For N <= 35, a naive 2^N exhaustive search explodes (~3.4 * 10^10 operations).
 * 2. Splitting the array into two halves of size <= 18:
 *    - Left half [0, N/2): generates 2^(N/2) sums into L1.
 *    - Right half [N/2, N): generates 2^(N - N/2) sums into L2.
 * 3. Any total subsequence sum is (x + y) % M where x in L1 and y in L2.
 *    - Since 0 <= x, y < M, the sum x + y lies in [0, 2M - 2].
 *    - For x + y < M, (x + y) % M = x + y.
 *      To maximize x + y < M, find the largest y in L2 such that y < M - x.
 *      This is queried using prev(L2.lower_bound(M - x)).
 */
void solve() {
  // enter code here
  cin >> N >> M;
  arr.assign(N, 0);
  for(auto &it : arr) cin >> it;

  int sum = 0;

  // Step 1: Precompute all subset sums modulo M for the first half
  helper(0, N/2, sum);
  sum = 0;
  // Step 2: Precompute all subset sums modulo M for the second half
  helper(N/2, N, sum);
  
  int res = 0;

  // Step 3: For each subset sum in L1, find optimal partner in L2 using binary search
  for(auto &it : L1){
    int y = prev(L2.lower_bound(M - it.first))->first;
    res = max(res, it.first + y);
  }
  
  cout << res << endl;
}

int32_t main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
