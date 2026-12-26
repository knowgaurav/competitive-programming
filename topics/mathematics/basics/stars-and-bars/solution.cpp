/**
 * @file solution.cpp
 * @brief Production-Grade Combinatorics: Stars and Bars & Principle of Inclusion-Exclusion (PIE) in C++
 * 
 * Topics Covered:
 * 1. Theorem 1: Non-negative integer solutions (x_i >= 0) via C(N + K - 1, K - 1)
 * 2. Theorem 2: Strictly positive integer solutions (x_i >= 1) via C(N - 1, K - 1)
 * 3. Variable Shift Method for custom lower bounds (x_i >= L_i)
 * 4. Principle of Inclusion-Exclusion (PIE) for Upper Bound Constraints (0 <= x_i <= U_i)
 * 5. Bitmask PIE solver for arbitrary constraints: e.g., X + Y + Z + W = 100, 0 <= X,Y,Z,W <= 40
 * 
 * Invariants:
 * - Distributing N identical items into K distinct bins creates (K - 1) dividers.
 * - Total slots = (N + K - 1). Choosing (K - 1) divider positions partitions the stars uniquely.
 * - Upper bound violations (x_i >= U_i + 1) are counted using alternating bitmask PIE:
 *   Valid = Total - (>=1 bad) + (>=2 bad) - (>=3 bad) + ...
 */

#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

namespace Combinatorics {

    const int MOD = 1e9 + 7;
    const int MAX = 1000005;

    long long fact[MAX];
    long long invFact[MAX];
    bool initialized = false;

    // Fast modular exponentiation in O(log exp)
    long long power(long long base, long long exp, long long mod = MOD) {
        long long res = 1;
        base %= mod;
        if (base < 0) base += mod;
        while (exp > 0) {
            if (exp & 1) res = (__int128)res * base % mod;
            base = (__int128)base * base % mod;
            exp >>= 1;
        }
        return res;
    }

    // Modular inverse using Fermat's Little Theorem
    long long modInverse(long long n, long long mod = MOD) {
        return power(n, mod - 2, mod);
    }

    // Precompute factorials and inverse factorials in O(MAX)
    void initFactorials() {
        if (initialized) return;
        fact[0] = 1;
        invFact[0] = 1;
        for (int i = 1; i < MAX; ++i) {
            fact[i] = (fact[i - 1] * i) % MOD;
        }
        invFact[MAX - 1] = modInverse(fact[MAX - 1], MOD);
        for (int i = MAX - 2; i >= 1; --i) {
            invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
        }
        initialized = true;
    }

    // Combinations C(n, r) mod 10^9+7 in O(1) time
    long long nCr(long long n, long long r) {
        if (r < 0 || r > n || n < 0) return 0;
        initFactorials();
        return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
    }

    // Small exact combination C(n, r) without modulo for exact integer arithmetic
    long long nCrExact(long long n, long long r) {
        if (r < 0 || r > n || n < 0) return 0;
        if (r == 0 || r == n) return 1;
        if (r > n - r) r = n - r;
        long long res = 1;
        for (long long i = 1; i <= r; ++i) {
            res = res * (n - i + 1) / i;
        }
        return res;
    }

    /**
     * @brief Theorem 1: Non-Negative Integer Solutions
     * Counts solutions to: x_1 + x_2 + ... + x_k = n  where  x_i >= 0
     * Formula: C(n + k - 1, k - 1)
     */
    long long starsAndBarsNonNegative(long long n, long long k) {
        if (n < 0 || k <= 0) return 0;
        return nCrExact(n + k - 1, k - 1);
    }

    /**
     * @brief Theorem 2: Strictly Positive Integer Solutions
     * Counts solutions to: x_1 + x_2 + ... + x_k = n  where  x_i >= 1
     * Formula: C(n - 1, k - 1)
     */
    long long starsAndBarsPositive(long long n, long long k) {
        if (n < k || k <= 0) return 0;
        return nCrExact(n - 1, k - 1);
    }

    /**
     * @brief Variable Shift Method for Custom Lower Bounds
     * Counts solutions to: x_1 + ... + x_k = n where x_i >= L_i
     * Invariant: Define y_i = x_i - L_i >= 0.
     * New equation: y_1 + ... + y_k = n - sum(L_i)
     */
    long long starsAndBarsLowerBounds(long long n, const vector<long long>& lowerBounds) {
        long long k = lowerBounds.size();
        long long sumLower = 0;
        for (long long l : lowerBounds) sumLower += l;

        long long remainingStars = n - sumLower;
        if (remainingStars < 0) return 0; // Not enough stars to meet minimum requirements!
        return starsAndBarsNonNegative(remainingStars, k);
    }

    /**
     * @brief Principle of Inclusion-Exclusion (PIE) with Upper Bounds
     * Counts solutions to: x_1 + ... + x_k = n
     * Subject to: 0 <= x_i <= U_i for each i
     * 
     * Invariant:
     * Condition E_i: variable x_i violates upper bound, meaning x_i >= U_i + 1.
     * Total Valid = |S| - sum(|E_i|) + sum(|E_i ∩ E_j|) - ...
     * We iterate through all 2^k subsets using bitmasks.
     */
    long long solveWithUpperBoundsPIE(long long n, const vector<long long>& upperBounds) {
        int k = upperBounds.size();
        long long validCount = 0;

        int totalMasks = 1 << k; // 2^k subsets
        for (int mask = 0; mask < totalMasks; ++mask) {
            long long requiredDeduction = 0;
            int bitsSet = 0;

            for (int i = 0; i < k; ++i) {
                if (mask & (1 << i)) {
                    // Variable i violates upper bound: x_i >= U_i + 1
                    requiredDeduction += (upperBounds[i] + 1);
                    bitsSet++;
                }
            }

            long long remainingN = n - requiredDeduction;
            if (remainingN < 0) continue; // If required deduction exceeds sum, 0 ways

            long long ways = starsAndBarsNonNegative(remainingN, k);

            // PIE alternating sign: (-1)^bitsSet
            if (bitsSet % 2 == 0) {
                validCount += ways;
            } else {
                validCount -= ways;
            }
        }
        return validCount;
    }

    /**
     * @brief Specific Problem: X + Y + Z + W = 100, 0 <= X, Y, Z, W <= 40
     */
    long long solveSpecificFourVariableProblem() {
        vector<long long> uppers = {40, 40, 40, 40};
        return solveWithUpperBoundsPIE(100, uppers);
    }
}

int main() {
    using namespace Combinatorics;

    // Test 1: Standard Stars and Bars (Non-negative)
    // 7 stars into 3 bins: x1 + x2 + x3 = 7, x_i >= 0
    // C(7 + 3 - 1, 3 - 1) = C(9, 2) = 36
    assert(starsAndBarsNonNegative(7, 3) == 36);

    // Test 2: Strictly Positive (x_i >= 1)
    // 7 stars into 3 bins, each gets at least 1:
    // C(7 - 1, 3 - 1) = C(6, 2) = 15
    assert(starsAndBarsPositive(7, 3) == 15);

    // Test 3: Custom Lower Bounds
    // x1 >= 1, x2 >= 2, x3 >= 0 with sum = 7
    // Remaining = 7 - (1 + 2 + 0) = 4 stars into 3 bins: C(4 + 3 - 1, 2) = C(6, 2) = 15
    assert(starsAndBarsLowerBounds(7, {1, 2, 0}) == 15);

    // Test 4: The User's Problem: X + Y + Z + W = 100, 0 <= X, Y, Z, W <= 40
    // Analytical PIE Breakdown:
    // S0 = C(103, 3) = 176851
    // S1 = 4 * C(62, 3) = 4 * 37820 = 151280
    // S2 = 6 * C(21, 3) = 6 * 1330 = 7980
    // S3 = 4 * C(-20, 3) = 0
    // Total = 176851 - 151280 + 7980 = 33551
    long long ans = solveSpecificFourVariableProblem();
    cout << "Solutions to X + Y + Z + W = 100 with 0 <= X,Y,Z,W <= 40: " << ans << endl;
    assert(ans == 33551);

    cout << "All Combinatorics and Stars & Bars assertions passed!" << endl;
    return 0;
}
