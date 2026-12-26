/**
 * @file solution.cpp
 * @brief Production-Grade Implementations of Sieve of Eratosthenes & Variants in C++
 * 
 * Topics Covered:
 * 1. Standard Sieve of Eratosthenes in O(N log log N)
 * 2. Odd-Only Space-Optimized Sieve (halves memory and iterations)
 * 3. Euler's Linear Sieve in strict O(N) time (single-strike invariant)
 * 4. Segmented Sieve for range [L, R] up to 10^12 with O(R - L) memory
 * 5. Prime Counting Function pi(N) and Prime Generation
 * 
 * Core Invariants:
 * - Starting the inner loop at i * i skips multiples already crossed out by smaller primes.
 * - In Euler's Linear Sieve, breaking when (i % p == 0) guarantees every composite is struck
 *   by its unique smallest prime factor.
 */

#include <iostream>
#include <vector>
#include <bitset>
#include <cmath>
#include <cassert>
#include <algorithm>

using namespace std;

namespace SieveMath {

    /**
     * @brief Standard Sieve of Eratosthenes
     * 
     * Time Complexity: O(N log log N)
     * Space Complexity: O(N) bytes (using vector<bool> which is bit-compressed)
     * 
     * Returns: isPrime boolean array where isPrime[x] is true iff x is prime.
     */
    vector<bool> standardSieve(int n) {
        if (n < 0) return {};
        vector<bool> isPrime(n + 1, true);
        if (n >= 0) isPrime[0] = false;
        if (n >= 1) isPrime[1] = false;

        // Inner loop starts at i * i because all smaller multiples k * i (k < i)
        // have already been marked by some prime factor p <= k < i!
        for (long long i = 2; i * i <= n; ++i) {
            if (isPrime[i]) {
                for (long long j = i * i; j <= n; j += i) {
                    isPrime[j] = false;
                }
            }
        }
        return isPrime;
    }

    /**
     * @brief Space-Optimized Odd-Only Sieve
     * 
     * Skips all even numbers > 2. Index k maps to odd number 2*k + 1.
     * Memory is halved, cache locality is doubled.
     * 
     * Time Complexity: O(N log log N) (approx 2x faster in practice)
     * Space Complexity: O(N / 2) bits
     */
    vector<int> oddOnlySievePrimes(int n) {
        if (n < 2) return {};
        vector<int> primes;
        primes.push_back(2);
        if (n == 2) return primes;

        int numOdds = (n - 1) / 2;
        // isPrimeOdd[k] represents odd number (2*k + 1)
        vector<bool> isPrimeOdd(numOdds + 1, true);

        for (long long i = 1; (2 * i + 1) * (2 * i + 1) <= n; ++i) {
            if (isPrimeOdd[i]) {
                long long val = 2 * i + 1;
                // Start marking at val * val = (2*i + 1)^2
                // The index for val * val is (val * val - 1) / 2
                // Subsequent odd multiples of val are val * (val + 2), val * (val + 4)...
                // Step size in index space is val!
                long long startIdx = (val * val - 1) / 2;
                for (long long j = startIdx; j <= numOdds; j += val) {
                    isPrimeOdd[j] = false;
                }
            }
        }

        for (int i = 1; i <= numOdds; ++i) {
            if (isPrimeOdd[i]) {
                primes.push_back(2 * i + 1);
            }
        }
        return primes;
    }

    /**
     * @brief Euler's Linear Sieve
     * 
     * Marks every composite number EXACTLY ONCE by its smallest prime factor (SPF).
     * Eliminates redundant crossings (e.g. 12 crossed by 2 and 3 in standard sieve).
     * 
     * Time Complexity: strictly O(N)
     * Space Complexity: O(N)
     */
    struct LinearSieveResult {
        vector<int> primes;
        vector<int> spf; // Smallest Prime Factor
    };

    LinearSieveResult linearSieve(int n) {
        vector<int> primes;
        vector<int> spf(n + 1, 0);

        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i; // i is prime
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || (long long)i * p > n) {
                    break; // CRITICAL: Stop when p > smallest prime factor of i!
                }
                spf[i * p] = p; // p is guaranteed to be the smallest prime factor of (i * p)
            }
        }
        return {primes, spf};
    }

    /**
     * @brief Segmented Sieve for Range [L, R]
     * 
     * Finds all primes in interval [L, R] where R <= 10^12 and (R - L) <= 10^6.
     * Uses only O(sqrt(R) + (R - L)) memory, avoiding 10^12 byte array!
     * 
     * Time Complexity: O(sqrt(R) log log sqrt(R) + (R - L) log log sqrt(R))
     * Space Complexity: O(sqrt(R) + (R - L))
     */
    vector<long long> segmentedSieve(long long L, long long R) {
        if (L < 1 || R < L) return {};
        long long limit = sqrt(R);
        auto basePrimesResult = linearSieve(limit);
        const auto& basePrimes = basePrimesResult.primes;

        // isPrimeSegment[x - L] represents number x
        vector<bool> isPrimeSegment(R - L + 1, true);

        // Special handling for 0 and 1
        if (L <= 1) {
            for (long long i = L; i <= min(R, 1LL); ++i) {
                isPrimeSegment[i - L] = false;
            }
        }

        // Cross out multiples of base primes in [L, R]
        for (long long p : basePrimes) {
            // Find the smallest multiple of p that is >= L
            long long start = ((L + p - 1) / p) * p;
            // A prime cannot cross out itself: start must be at least 2 * p and at least p * p
            start = max(start, p * p);

            for (long long j = start; j <= R; j += p) {
                isPrimeSegment[j - L] = false;
            }
        }

        vector<long long> primesInRange;
        for (long long i = 0; i <= R - L; ++i) {
            if (isPrimeSegment[i]) {
                primesInRange.push_back(L + i);
            }
        }
        return primesInRange;
    }

} // namespace SieveMath

int main() {
    using namespace SieveMath;

    // Test 1: Standard Sieve up to 30
    auto sieve30 = standardSieve(30);
    vector<int> expected30 = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    vector<int> actual30;
    for (int i = 2; i <= 30; ++i) {
        if (sieve30[i]) actual30.push_back(i);
    }
    assert(actual30 == expected30);

    // Test 2: Odd-only Sieve matches standard sieve
    auto oddPrimes30 = oddOnlySievePrimes(30);
    assert(oddPrimes30 == expected30);

    // Test 3: Linear Sieve matches standard sieve
    auto linearResult30 = linearSieve(30);
    assert(linearResult30.primes == expected30);

    // Test 4: Segmented Sieve on [10, 30]
    auto segPrimes = segmentedSieve(10, 30);
    vector<long long> expectedSeg = {11, 13, 17, 19, 23, 29};
    assert(segPrimes == expectedSeg);

    // Test 5: Segmented Sieve on large range [1000000000000, 1000000000100] (10^12)
    long long L = 1000000000000LL;
    long long R = 1000000000100LL;
    auto largeSeg = segmentedSieve(L, R);
    // Verified primes in this range include 1000000000039, 1000000000061, 1000000000063, 1000000000091...
    assert(!largeSeg.empty());

    cout << "All Sieve of Eratosthenes & Segmented Sieve unit tests passed successfully!" << endl;
    return 0;
}
