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

int MOD;

int add(int a, int b) {
  a %= MOD;
  b %= MOD;
  return (a + b) % MOD;
}

int subtract(int a, int b) {
  a %= MOD;
  b %= MOD;
  return ((a - b) % MOD + MOD) % MOD;
}

int multiply(int a, int b) {
  a %= MOD;
  b %= MOD;
  return (1LL * a * b) % MOD;
}

int divide(int a, int b) {
  if (b == 0)
    return 0;

  int res = 1, exp = MOD - 2;
  int base = b;
  while (exp) {
    if (exp % 2)
      res = (1LL * res * base) % MOD;
    base = (1LL * base * base) % MOD;
    exp /= 2;
  }
  return (1LL * a * res) % MOD;
}

int helper(string &eq) {
  string a, b, c, p;
  string op1, op2;
  string currStr = "";

  for (int i = 0; i < eq.size(); i++) {
    if (eq[i] == '(' || eq[i] == ')')
      continue;
    else if (isdigit(eq[i])) {
      currStr += eq[i];
    } else {
      if (eq[i] == ' ') {
        if (currStr == "")
          continue;

        if (a == "")
          a = currStr;
        else if (b == "")
          b = currStr;
        else if (c == "")
          c = currStr;
      } else if (op1 == "")
        op1 = eq[i];
      else if (op2 == "")
        op2 = eq[i];
      currStr = "";
    }
  }

  map<string, char> mp;
  mp["*"] = 100;
  mp["/"] = 100;
  mp["+"] = 50;
  mp["-"] = 50;

  p = currStr;

  while (!p.empty() && isspace(p.back()))
    p.pop_back();

  if (p.empty())
    return -1;

  MOD = stoll(p);

  int res = 0;
  int temp = 0;

  if (mp[op1] >= mp[op2]) {
    if (op1 == "*")
      temp = multiply(stoll(a), stoll(b));
    if (op1 == "/")
      temp = divide(stoll(a), stoll(b));
    if (op1 == "+")
      temp = add(stoll(a), stoll(b));
    if (op1 == "-")
      temp = subtract(stoll(a), stoll(b));

    if (op2 == "*")
      temp = multiply(temp, stoll(c));
    if (op2 == "/")
      temp = divide(temp, stoll(c));
    if (op2 == "+")
      temp = add(temp, stoll(c));
    if (op2 == "-")
      temp = subtract(temp, stoll(c));
  } else {
    if (op2 == "*")
      temp = multiply(stoll(b), stoll(c));
    if (op2 == "/")
      temp = divide(stoll(b), stoll(c));
    if (op2 == "+")
      temp = add(stoll(b), stoll(c));
    if (op2 == "-")
      temp = subtract(stoll(b), stoll(c));

    if (op1 == "*")
      temp = multiply(stoll(a), temp);
    if (op1 == "/")
      temp = divide(stoll(a), temp);
    if (op1 == "+")
      temp = add(stoll(a), temp);
    if (op1 == "-")
      temp = subtract(stoll(a), temp);
  }

  // cout << a << " " << b << " " << c << " " << MOD << endl;

  res = temp;
  res = ((res % MOD) + MOD) % MOD;

  return res;
}

void solve() {
  // enter code here
  string line;
  while (getline(cin, line)) {
    if (line.length() > 1) {
      // cout << line << endl;
      cout << helper(line) << endl;
    }
  }
}

int32_t main() {
  init();
  int t = 1;
  //   cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}

// #include <bits/stdc++.h>
// using namespace std;

// long double PI = acos(-1.0);
// const long double EPS = 1e-9;
// const long long INF = 1e18;
// const int MAXN = 1e6 + 1;

// #define int long long
// #define endl '\n'
// #define F first
// #define S second
// #define B begin()
// #define E end()
// #define pb push_back
// #define eb emplace_back
// #define sz(v) (int)((v).size())
// #define rep(i, s, f) for (i = s; i < f; i++)
// #define print(v) for(auto &z:v){cout<<z<<' ';cout<<'\n'}
// #define all(x) (x).begin(), (x).end()
// #define rall(x) (x).rbegin(), (x).rend()
// #define sortall(x) sort(all(x))

// template <typename T1, typename T2>
// istream &operator>>(istream &istream, pair<T1, T2> &p) {
//   return (istream >> p.first >> p.second);
// }
// template <typename T> istream &operator>>(istream &istream, vector<T> &v) {
//   for (auto &it : v)
//     cin >> it;
//   return istream;
// }
// template <typename T1, typename T2>
// ostream &operator<<(ostream &ostream, const pair<T1, T2> &p) {
//   return (ostream << p.first << " " << p.second);
// }
// template <typename T>
// ostream &operator<<(ostream &ostream, const vector<T> &c) {
//   for (auto &it : c)
//     cout << it << " ";
//   return ostream;
// }

// int dx[] = {0, 1, 0, -1, 1, 1, -1, -1};
// int dy[] = {1, 0, -1, 0, 1, -1, 1, -1};

// typedef vector<int> vi;
// typedef vector<vi> vvi;

// string yes = "YES\n", no = "NO\n";

// void precompute() {}

// inline void init() {
//   ios_base::sync_with_stdio(0);
//   cin.tie(0);
//   cout.tie(0);
// }

// int MOD;

// int add(int a, int b) {
//     a %= MOD;
//     b %= MOD;
//     return (a + b) % MOD;
// }

// int subtract(int a, int b) {
//     a %= MOD;
//     b %= MOD;
//     return ((a - b) % MOD + MOD) % MOD;
// }

// int multiply(int a, int b) {
//     a %= MOD;
//     b %= MOD;
//     return (1LL * a * b) % MOD;
// }

// int power(int base, int exp) {
//     int res = 1;
//     base %= MOD;
//     while (exp > 0) {
//         if (exp % 2 == 1) res = multiply(res, base);
//         base = multiply(base, base);
//         exp /= 2;
//     }
//     return res;
// }

// int modInverse(int n) {
//     // Assumes MOD is prime and n is not a multiple of MOD
//     return power(n, MOD - 2);
// }

// int divide(int a, int b) {
//     // Assumes b is non-zero modulo MOD
//     int inv_b = modInverse(b);
//     return multiply(a, inv_b);
// }

// void solve() {
//     string line;
//     if (!getline(cin, line) || line.empty())
//         return;

//     // find " mod "
//     size_t mod_pos = line.find(" mod ");
//     if (mod_pos == string::npos) return;

//     // extract the inside of the parentheses as the expression
//     size_t lp = line.find('('), rp = line.rfind(')');
//     if (lp == string::npos || rp == string::npos || rp < lp) return;
//     // [lp+1 .. rp-1]
//     string expression = line.substr(lp+1, rp - lp - 1);

//     // parse the modulus after " mod "
//     string p_str = line.substr(mod_pos + 5);
//     // trim trailing spaces
//     while (!p_str.empty() && isspace(p_str.back()))
//         p_str.pop_back();
//     if (p_str.empty()) return;

//     try {
//         MOD = stoll(p_str);
//         if (MOD <= 0) return;
//     } catch(...) {
//         return;
//     }

//     // tokenize "a op1 b op2 c"
//     stringstream ss(expression);
//     string a_str, op1, b_str, op2, c_str;
//     if (!(ss >> a_str >> op1 >> b_str >> op2 >> c_str))
//         return;

//     long long a, b, c;
//     try {
//         a = stoll(a_str);
//         b = stoll(b_str);
//         c = stoll(c_str);
//     } catch(...) {
//         return;
//     }

//     // precedence map
//     map<string,int> prec = {
//         {"*",100}, {"/",100},
//         {"+",50},  {"-",50}
//     };
//     if (!prec.count(op1) || !prec.count(op2)) return;

//     auto calc = [&](long long x, const string &op, long long y){
//         if (op=="*") return multiply(x,y);
//         if (op=="/") return divide(x,y);
//         if (op=="+") return add(x,y);
//         // op=="-"
//         return subtract(x,y);
//     };

//     long long temp, res;
//     if (prec[op1] >= prec[op2]) {
//         temp = calc(a, op1, b);
//         res  = calc(temp, op2, c);
//     } else {
//         temp = calc(b, op2, c);
//         res  = calc(a, op1, temp);
//     }

//     // final normalize
//     res = ((res % MOD) + MOD) % MOD;
//     cout << res << '\n';
// }

// int32_t main() {
//   init();
//   int t = 1;
//   cin >> t;
//   cin.ignore();
//   for (int i = 0; i < t; i++) {
//     solve();
//   }
//   return 0;
// }
