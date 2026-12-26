/**
 * @file solution.cpp
 * @brief Production-Grade Prime Factorization in C++
 * 
 * Topics Covered:
 * 1. Standard Trial Division in O(sqrt(N))
 * 2. 6k +- 1 Wheel Factorization (skips 66.7% of composite checks)
 * 3. O(log N) Query Factorization using Precomputed SPF (Smallest Prime Factor)
 * 4. Number of Divisors tau(N) and Sum of Divisors sigma(N)
 * 5. All Divisors Generation from Prime Factors
 * 
 * Core Invariant:
 * - A composite number N cannot have more than ONE prime factor > sqrt(N).
 * - Stripping prime factors sequentially guarantees we never divide by a composite number.
 */

#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <cassert>
#include <algorithm>

using namespace std;

namespace PrimeMath {

    /**
     * @brief Standard Trial Division Prime Factorization
     * 
     * Time Complexity: O(sqrt(N))
     * Space Complexity: O(1) auxiliary space (excluding output vector)
     * 
     * Returns: vector of pairs {prime, exponent} sorted in ascending order.
     */
    vector<pair<long long, int>> factorizeTrialDivision(long long n) {
        vector<pair<long long, int>> factors;
        if (n <= 1) return factors;

        // Extract powers of 2 first
        if (n % 2 == 0) {
            int count = 0;
            while (n % 2 == 0) {
                count++;
                n /= 2;
            }
            factors.push_back({2, count});
        }

        // Test odd candidates up to sqrt(N)
        // Note: write i * i <= n with 64-bit to prevent 32-bit integer overflow!
        for (long long d = 3; d * d <= n; d += 2) {
            if (n % d == 0) {
                int count = 0;
                while (n % d == 0) {
                    count++;
                    n /= d;
                }
                factors.push_back({d, count});
            }
        }

        // If n > 1 here, the remaining n MUST be prime!
        // Proof: n cannot have two prime factors > sqrt(original_N).
        if (n > 1) {
            factors.push_back({n, 1});
        }

        return factors;
    }

    /**
     * @brief 6k +- 1 Wheel Factorization
     * 
     * Skips multiples of 2 and 3, testing only candidates of the form 6k - 1 and 6k + 1.
     * Cuts the number of modulo operations by 66.7% compared to naive trial division.
     * 
     * Time Complexity: O(sqrt(N)) with 1/3 operation constant factor
     * Space Complexity: O(1)
     */
    vector<pair<long long, int>> factorizeWheel(long long n) {
        vector<pair<long long, int>> factors;
        if (n <= 1) return factors;

        // Handle factor 2
        if (n % 2 == 0) {
            int count = 0;
            while (n % 2 == 0) {
                count++;
                n /= 2;
            }
            factors.push_back({2, count});
        }

        // Handle factor 3
        if (n % 3 == 0) {
            int count = 0;
            while (n % 3 == 0) {
                count++;
                n /= 3;
            }
            factors.push_back({3, count});
        }

        // All remaining primes must be of the form 6k - 1 or 6k + 1 (d and d + 2)
        for (long long d = 5; d * d <= n; d += 6) {
            if (n % d == 0) {
                int count = 0;
                while (n % d == 0) {
                    count++;
                    n /= d;
                }
                factors.push_back({d, count});
            }
            long long d2 = d + 2;
            if (d2 * d2 <= n && n % d2 == 0) {
                int count = 0;
                while (n % d2 == 0) {
                    count++;
                    n /= d2;
                }
                factors.push_back({d2, count});
            }
        }

        // Remaining prime factor > sqrt(N)
        if (n > 1) {
            factors.push_back({n, 1});
        }

        return factors;
    }

    /**
     * @brief Smallest Prime Factor (SPF) Sieve for O(log N) Online Queries
     * 
     * Precomputation: O(MAX_N log log MAX_N) time, O(MAX_N) space
     * Each Query factorizeSPF(X): strictly O(log X) time!
     */
    class SPFSieve {
    private:
        int maxVal;
        vector<int> spf;

    public:
        SPFSieve(int maxVal) : maxVal(maxVal), spf(maxVal + 1) {
            for (int i = 0; i <= maxVal; ++i) {
                spf[i] = i;
            }
            // Even numbers SPF is 2
            for (int i = 2; i <= maxVal; i += 2) {
                spf[i] = 2;
            }
            // Sieve for odd numbers
            for (int i = 3; i * i <= maxVal; i += 2) {
                if (spf[i] == i) { // i is prime
                    for (int j = i * i; j <= maxVal; j += i * 2) {
                        if (spf[j] == j) {
                            spf[j] = i;
                        }
                    }
                }
            }
        }

        /**
         * @brief Query prime factorization in O(log N)
         */
        vector<pair<int, int>> factorize(int n) const {
            vector<pair<int, int>> factors;
            if (n <= 1 || n > maxVal) return factors;

            while (n > 1) {
                int p = spf[n];
                int count = 0;
                while (n % p == 0) {
                    count++;
                    n /= p;
                }
                factors.push_back({p, count});
            }
            return factors;
        }

        int getSPF(int n) const {
            if (n <= 0 || n > maxVal) return -1;
            return spf[n];
        }
    };

    /**
     * @brief Count Total Number of Divisors: tau(N) = prod(e_i + 1)
     */
    long long countDivisors(long long n) {
        auto factors = factorizeWheel(n);
        long long count = 1;
        for (const auto& [prime, exp] : factors) {
            count *= (exp + 1);
        }
        return count;
    }

    /**
     * @brief Sum of All Divisors: sigma(N) = prod (p^(e+1) - 1) / (p - 1)
     */
    long long sumOfDivisors(long long n) {
        auto factors = factorizeWheel(n);
        long long totalSum = 1;
        for (const auto& [prime, exp] : factors) {
            long long term = 1;
            long long curPower = 1;
            for (int i = 1; i <= exp; ++i) {
                curPower *= prime;
                term += curPower;
            }
            totalSum *= term;
        }
        return totalSum;
    }

    /**
     * @brief Generate All Divisors in Sorted Order using Backtracking
     */
    vector<long long> getAllDivisors(long long n) {
        auto factors = factorizeWheel(n);
        vector<long long> divisors = {1};

        for (const auto& [prime, exp] : factors) {
            int currentSize = divisors.size();
            long long pPower = 1;
            for (int e = 1; e <= exp; ++e) {
                pPower *= prime;
                for (int i = 0; i < currentSize; ++i) {
                    divisors.push_back(divisors[i] * pPower);
                }
            }
        }

        sort(divisors.begin(), divisors.end());
        return divisors;
    }

} // namespace PrimeMath

int main() {
    using namespace PrimeMath;

    // Test 1: Standard factorization of 360 = 2^3 * 3^2 * 5^1
    auto f1 = factorizeTrialDivision(360);
    assert(f1.size() == 3);
    assert(f1[0] == make_pair(2LL, 3));
    assert(f1[1] == make_pair(3LL, 2));
    assert(f1[2] == make_pair(5LL, 1));

    // Test 2: Wheel factorization matches trial division
    auto f2 = factorizeWheel(360);
    assert(f1 == f2);

    // Test 3: Number with one large prime factor > sqrt(N)
    // 34 = 2 * 17. sqrt(34) ~= 5.83. 17 > sqrt(34).
    auto f3 = factorizeWheel(34);
    assert(f3.size() == 2);
    assert(f3[0] == make_pair(2LL, 1));
    assert(f3[1] == make_pair(17LL, 1));

    // Test 4: Divisors count and sum for 360
    // tau(360) = (3+1) * (2+1) * (1+1) = 4 * 3 * 2 = 24
    assert(countDivisors(360) == 24);
    auto allDivs = getAllDivisors(360);
    assert(allDivs.size() == 24);

    // Test 5: O(log N) SPF Sieve
    SPFSieve sieve(100000);
    auto fSieve = sieve.factorize(360);
    assert(fSieve.size() == 3);
    assert(fSieve[0] == make_pair(2, 3));
    assert(fSieve[1] == make_pair(3, 2));
    assert(fSieve[2] == make_pair(5, 1));

    cout << "All Prime Factorization unit tests passed successfully!" << endl;
    return 0;
}
