#include <bits/stdc++.h>
using namespace std;
#define newl "\n"
typedef long long int ll;
typedef unsigned long long int ull;
typedef long double ld;
typedef vector<ll> vl;
typedef vector<vl> vvl;

#define MOD 1'000'000'007

void init() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
#ifndef ONLINE_JUDGE
  freopen("in.txt", "r", stdin);
  freopen("out.txt", "w", stdout);
#endif
}

vl fact(200'005, 1);
void precomputeFact() {
  for (int i = 2; i < 200'005; ++i) {
    fact[i] = fact[i - 1] * i;
    fact[i] %= MOD;
  }
}

ll bin_pow(ll base, ll exp, ll mod = LLONG_MAX) {
  ll result = 1;
  while (exp > 0) {
    if (exp % 2 == 1)
      result = (result * base) % mod;
    base = (base * base) % mod;
    exp /= 2;
  }
  return result;
}

ll invMod(ll a, ll mod = LLONG_MAX) { return bin_pow(a, mod - 2, mod) % mod; }

void solve() {
  ll n, m;
  cin >> n >> m;
  ll nm_fact = fact[n + m];
  ll n_fact = fact[n];
  ll m_fact = fact[m];
  ll n_fact_inv = invMod(n_fact, MOD);
  ll m_fact_inv = invMod(m_fact, MOD);
  ll ans = (((nm_fact * n_fact_inv) % MOD) * m_fact_inv) % MOD;
  cout << ans << "\n";
}

int main() {
  init();
  precomputeFact();
  ll t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
