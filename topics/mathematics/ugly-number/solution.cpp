/**
 * @file solution.cpp
 * @brief LeetCode 263: Ugly Number (Factorization & State Exploration)
 * 
 * An ugly number is a positive integer whose prime factors are limited to 2, 3, and 5.
 * 
 * Invariants & Mathematical Properties:
 * 1. n <= 0 is strictly non-ugly (ugly numbers are positive integers by definition).
 * 2. 1 is formally defined as an ugly number (no prime factors outside {2, 3, 5}).
 * 3. By the Fundamental Theorem of Arithmetic:
 *    n = 2^a * 3^b * 5^c * k, where gcd(k, 30) == 1.
 *    n is ugly if and only if k == 1.
 */

#include <iostream>
#include <queue>
#include <vector>
#include <cassert>

using namespace std;

// ============================================================================
// USER IMPLEMENTATION (Preserved Exactly as Written)
// Approach: Breadth-First State Search (BFS Queue)
// Logic:
// - Pushes n into a FIFO queue.
// - At each level, pops the current candidate.
// - If curr is 1, 3, or 5, immediately reports true.
// - If divisible by 2, 3, or 5, pushes the reduced quotients (curr/2, curr/3, curr/5).
// - Returns false if the queue is exhausted without reaching 1.
// ============================================================================
class Solution {
public:
    bool isUgly(int n) {
        if(n>0){
            queue<int>q;
            q.push(n);
            while(!q.empty()){
                int count=q.size();
                for(int i{0};i<count;++i){
                    int curr=q.front();
                    if(curr==1||curr==3||curr==5){
                        return true;
                    }
                    q.pop();
                    if(curr%2==0){
                        if((curr/2)==1){
                           return true; 
                        }
                        q.push(curr/2);    
                    }
                    if(curr%3==0){
                        if((curr/3)==1){
                           return true; 
                        }
                        q.push(curr/3);
                        
                    }
                    if(curr%5==0){
                        if((curr/5)==1){
                           return true; 
                        }
                        q.push(curr/5);
                    }
                }
            }
            return false;
        }
        return false;
    }
};

// ============================================================================
// COMPANION BENCHMARK IMPLEMENTATIONS (For Big Tech Interview Review)
// ============================================================================
namespace OptimalApproaches {

    /**
     * @brief Optimal Iterative Factor Division (The Standard FAANG Solution)
     * 
     * Why division order doesn't matter:
     * By the Fundamental Theorem of Arithmetic, prime factorization is unique.
     * Dividing out all factors of 2, then all factors of 3, then all factors of 5
     * is completely deterministic and requires zero branching.
     * 
     * Time Complexity: O(log n) - at most ~31 divisions by 2, ~20 by 3, ~14 by 5.
     * Space Complexity: O(1) auxiliary space.
     */
    class IterativeFactorDivision {
    public:
        bool isUgly(int n) {
            // Guard clause: non-positive integers cannot be ugly numbers
            if (n <= 0) return false;

            // Strip all factors of 2 (can also be written as: while ((n & 1) == 0) n >>= 1;)
            while (n % 2 == 0) {
                n /= 2;
            }

            // Strip all factors of 3
            while (n % 3 == 0) {
                n /= 3;
            }

            // Strip all factors of 5
            while (n % 5 == 0) {
                n /= 5;
            }

            // If only factors of 2, 3, and 5 were present, n must reduce to 1
            return n == 1;
        }
    };

    /**
     * @brief Concise Array Loop Implementation
     * 
     * Time Complexity: O(log n)
     * Space Complexity: O(1)
     */
    class ConciseLoop {
    public:
        bool isUgly(int n) {
            if (n <= 0) return false;
            for (int factor : {2, 3, 5}) {
                while (n % factor == 0) {
                    n /= factor;
                }
            }
            return n == 1;
        }
    };
}

#ifdef LOCAL_TEST
int main() {
    Solution userSol;
    OptimalApproaches::IterativeFactorDivision optSol;

    // Test Case 1: n = 6 -> 2 * 3 (Ugly)
    assert(userSol.isUgly(6) == true);
    assert(optSol.isUgly(6) == true);

    // Test Case 2: n = 1 -> Definitionally Ugly
    assert(userSol.isUgly(1) == true);
    assert(optSol.isUgly(1) == true);

    // Test Case 3: n = 14 -> 2 * 7 (Not Ugly)
    assert(userSol.isUgly(14) == false);
    assert(optSol.isUgly(14) == false);

    // Test Case 4: n = 0 -> Non-positive (Not Ugly)
    assert(userSol.isUgly(0) == false);
    assert(optSol.isUgly(0) == false);

    // Test Case 5: n = -6 -> Non-positive (Not Ugly)
    assert(userSol.isUgly(-6) == false);
    assert(optSol.isUgly(-6) == false);

    cout << "All test cases passed successfully!" << endl;
    return 0;
}
#endif
