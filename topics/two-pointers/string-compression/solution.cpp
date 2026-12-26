#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    int compress(vector<char>& chars) {
        int N = chars.size();
        int res = 0, i = 0;

        // Traverse the array grouping consecutive identical characters
        while(i < N){
            char curr = chars[i];
            int curr_length = 1;

            // Count the run-length of the current repeating sequence
            while(i+curr_length < N && chars[i + curr_length] == curr){
                curr_length += 1;
            }

            // Write the character at the write head
            chars[res++] = curr;

            // If run-length > 1, write each digit of the count
            if(curr_length > 1){
                string len = to_string(curr_length);

                for(int k=0; k<len.size(); k++){
                    chars[res++] = len[k];
                }
            }

            // Advance the read pointer past the processed run
            i += curr_length;
        }

        return res;
    }
};
