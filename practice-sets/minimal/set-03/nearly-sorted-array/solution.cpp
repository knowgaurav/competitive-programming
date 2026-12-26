#include <bits/stdc++.h>
using namespace std;


void NearlySort()
{
	//Complete the function
    priority_queue<int> pq;
    int N, K; cin >> N >> K;
    vector<int> arr(N, 0);
    for(auto &it : arr) cin >> it;

    for(int i=0; i<N; i++){
        pq.push(-arr[i]);

        if(pq.size() > K+1){
            cout << -pq.top() << " ";
            pq.pop();
        }
    }

    while(!pq.empty()){
        cout << -pq.top() << " ";
        pq.pop();
    }
}


int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	
		NearlySort();

	return 0;
}
