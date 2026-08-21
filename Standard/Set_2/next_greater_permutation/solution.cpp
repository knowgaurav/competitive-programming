
#include <bits/stdc++.h>
using namespace std;


void solve(vector<int> &v)
{
	// Complete the function
    int pivot = -1;
    int N = v.size();

    if(N == 1) return;

    for(int i=N-2; i>=0; i--){
        if(v[i] < v[i+1]){
            pivot = i;
            break;
        }
    }

    if(pivot == -1){
        reverse(v.begin(), v.end());
        return;
    }

    int next_greater = -1;
    for(int i=pivot+1; i<N; i++){
        if(v[i] > v[pivot]){
            next_greater = i;
        }else{
            break;
        }
    }

    swap(v[pivot], v[next_greater]);
    reverse(v.begin()+pivot+1, v.end());
}


int main() {
	int n;
	cin >> n;
	vector <int> v(n);
	for (auto &i : v)
		cin >> i;

	solve(v);

	for (auto i : v)
		cout << i << " ";
	cout << "\n";
}
