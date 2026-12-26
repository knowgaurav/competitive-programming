#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

long long int multiplesSum(int num, int n) {
  long long x = (n - 1) / num;
  long long k = x * (x + 1) / 2;
  return k * num;
}

long long int solve(int n) {
  long long int res = 0;

  res += multiplesSum(3, n);
  res += multiplesSum(5, n);
  res -= multiplesSum(15, n);

  return res;
}

int main() {
  string t_temp;
  getline(cin, t_temp);

  int t = stoi(ltrim(rtrim(t_temp)));

  for (int t_itr = 0; t_itr < t; t_itr++) {
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    cout << solve(n) << endl;
  }

  return 0;
}

string ltrim(const string &str) {
  string s(str);

  s.erase(s.begin(),
          find_if(s.begin(), s.end(), [](unsigned char c) { return !std::isspace(c); }));

  return s;
}

string rtrim(const string &str) {
  string s(str);

  s.erase(
      find_if(s.rbegin(), s.rend(), [](unsigned char c) { return !std::isspace(c); }).base(),
      s.end());

  return s;
}
