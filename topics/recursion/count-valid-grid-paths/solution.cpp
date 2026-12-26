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

// Direction vectors: 0: Right, 1: Down, 2: Left, 3: Up
int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};
char dir[] = {'R', 'D', 'L', 'U'};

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

// Global path pattern string (length 48) and 7x7 visited matrix
string S;
int N;
vector<vector<int>> grid(7, vector<int>(7, 0));

// Check if (r, c) is within the 7x7 grid bounds and not yet visited
bool is_valid(int r, int c){
    return r>=0 && r<7 && c>=0 && c<7 && !grid[r][c];
}

// A cell is blocked if it is out-of-bounds or already visited
bool is_blocked(int r, int c){
    return !is_valid(r, c);
}

/**
 * Geometric Wall-Splitting Pruning:
 * If the current path hits a wall or visited cell directly ahead/behind,
 * but both perpendicular lateral sides are open, continuing in one direction
 * irrevocably partitions the unvisited cells into two disjoint components.
 * Because a self-avoiding path cannot cross its own trail, visiting both
 * components becomes impossible -> Hamiltonian path cannot be completed.
 */
bool check_current(int r, int c){
    bool up_blocked = is_blocked(r-1, c);
    bool down_blocked = is_blocked(r+1, c);
    bool left_blocked = is_blocked(r, c-1);
    bool right_blocked = is_blocked(r, c+1);

    // Case 1: Vertical barrier (cannot go Up or Down, but both Left and Right are open)
    if(up_blocked && down_blocked && !left_blocked && !right_blocked) return true;
    // Case 2: Horizontal barrier (cannot go Left or Right, but both Up and Down are open)
    if(left_blocked && right_blocked && !up_blocked && !down_blocked) return true;

    return false;
}

/**
 * Backtracking Search:
 * Explores valid paths of length 48 from (0, 0) to (6, 0) covering all 49 cells.
 * @param r      Current row (0-indexed)
 * @param c      Current column (0-indexed)
 * @param steps  Number of steps taken so far (0 to 48)
 * @return Total number of valid complete Hamiltonian paths matching pattern S
 */
int helper(int r, int c, int steps){
    // Early Target Pruning:
    // If we reach the target cell (6, 0) before step 48, we can never visit
    // all 49 cells because (6, 0) is the designated terminal cell.
    if(r==6 && c==0){
        if(steps < 48) 
            return 0;
    }

    // Base Case: Completed 48 steps
    if(steps == 48){
        // Valid Hamiltonian path if and only if we are at the destination (6, 0)
        if(r==6 && c==0){
            return 1;
        }

        return 0;
    }

    // Prune immediately if the current configuration partitions the unvisited grid
    if(check_current(r, c)){
        return 0;
    }

    // Mark current cell as visited in the active path
    grid[r][c] = 1;
    int res = 0;

    // Wildcard step: explore all 4 cardinal directions
    if(S[steps] == '?'){
        for(int k=0; k<4; k++){
            int new_r = r + dx[k];
            int new_c = c + dy[k];

            if(is_valid(new_r, new_c)){
                S[steps] = dir[k];
                res += helper(new_r, new_c, steps+1);
                S[steps] = '?'; // Backtrack character choice
            }
        }
    }else{
        // Forced direction specified by input pattern
        char curr_dir = S[steps];
        int new_r = r, new_c = c;

        if(curr_dir == 'R'){
            new_c += 1;
        }else if(curr_dir == 'L'){
            new_c -= 1;
        }else if(curr_dir == 'U'){
            new_r -= 1;
        }else{
            new_r += 1;
        }

        if(is_valid(new_r, new_c)){
            res += helper(new_r, new_c, steps+1);
        }
    }

    // Backtrack: unmark current cell for other path explorations
    grid[r][c] = 0;
    return res;
}

void solve() {
  // enter code here
  cin >> S;
  N = S.length();

  cout << helper(0, 0, 0) << endl;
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
