#include <iostream>

using namespace std;

class Solution {
public:
    // Minimum operations to reduce n to 0 by adding or subtracting powers of 2 (2^i).
    // Greedy Strategy (Canonical Non-Adjacent Form / Booth's Principle):
    // 1. Locate the lowest set bit at index 'right_set_bit'.
    // 2. Examine the adjacent bit immediately to its left: 'next_left' = right_set_bit + 1.
    // 3. If 'next_left' is also set (>= 2 consecutive 1s: ...011...1):
    //    Adding (1 << right_set_bit) triggers a carry ripple, collapsing the entire cluster of 1s
    //    into a single 1 at a higher bit position. This reduces multiple subtractions to 1 add + 1 subtract.
    // 4. If 'next_left' is not set (isolated 1: ...01):
    //    Subtracting (1 << right_set_bit) directly wipes out this isolated bit without creating carries.
    int minOperations(int n) {
        int res = 0;

        while(n > 0){
            int right_set_bit = 0;

            // Find lowest set bit position
            while(((1<<right_set_bit) & n) == 0){
                right_set_bit += 1;
            }

            int next_left = right_set_bit + 1;

            if((1<<next_left) & n){
                // left bit is set then add and merge all consecutive ones
                n += (1 << right_set_bit);
            }else{
                n -= (1 << right_set_bit);
            }

            res += 1;
        }

        return res;
    }
};

