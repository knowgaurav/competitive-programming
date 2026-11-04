#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long putMarbles(vector<int>& weights, int k) {
        int N = weights.size();
        long long res = 0;
        vector<long long> sums;

        // Partitioning into k contiguous bags requires k - 1 cuts.
        // A cut between index i and i + 1 adds weights[i] + weights[i+1] to the score.
        for(int i=0; i<N-1; i++){
            sums.push_back(weights[i]+weights[i+1]);
        }

        // Sort all possible partition boundary costs to pick extreme cuts greedily
        sort(sums.begin(), sums.end());

        // The first and last marbles are permanent endpoints across all partitions
        long long max_sum = weights[0] + weights[N-1];
        long long min_sum = weights[0] + weights[N-1];

        N = sums.size();

        // Greedily pick the k-1 largest cuts for max score and k-1 smallest cuts for min score
        for(int i=0; i<k-1; i++){
            max_sum += sums[N-i-1];
            min_sum += sums[i];
        }

        // Base endpoints cancel out completely: res = (max_cuts - min_cuts)
        res = max_sum - min_sum;

        return res;
    }
};

