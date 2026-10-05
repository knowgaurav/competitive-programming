/**
 * @file solution.cpp
 * @brief Comprehensive, Production-Grade Implementations of GCD & LCM in C++
 * 
 * Topics Covered:
 * 1. Basic Euclidean Algorithm (Modulo-based iterative & recursive)
 * 2. Extended Euclidean Algorithm (Bezout's Identity: a*x + b*y = gcd(a, b))
 * 3. Modular Multiplicative Inverse via Extended GCD
 * 4. Binary GCD (Stein's Algorithm for high-performance / hardware without divider)
 * 5. Safe LCM (Least Common Multiple) with overflow prevention
 * 6. Array / Multi-number GCD
 * 
 * Invariants & Guarantees:
 * - gcd(a, b) == gcd(b, a % b)
 * - gcd(a, 0) == |a|
 * - gcd(a, b) >= 1 for any (a, b) not both zero
 * - lcm(a, b) == (|a| / gcd(a, b)) * |b|
 */

#include <iostream>
#include <numeric>
#include <vector>
#include <tuple>
#include <cassert>
#include <climits>
#include <cmath>

namespace MathUtils {

    /**
     * @brief Standard Iterative Euclidean Algorithm
     * 
     * Time Complexity: O(log(min(a, b))) by Lamé's Theorem
     * Space Complexity: O(1) auxiliary space (no call stack)
     * 
     * Invariant at start of each iteration:
     *   gcd(original_a, original_b) == gcd(a, b)
     */
    long long gcdIterative(long long a, long long b) {
        // Handle negative inputs cleanly: gcd(a, b) = gcd(|a|, |b|)
        a = std::abs(a);
        b = std::abs(b);

        while (b != 0) {
            long long remainder = a % b;
            a = b;
            b = remainder;
        }
        return a;
    }

    /**
     * @brief Standard Recursive Euclidean Algorithm
     * 
     * Time Complexity: O(log(min(a, b)))
     * Space Complexity: O(log(min(a, b))) call stack depth
     */
    long long gcdRecursive(long long a, long long b) {
        a = std::abs(a);
        b = std::abs(b);
        if (b == 0) {
            return a;
        }
        return gcdRecursive(b, a % b);
    }

    /**
     * @brief Extended Euclidean Algorithm
     * 
     * Computes g = gcd(a, b) and finds integer coefficients (x, y) such that:
     *   a * x + b * y = g   (Bézout's identity)
     * 
     * Time Complexity: O(log(min(a, b)))
     * Space Complexity: O(log(min(a, b))) call stack depth
     * 
     * Returns: tuple<g, x, y>
     */
    std::tuple<long long, long long, long long> extendedGcd(long long a, long long b) {
        if (b == 0) {
            // Base case: a * 1 + 0 * 0 = a (when a >= 0)
            if (a < 0) {
                return {-a, -1, 0};
            }
            return {a, 1, 0};
        }

        auto [g, x1, y1] = extendedGcd(b, a % b);

        // From: b * x1 + (a % b) * y1 = g
        // Since (a % b) = a - (a / b) * b:
        // b * x1 + (a - (a / b) * b) * y1 = g
        // a * y1 + b * (x1 - (a / b) * y1) = g
        long long x = y1;
        long long y = x1 - (a / b) * y1;

        return {g, x, y};
    }

    /**
     * @brief Computes Modular Multiplicative Inverse of 'a' modulo 'm'
     * 
     * Finds x such that: (a * x) % m == 1
     * Requires: gcd(a, m) == 1 (coprime)
     * 
     * Returns inverse in range [0, m - 1], or -1 if inverse does not exist.
     */
    long long modInverse(long long a, long long m) {
        auto [g, x, y] = extendedGcd(a, m);
        if (g != 1) {
            // Inverse exists if and only if a and m are coprime
            return -1;
        }
        // Normalize x to range [0, m - 1]
        return (x % m + m) % m;
    }

    /**
     * @brief Binary GCD (Stein's Algorithm)
     * 
     * Replaces expensive division and modulo operations with bitwise arithmetic:
     * - gcd(2u, 2v) = 2 * gcd(u, v)
     * - gcd(2u, v)  = gcd(u, v) when v is odd
     * - gcd(u, v)   = gcd(|u - v|, min(u, v)) when both are odd
     * 
     * Very fast on architectures where division/modulo is 20-40x slower than bit-shifts.
     * 
     * Time Complexity: O(log(max(a, b))) bit operations
     * Space Complexity: O(1)
     */
    unsigned long long binaryGcd(unsigned long long a, unsigned long long b) {
        if (a == 0) return b;
        if (b == 0) return a;

        // Find greatest power of 2 dividing both a and b: k = __builtin_ctzll(a | b)
        int shift = __builtin_ctzll(a | b);

        // Divide a by 2 until odd
        a >>= __builtin_ctzll(a);

        while (b != 0) {
            // Divide b by 2 until odd
            b >>= __builtin_ctzll(b);

            // Now both a and b are odd. Ensure a <= b
            if (a > b) {
                std::swap(a, b);
            }

            // b = b - a (which is even since odd - odd = even)
            b -= a;
        }

        // Restore common factors of 2
        return a << shift;
    }

    /**
     * @brief Safe Least Common Multiple (LCM) with Overflow Protection
     * 
     * Formula: lcm(a, b) = (|a| * |b|) / gcd(a, b)
     * 
     * CRITICAL TRICK: To prevent premature integer overflow:
     * Compute (|a| / gcd(a, b)) * |b| instead of (|a| * |b|) / gcd(a, b)
     */
    long long lcm(long long a, long long b) {
        if (a == 0 || b == 0) return 0;
        a = std::abs(a);
        b = std::abs(b);
        long long g = gcdIterative(a, b);
        return (a / g) * b;
    }

    /**
     * @brief GCD of an entire array / list of numbers
     * 
     * Invariant: gcd(a1, a2, a3, ...) = gcd(a1, gcd(a2, gcd(a3, ...)))
     * Monotonicity: GCD never increases as more numbers are added.
     */
    long long gcdArray(const std::vector<long long>& nums) {
        if (nums.empty()) return 0;
        long long result = std::abs(nums[0]);
        for (size_t i = 1; i < nums.size(); ++i) {
            result = gcdIterative(result, nums[i]);
            if (result == 1) {
                // Early exit optimization: GCD cannot get smaller than 1
                return 1;
            }
        }
        return result;
    }

} // namespace MathUtils

// Verification & Test Suite
int main() {
    using namespace MathUtils;

    // Test 1: Basic GCD
    assert(gcdIterative(48, 18) == 6);
    assert(gcdRecursive(48, 18) == 6);
    assert(binaryGcd(48, 18) == 6);

    // Test 2: Edge Cases (0, identical numbers, primes)
    assert(gcdIterative(0, 5) == 5);
    assert(gcdIterative(5, 0) == 5);
    assert(gcdIterative(7, 7) == 7);
    assert(gcdIterative(13, 17) == 1); // Coprime

    // Test 3: Negative numbers
    assert(gcdIterative(-48, 18) == 6);
    assert(gcdIterative(48, -18) == 6);
    assert(gcdIterative(-48, -18) == 6);

    // Test 4: Extended GCD (Bézout's identity: a*x + b*y = gcd(a, b))
    long long a = 35, b = 15;
    auto [g, x, y] = extendedGcd(a, b);
    assert(g == 5);
    assert(a * x + b * y == g);

    // Test 5: Modular Inverse (3 * x % 11 == 1 => x = 4)
    assert(modInverse(3, 11) == 4);
    assert((3 * 4) % 11 == 1);
    assert(modInverse(6, 9) == -1); // gcd(6, 9) = 3 != 1 => no inverse

    // Test 6: Safe LCM
    assert(lcm(12, 18) == 36);
    assert(lcm(0, 100) == 0);
    // Large numbers that would overflow if multiplied first:
    // a = 1,000,000,000, b = 2,000,000,000 -> a * b = 2 * 10^18 (overflows 32-bit int)
    assert(lcm(1000000000LL, 2000000000LL) == 2000000000LL);

    // Test 7: Array GCD
    std::vector<long long> arr = {24, 60, 36, 120};
    assert(gcdArray(arr) == 12);

    std::cout << "All GCD & LCM unit tests passed successfully!" << std::endl;
    return 0;
}
