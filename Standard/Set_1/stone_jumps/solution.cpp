#include <bits/stdc++.h>
using namespace std;

bool isReach(vector<int> jump)
{
	// Complete the function
    int N = jump.size();
    vector<int> dp(N, 0);

    dp[0] = jump[0];

    for(int i=1; i<N; i++){
        dp[i] = max(dp[i-1], i+jump[i]);
        if(dp[i] == i) break;
    }

    return dp[N-1] >= N-1;
}

int main()
{
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	int n;
	cin >> n;
	vector<int> jump(n);
	for (auto &i : jump)
		cin >> i;

	if (isReach(jump))
		cout << "Yes\n";
	else
		cout << "No\n";
	return 0;
}
