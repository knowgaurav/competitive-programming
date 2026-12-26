#include <bits/stdc++.h>
using namespace std;

void pushStack(string &s, stack<char> &st) {
  for (char &ch : s) {
    if (ch == '#' && !st.empty()) {
      st.pop();
    } else if (ch != '#') {
      st.push(ch);
    }
  }
}

string getString(stack<char> &st) {
  string res = "";

  while (!st.empty()) {
    res += st.top();
    st.pop();
  }

  return res;
}

bool StringCompare(string s, string t) {
  stack<char> s1, t1;

  pushStack(s, s1);
  pushStack(t, t1);

  string res1 = getString(s1);
  string res2 = getString(t1);

  return res1 == res2;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  string s, t;
  cin >> s >> t;
  if (StringCompare(s, t))
    cout << "Yes";
  else
    cout << "No";
}
