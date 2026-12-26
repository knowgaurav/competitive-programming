
#include <bits/stdc++.h>
using namespace std;


vector<int> FindRepeated(vector<int> &a)
{
    // Complete the function
    int xor_res = 0;
    for(int &ele : a) xor_res ^= ele;

    int one_bit = 0;

    for(int i=0; i<32; i++){
        if((xor_res & (1<<i))){
            one_bit = i;
            break;
        }
    }

    int num_1 = 0, num_2 = 0;

    for(int &ele : a){
        if(ele & (1<<one_bit)){
            num_1 ^= ele;
        }else{
            num_2 ^= ele;
        }
    }

    if(num_1 > num_2){
        swap(num_1, num_2);
    }

    return {num_1, num_2};
}


int main()
{
    ios_base::sync_with_stdio(NULL);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;

    vector<int> a(2 * n + 2);

    for (int i = 0; i < 2 * n + 2; i++)
        cin >> a[i];

    vector<int> ans = FindRepeated(a);
    cout << ans[0] << " " << ans[1] << "\n";
}
