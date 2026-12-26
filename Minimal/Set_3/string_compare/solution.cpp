#include <bits/stdc++.h>
using namespace std;


bool StringCompare(string s, string t) {
	stack<char> st;

    for(char &ch : s){
        if(ch=='#'){
            if(!st.empty()) st.pop();
        }else{
            st.push(ch);
        }
    }

    string s1;

    while(!st.empty()){
        s1.push_back(st.top());
        st.pop();
    }

    for(char &ch : t){
        if(ch=='#'){
            if(!st.empty()) st.pop();
        }else{
            st.push(ch);
        }
    }

    string s2;

    while(!st.empty()){
        s2.push_back(st.top());
        st.pop();
    }

    return s1 == s2;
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
