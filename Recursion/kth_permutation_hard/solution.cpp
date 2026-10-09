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

// Upper bound for k to prevent 64-bit integer overflow during factorial accumulation
const long long max_k_value = 1000000000LL;

/**
 * Recursive Factoradic Permutation Builder:
 * Maps zero_based_rank to the specific permutation sequence by dividing into
 * factorial blocks of size (remaining_elements - 1)!.
 *
 * @param zero_based_rank 0-indexed rank of permutation remaining to be decoded
 * @param factorial Precomputed factorial table where factorial[i] = min(i!, max_k_value + 1)
 * @param numbers Sorted pool of available digits remaining to place
 * @param answer Output vector accumulating the permutation elements in order
 */
void build_kth_permutation(
    long long zero_based_rank,
    const vector<long long>& factorial,
    vector<int>& numbers,
    vector<int>& answer
)
{
    // Base case: all available numbers have been placed
    if(numbers.empty())
    {
        return;
    }

    // Number of permutations possible with the remaining suffix elements after choosing one digit
    int remaining_count = static_cast<int>(numbers.size()) - 1;
    long long block_size = factorial[remaining_count];

    // Quotient selects which digit from the sorted available pool leads the current block
    int selected_index = static_cast<int>(zero_based_rank / block_size);

    // Place the selected number into answer and erase it from the available pool
    answer.push_back(numbers[selected_index]);
    numbers.erase(numbers.begin() + selected_index);

    // Modulo computes the rank of the sub-permutation within the chosen block
    zero_based_rank %= block_size;

    // Recurse to determine the subsequent digits
    build_kth_permutation(zero_based_rank, factorial, numbers, answer);
}

void solve()
{
    int n;
    long long k;

    cin >> n >> k;

    // factorial[i] represents min(i!, max_k_value + 1)
    vector<long long> factorial;
    factorial.push_back(1);

    int suffix_count = 0;

    // Compute factorials up to the minimal suffix length needed such that suffix_count! >= k.
    // Because 13! > 10^9, suffix_count is at most 13.
    while(suffix_count < n && factorial.back() < k)
    {
        suffix_count++;

        long long next_factorial = factorial.back() * suffix_count;
        next_factorial = min(next_factorial, max_k_value + 1);

        factorial.push_back(next_factorial);
    }

    // Prefix Invariance Optimization:
    // The first (n - suffix_count) elements will NEVER change from their natural sorted order
    // within the first k permutations, so we directly append 1, 2, ..., prefix_count.
    int prefix_count = n - suffix_count;

    vector<int> answer;
    answer.reserve(n);

    for(int number = 1; number <= prefix_count; number++)
    {
        answer.push_back(number);
    }

    // The active candidate pool consists solely of the remaining suffix elements
    vector<int> numbers;

    for(int number = prefix_count + 1; number <= n; number++)
    {
        numbers.push_back(number);
    }

    // Convert 1-based k to 0-based rank for exact division/modulo mapping
    long long zero_based_rank = k - 1;

    // Recursively decode the k-th permutation for the active suffix
    build_kth_permutation(zero_based_rank, factorial, numbers, answer);

    // Output the reconstructed n-element permutation
    for(int value : answer)
    {
        cout << value << " ";
    }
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
