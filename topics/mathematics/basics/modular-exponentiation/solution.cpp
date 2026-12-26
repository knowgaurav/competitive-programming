/**
 * @file solution.cpp
 * @brief Production-Grade Implementations of Modular Exponentiation & Matrix Exponentiation in C++
 * 
 * Topics Covered:
 * 1. Iterative Binary Exponentiation in O(log B) time and O(1) space
 * 2. Recursive Binary Exponentiation (Divide and Conquer)
 * 3. Safe Modular Multiplication with 64-bit Overflow Prevention (__int128 & Binary Additive Multiply)
 * 4. Modular Multiplicative Inverse via Fermat's Little Theorem (handling negative exponents)
 * 5. Matrix Exponentiation in O(D^3 log N) for linear recurrences (Fibonacci in O(log N))
 * 
 * Core Invariants:
 * - (a * b) % m == ((a % m) * (b % m)) % m prevents overflow at each squaring step.
 * - Testing the least significant bit (b & 1) determines whether current base power contributes to the accumulator.
 * - Right bit-shift (b >>= 1) and base squaring (base = (base * base) % m) halves exponent in O(log B) steps.
 */

#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

namespace ModuloMath {

    /**
     * @brief Iterative Binary Exponentiation: Computes (base^exp) % mod
     * 
     * Time Complexity: O(log exp)
     * Space Complexity: O(1) auxiliary
     */
    long long power(long long base, long long exp, long long mod) {
        if (mod == 1) return 0;
        long long result = 1;
        base %= mod;
        if (base < 0) base += mod;

        while (exp > 0) {
            // If the lowest bit of exp is 1, multiply current base into result
            if (exp & 1) {
                result = (__int128)result * base % mod;
            }
            // Square the base for the next higher bit position
            base = (__int128)base * base % mod;
            // Shift exponent right by 1 bit (divide by 2)
            exp >>= 1;
        }
        return result;
    }

    /**
     * @brief Recursive Binary Exponentiation: Divide and Conquer
     * 
     * Time Complexity: O(log exp)
     * Space Complexity: O(log exp) stack frames
     */
    long long powerRecursive(long long base, long long exp, long long mod) {
        if (mod == 1) return 0;
        if (exp == 0) return 1;

        base %= mod;
        if (base < 0) base += mod;

        long long half = powerRecursive(base, exp / 2, mod);
        long long halfSquared = (__int128)half * half % mod;

        if (exp % 2 != 0) {
            return (__int128)halfSquared * base % mod;
        }
        return halfSquared;
    }

    /**
     * @brief Safe 64-bit Modular Multiplication without __int128
     * 
     * Computes (a * b) % mod in O(log b) using Russian Peasant binary addition.
     * Prevents 64-bit integer overflow when mod > 2^31 - 1 and __int128 is unavailable.
     */
    long long safeMultiplyMod(long long a, long long b, long long mod) {
        long long result = 0;
        a %= mod;
        if (a < 0) a += mod;

        while (b > 0) {
            if (b & 1) {
                result = (result + a) % mod;
            }
            a = (a + a) % mod;
            b >>= 1;
        }
        return result;
    }

    /**
     * @brief Modular Multiplicative Inverse using Fermat's Little Theorem
     * 
     * Invariant: a^(p-1) == 1 (mod p) for prime p and gcd(a, p) == 1.
     * Therefore: a^(p-2) == a^(-1) (mod p).
     */
    long long modInverse(long long a, long long primeMod) {
        return power(a, primeMod - 2, primeMod);
    }

    /**
     * @brief Power with Negative Exponent support: computes (base^exp) % primeMod
     */
    long long powerWithNegative(long long base, long long exp, long long primeMod) {
        if (exp < 0) {
            long long invBase = modInverse(base, primeMod);
            return power(invBase, -exp, primeMod);
        }
        return power(base, exp, primeMod);
    }

    /**
     * @brief 2x2 Matrix Multiplication for Matrix Exponentiation
     */
    struct Matrix2x2 {
        long long mat[2][2];

        Matrix2x2() {
            mat[0][0] = 0; mat[0][1] = 0;
            mat[1][0] = 0; mat[1][1] = 0;
        }

        static Matrix2x2 identity() {
            Matrix2x2 id;
            id.mat[0][0] = 1; id.mat[0][1] = 0;
            id.mat[1][0] = 0; id.mat[1][1] = 1;
            return id;
        }

        Matrix2x2 multiply(const Matrix2x2& other, long long mod) const {
            Matrix2x2 res;
            for (int r = 0; r < 2; ++r) {
                for (int c = 0; c < 2; ++c) {
                    for (int k = 0; k < 2; ++k) {
                        res.mat[r][c] = (res.mat[r][c] + (__int128)mat[r][k] * other.mat[k][c]) % mod;
                    }
                }
            }
            return res;
        }
    };

    /**
     * @brief Matrix Exponentiation: computes (M^exp) % mod in O(2^3 * log exp)
     */
    Matrix2x2 matrixPower(Matrix2x2 base, long long exp, long long mod) {
        Matrix2x2 result = Matrix2x2::identity();
        while (exp > 0) {
            if (exp & 1) {
                result = result.multiply(base, mod);
            }
            base = base.multiply(base, mod);
            exp >>= 1;
        }
        return result;
    }

    /**
     * @brief Computes N-th Fibonacci Number in O(log N) using Matrix Exponentiation
     * 
     * Invariant:
     * [ F(n+1)  F(n)   ] = [ 1  1 ]^n
     * [ F(n)    F(n-1) ]   [ 1  0 ]
     */
    long long getFibonacci(long long n, long long mod) {
        if (n == 0) return 0;
        if (n == 1) return 1 % mod;

        Matrix2x2 transition;
        transition.mat[0][0] = 1; transition.mat[0][1] = 1;
        transition.mat[1][0] = 1; transition.mat[1][1] = 0;

        Matrix2x2 powerMat = matrixPower(transition, n - 1, mod);
        return powerMat.mat[0][0] % mod; // F(n)
    }
}

int main() {
    using namespace ModuloMath;

    // Test 1: Standard Binary Exponentiation: 3^13 % 1000
    // 3^13 = 1,594,323 % 1000 = 323
    assert(power(3, 13, 1000) == 323);
    assert(powerRecursive(3, 13, 1000) == 323);

    // Test 2: Large Exponents: 2^1000000000 % 1000000007
    long long pLarge = power(2, 1000000000, 1000000007);
    assert(pLarge >= 0 && pLarge < 1000000007);

    // Test 3: Safe Multiplication for 64-bit bounds
    long long a = 1000000000000LL;
    long long b = 2000000000000LL;
    long long m = 1000000000000037LL;
    assert(safeMultiplyMod(a, b, m) == (long long)((__int128)a * b % m));

    // Test 4: Modular Inverse via Fermat's Little Theorem
    // Inverse of 3 mod 7 is 5 because (3 * 5) % 7 = 15 % 7 = 1
    assert(modInverse(3, 7) == 5);
    // Negative exponent: 3^(-1) % 7 == 5
    assert(powerWithNegative(3, -1, 7) == 5);

    // Test 5: O(log N) Fibonacci via Matrix Exponentiation
    // F(0)=0, F(1)=1, F(2)=1, F(3)=2, F(4)=3, F(5)=5, F(6)=8, F(10)=55
    assert(getFibonacci(0, 1000000007) == 0);
    assert(getFibonacci(1, 1000000007) == 1);
    assert(getFibonacci(2, 1000000007) == 1);
    assert(getFibonacci(5, 1000000007) == 5);
    assert(getFibonacci(10, 1000000007) == 55);

    cout << "All Modular Exponentiation tests passed successfully!" << endl;
    return 0;
}
