class Solution {
public:
  vector<string> res;
  string curr;

  vector<string> getSplits(string &s) {
    vector<string> res;
    stringstream ss(s);
    string word;

    while (getline(ss, word, '.')) {
      res.push_back(word);
    }

    return res;
  }

  bool isValid(string &s) {
    vector<string> splits = getSplits(s);
    if (splits.size() < 4)
      return false;

    for (string &sp : splits) {
      int num = stoi(sp);
      if (num > 255 || to_string(num) != sp)
        return false;
    }

    return true;
  }

  void helper(int idx, int k, string &s) {
    if (k > 3)
      return;

    // lvl
    if (idx == s.length()) {
      if (k == 3 && isValid(curr)) {
        res.push_back(curr);
      }

      return;
    }

    // choice
    // 1.
    curr += s[idx];
    curr += '.';
    helper(idx + 1, k + 1, s);
    curr.pop_back();
    curr.pop_back();

    // 2.
    curr += s[idx];
    helper(idx + 1, k, s);
    curr.pop_back();
  }

  vector<string> restoreIpAddresses(string s) {
    if (s.length() > 12)
      return res;
    helper(0, 0, s);
    return res;
  }
};
