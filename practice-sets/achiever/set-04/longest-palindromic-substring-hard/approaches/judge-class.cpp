#include <bits/stdc++.h>
using namespace std;
// class Solution {
// public:
//     string longestPalindrome(string s) {
//         // using Manacher's Algorithm
//         int n = 2*s.length()+1;
//         string temp = "#";
//         for(char &ch : s){
//             temp += ch;
//             temp += "#";
//         }

//         vector<int> p(n, 1);
//         int l = 1, r = 1; // initial boundary

//         for(int i=0; i<n-1; i++){
//             // check for mirror
//             if(i>1){
//                 p[i] = max(0, min(r-i, p[l+(r-i)]));
//             }

//             // check for boundary characters
//             while(i+p[i]<n && temp[i+p[i]] == temp[i-p[i]]){
//                 p[i]++;
//             }

//             // update the boundary
//             if(i+p[i] > r){
//                 l = i-p[i];
//                 r = i+p[i];
//             }
//         }

//         int maxLen = 0, startIdx = -1;

//         for(int i=0; i<n; i++){
//             if(p[i] > maxLen){
//                 maxLen = p[i];
//                 startIdx = i;
//             }
//         }

//         maxLen -= 1;

//         if(maxLen % 2){
//             // odd len palindrome
//             return s.substr(1+startIdx/2-(maxLen+1)/2, maxLen);
//         }else{
//             // even len palindrome
//             return s.substr(startIdx/2-(maxLen+1)/2, maxLen);
//         }
//     }
// };

class Solution {
public:
  string longestPalindrome(string s) {
    if (s.empty())
      return "";

    // Transforming the input string
    string temp = "#";
    for (char ch : s) {
      temp += ch;
      temp += "#";
    }

    int n = temp.size();
    vector<int> p(n, 0);
    int l = 0, r = 0; // Center and right boundary

    for (int i = 0; i < n; i++) {
      int mirror = 2 * l - i;
      if (i < r) {
        p[i] = min(r - i, p[mirror]);
      }

      // Expand around center
      while (i + p[i] + 1 < n && i - p[i] - 1 >= 0 &&
             temp[i + p[i] + 1] == temp[i - p[i] - 1]) {
        p[i]++;
      }

      // Update the right boundary
      if (i + p[i] > r) {
        l = i;
        r = i + p[i];
      }
    }

    // Find the longest palindrome
    int maxLen = 0, startIdx = 0;
    for (int i = 0; i < n; i++) {
      if (p[i] > maxLen) {
        maxLen = p[i];
        startIdx = i;
      }
    }

    // Extract the longest palindrome from the original string
    int start = (startIdx - maxLen) / 2;
    return s.substr(start, maxLen);
  }
};
