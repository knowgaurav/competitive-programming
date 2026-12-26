#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

vector<vector<int>> combinationSum(int k, int n) {
    vector<int> nums;

    for(int i=1; i<=9; i++){
        nums.push_back(i);
    }

    vector<vector<int>> res;
    int subsets = 1 << 9;

    for(int mask = 0; mask < subsets; mask++){
        vector<int> subset;
        int sum = 0;

        for(int i=0; i<nums.size(); i++){
            if(mask & (1<<i)){
                subset.push_back(nums[i]);
                sum += nums[i];
            }
        }

        if(sum == n && subset.size() == k){
            res.push_back(subset);
        }
    }

    return res;
}
