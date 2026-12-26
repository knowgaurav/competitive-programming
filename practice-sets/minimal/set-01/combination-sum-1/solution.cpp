#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

vector<vector<int>> res;
int N;
vector<int> nums;
int sum;

void generate_subsets(int lvl, vector<int> &subset, int curr_sum){
    if(curr_sum == sum){
        res.push_back(subset);
        return;
    }

    for(int i=lvl; i<N; i++){
        if(curr_sum + nums[i] <= sum){
            subset.push_back(nums[i]);
            generate_subsets(i, subset, curr_sum + nums[i]);
            subset.pop_back();
        }
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    res.clear();
    N = candidates.size();
    nums = candidates;
    sum = target;
    vector<int> subset;
    generate_subsets(0, subset, 0);
    return res;
}

void checker() {
    int n, x, target;
    cin >> n >> target;
    vector<int> t;
    for (int i = 0; i < n; i++) {
        cin >> x;
        t.push_back(x);
    }
    auto v = combinationSum(t, target);
    for (auto &x : v) {
        sort(x.begin(), x.end());
    }
    sort(v.begin(), v.end());
    for (auto x : v) {
        for (auto y : x) cout << y << " ";
        cout << endl;
    }
}

int main() {
    ios_base :: sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);
    int t = 1;
    while (t--) {
        checker();
    }
    return 0;
}
