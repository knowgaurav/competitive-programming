#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

int N;
string S;

bool check_palindrome(int st, int en){
    while(st <= en){
        if(S[st] != S[en]){
            return false;
        }
        st++;
        en--;
    }
    return true;
}

bool validPalindrome(string s) {
    S = s;
    N = S.length();
    if(check_palindrome(0, N-1)) return true;
    
    int st = 0, en = N-1;
    while(st <= en){
        if(S[st] != S[en]){
            break;
        }
        st++;
        en--;
    }
    
    return check_palindrome(st+1, en) || check_palindrome(st, en-1);
}

void solve() {
    cin >> S;
    if(validPalindrome(S)) cout << 'Y' << endl;
    else cout << 'N' << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
