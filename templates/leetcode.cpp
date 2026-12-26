/*---------------[ Strategy Guide - Tags Reference ]---------------*

   D   P   G   B       ⭐ D : Decode the operation
                       ⭐ D : Dimensional Setup (2D Grid / Matrix)
                       ⭐ G : Greedy / Sorting / Two Pointers
                       ⭐ T : Think in reverse / Backtrack
                       ⭐ P : Prefix Sum / Suffix Trick
                       ⭐ B : Bit Manipulation / Bitmasking

   DP  BS  SL  RE      ⭐ DP : Dynamic Programming
                       ⭐ BS : Binary Search
                       ⭐ SL : Sliding Window
                       ⭐ RE : Recursion & Memoization

*------------------------------------------------------------------*/

#include <bits/stdc++.h>
using namespace std;

// Uncomment for Leetcode local debugging
// #define DEBUG

#ifdef DEBUG
#define see(...) cerr << "(" << #__VA_ARGS__ << "): ", dbg_out(__VA_ARGS__)
#else
#define see(...)
#endif

void dbg_out() { cerr << '\n'; }
template <typename Head, typename... Tail> void dbg_out(Head H, Tail... T) {
  cerr << ' ' << H;
  dbg_out(T...);
}

template <typename T> ostream &operator<<(ostream &os, const vector<T> &v) {
  os << '{';
  string sep = "";
  for (const auto &x : v)
    os << sep << x, sep = ", ";
  return os << '}';
}

template <class T> bool cmin(T &a, const T &b) {
  return b < a ? (a = b, 1) : 0;
}
template <class T> bool cmax(T &a, const T &b) {
  return a < b ? (a = b, 1) : 0;
}

// Optional: Modular Int class if needed
const int MOD = 1e9 + 7;
struct mi {
  int v;
  mi() : v(0) {}
  mi(int64_t _v) {
    v = int(_v % MOD);
    if (v < 0)
      v += MOD;
  }
  mi &operator+=(const mi &m) {
    if ((v += m.v) >= MOD)
      v -= MOD;
    return *this;
  }
  mi &operator-=(const mi &m) {
    if ((v -= m.v) < 0)
      v += MOD;
    return *this;
  }
  mi &operator*=(const mi &m) {
    v = int((int64_t)v * m.v % MOD);
    return *this;
  }
  friend mi pow(mi a, int64_t p) {
    mi ans = 1;
    while (p) {
      if (p & 1)
        ans *= a;
      a *= a;
      p >>= 1;
    }
    return ans;
  }
  friend mi inv(const mi &a) { return pow(a, MOD - 2); }
  mi &operator/=(const mi &m) { return (*this) *= inv(m); }

  friend mi operator+(mi a, const mi &b) { return a += b; }
  friend mi operator-(mi a, const mi &b) { return a -= b; }
  friend mi operator*(mi a, const mi &b) { return a *= b; }
  friend mi operator/(mi a, const mi &b) { return a /= b; }

  friend ostream &operator<<(ostream &os, const mi &m) { return os << m.v; }
  friend istream &operator>>(istream &is, mi &m) {
    int64_t x;
    is >> x;
    m = mi(x);
    return is;
  }
};

// Main Leetcode class template
class Solution {
public:
  int solveSomething(vector<int> &nums) {
    // Your solution logic here
    return 0;
  }
};
