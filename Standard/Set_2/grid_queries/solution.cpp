
#include <bits/stdc++.h>
using namespace std;


bool search(vector<vector<int>> &grid, int x)
{
	//Complete the function
    int N = grid.size(), M = grid[0].size();
    int i=0, j=M-1;

    while(i<N && j>=0){
        if(grid[i][j] == x){
            return true;
        }else if(grid[i][j] > x){
            j--;
        }else{
            i++;
        }
    }

    return false;
}


int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	int n, m;
	cin >> n >> m;
	
	vector<vector<int>> grid(n, vector<int>(m));
	
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
			cin >> grid[i][j];
	}
	
	int q;
	cin >> q;
	
	while (q--)
	{
		int x;
		cin >> x;
		if (search(grid, x))
			cout << "Yes\n";
		else
			cout << "No\n";
	}
}
