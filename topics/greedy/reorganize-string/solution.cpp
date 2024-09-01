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

void solve() {
  // actual code for problem solving
}

class Solution {
public:
  string reorganizeString(string s) {
    int maxFreq = 0;
    map<char, int> mp;
    for (char &ch : s) {
      mp[ch]++;
      maxFreq = max(maxFreq, mp[ch]);
    }

    if (maxFreq > ceil(s.length() / 2.0))
      return "";

    priority_queue<pair<int, char>> pq;

    for (auto it : mp) {
      pq.push({it.second, it.first});
    }

    string res = "";

    while (pq.size() >= 2) {
      pair<int, char> top1 = pq.top();
      pq.pop();
      pair<int, char> top2 = pq.top();
      pq.pop();

      res += top1.second;
      res += top2.second;

      if (top1.first - 1 > 0) {
        top1.first -= 1;
        pq.push(top1);
      }

      if (top2.first - 1 > 0) {
        top2.first -= 1;
        pq.push(top2);
      }
    }

    if (!pq.empty()) {
      res += pq.top().second;
    }

    return res;
  }
};

int main() {
  init();
  int t = 1;
  // cin >> t;

  for (int i = 0; i < t; i++) {
    solve();
  }

  return 0;
}
