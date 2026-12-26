#include <bits/stdc++.h>
using namespace std;

int get_less_than_count(vector<int> &nums, int num){
    auto it = lower_bound(nums.begin(), nums.end(), num);
    
    if(it != nums.begin()){
        it--;
        return it - nums.begin() + 1; 
    }

    return 0;
}

int KthElement(vector<int> &a, vector<int> &b, int k)
{
    // Complete the function
    long long low = 1, high = 1e6;
    int res = -1;

    while(low <= high){
        long long mid = low + (high-low)/2;

        int count_1 = get_less_than_count(a, mid);
        int count_2 = get_less_than_count(b, mid);

        if(count_1+count_2 <= k-1){
            res = mid;
            low = mid+1;
        }else{
            high = mid-1;
        }
    }

    return res;
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m, k;
    cin >> n >> m >> k;
    
    vector<int> a(n), b(m);
    
    for (int i = 0; i < n; i++)
        cin >> a[i];
    
    for (int i = 0; i < m; i++)
        cin >> b[i];
    
    cout << KthElement(a, b, k) << '\n';

    return 0;
}
