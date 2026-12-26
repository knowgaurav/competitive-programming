// Longest Increasing Subsequence (LIS) with Full Sequence Reconstruction
// Time Complexity: O(n log n) via binary search (lower_bound) on monotonic tails
// Space Complexity: O(n) for tail array, predecessor pointers (parent), and length tails (back)

#include <bits/stdc++.h>
using namespace std;

int n;
int x[1010];

int main() {
	// Read sequence length and elements
	cin>>n;

	for(int i=0; i<n; i++) cin>>x[i];

	// lis[k]: Smallest tail element among all valid increasing subsequences of length (k + 1).
	// Strictly increasing order is maintained at all times, enabling binary search.
	vector<int> lis;

	// parent[i]: Stores the index in x[] of the predecessor of x[i] in the reconstructed LIS.
	int parent[n]; // prev ele.

	// back[len]: Stores the index in x[] of the tail element for a subsequence of length 'len'.
	int back[n]; // new ele. ending at k idx

	back[0]=-1;
	for(int i=0; i<n; i++) {
		// Find the first tail >= x[i] using binary search
		auto it = lower_bound(lis.begin(), lis.end(), x[i]);

		if(it == lis.end()) {
			// x[i] is strictly greater than all existing tails -> extends the maximum LIS length
			int len = lis.size();
			parent[i]=back[len];      // Predecessor is the element that ended the length 'len' subsequence
			lis.push_back(x[i]);      // New tail for length (len + 1)
			back[len+1]=i;            // Record index of tail for length (len + 1)
		} else {
			// x[i] can replace a larger tail at position 'pos' (length pos + 1)
			int pos = it-lis.begin();
			parent[i]=(pos==0?-1:back[pos]); // Predecessor is tail of length 'pos', or -1 if length 1
			*it = x[i];                       // Greedily update tail to a smaller value
			back[pos+1]=i;                    // Update tail index for length (pos + 1)
		}
	}
	cout << lis.size() << endl;
	
	// Backtrack from the last element of the LIS using predecessor pointers
	vector<int> ans;
	int index = back[lis.size()]; // start from last element of LIS
	while(index != -1) {
	     ans.push_back(x[index]);
// 		cout << x[index] << " ";
		index = parent[index];
	}
	
	// Reverse to restore original chronological order
	reverse(ans.begin(), ans.end());
	
	for(auto v : ans) cout << v << " ";

}
