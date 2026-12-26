#include <vector>

using namespace std;

class Solution {
public:
    long long matrixSumQueries(int n, vector<vector<int>>& queries) {
        int q = queries.size();
        int prev_cols_count = 0, prev_rows_count = 0;
        vector<bool> seen_rows(n, 0), seen_cols(n, 0);

        long long res = 0;

        // Process queries in reverse chronological order:
        // The last query to touch a row or column dictates its final value.
        for(int i=q-1; i>=0; i--){
            int t = queries[i][0];
            int idx = queries[i][1];
            int val = queries[i][2];
            
            if(t == 0){
                // Row query: skip if already overwritten by a later query
                if(seen_rows[idx]) continue;

                // Contributes to all cells not overwritten by subsequent column queries
                res += ((n-prev_cols_count) * val);
                prev_rows_count += 1;
                seen_rows[idx] = true;
            }else{
                // Column query: skip if already overwritten by a later query
                if(seen_cols[idx]) continue;

                // Contributes to all cells not overwritten by subsequent row queries
                res += ((n-prev_rows_count) * val);
                prev_cols_count += 1;
                seen_cols[idx] = true;
            }
        }

        return res;
    }
};
