#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
  int Q; cin >> Q;
  int num = 0;

  while(Q--){
    int op; cin >> op;
    long long i;
    if(op <= 4) cin >> i;
    
    if(op == 1){
        if(num & (1LL<<i)) cout << 1 << endl;
        else cout << 0 << endl;
    }else if(op == 2){  
        num |= (1LL<<i);
    }else if(op == 3){
        num &= (~(1LL<<i));
    }else if(op == 4){
        num ^= (1LL<<i);
    }else if(op == 5){
        int flag = true;
        for(int i=0; i<60; i++){
            if((num & (1LL<<i)) == 0){
                flag = false;
                break;
            }
        }
        cout << flag << endl;
    }else if(op == 6){
        int flag = false;
        for(int i=0; i<60; i++){
            if((num & (1LL<<i))){
                flag = true;
                break;
            }
        }
        cout << flag << endl;
    }else if(op == 7){
        int flag = true;
        for(int i=0; i<60; i++){
            if((num & (1LL<<i))){
                flag = false;
                break;
            }
        }
        cout << flag << endl;
    }else if(op == 8){
        int count = 0;
        for(int i=0; i<60; i++){
            if((num & (1LL<<i))){
                count++;
            }
        }
        cout << count << endl;
    }else{
        cout << num << endl;
    }
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int t = 1;
  while(t--) {
    solve();
  }

  return 0;
}
