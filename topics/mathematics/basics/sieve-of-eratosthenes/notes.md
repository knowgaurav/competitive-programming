---
title: Sieve of Eratosthenes & Prime Generation — Teacher's Visual Masterclass
aliases:
- Sieve of Eratosthenes Notes
- Euler's Linear Sieve Notes
- Segmented Sieve Notes
type: support
topic: maths
patterns:
- sieve_of_eratosthenes
- prime_generation
- number_theory
tags:
- dsa/type/support
- dsa/topic/maths
- dsa/pattern/sieve_of_eratosthenes
parent_problem: '[[topics/mathematics/basics/sieve-of-eratosthenes/problem]]'
note_read_min: 15
estimate_basis: Visual sieve matrix elimination, harmonic sum proof, Euler's single-strike linear invariant, and segmented range sliding window
---

# Sieve of Eratosthenes & Prime Generation — Teacher's Visual Masterclass

[Sieve of Eratosthenes](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Bulk Prime Multiples Elimination & Euler's Linear Invariant  
> **Difficulty**: Fundamental (Core Big Tech Building Block)  
> **Key Companies**: Uber, Meta, Google, Amazon, Apple, Microsoft  

---

## 👨‍🏫 A Quick Note From Your Mentor

*Welcome! Picture standing in the legendary Library of Alexandria around 240 BC with the mathematician and astronomer Eratosthenes.*

*If you wanted to find prime numbers, the obvious brute-force way was to inspect every single number one by one, asking: "Does 2 divide you? Does 3 divide you? Does 5 divide you?"*

*Eratosthenes had a brilliant mental breakthrough. He realized: **don't inspect numbers from the bottom up—filter them in bulk from the top down**!*

*Just like a baker shaking flour through a mesh sieve where the coarse pebbles are trapped while pure flour drops through, Eratosthenes wrote numbers on a parchment scroll and poked holes through every multiple of 2, then every multiple of 3, then 5. The numbers left standing were pure primes!*

*Let's break down the grid elimination mechanism, the harmonic series complexity proof, Euler's single-strike linear sieve, and the 1 MB segmented sieve architecture together on our whiteboard below!*

---

## 1. Grid Elimination: The i^2 Starting Secret

![Diagram 1: Grid Elimination Mechanism](assets/diagram1_sieve_grid_elimination.svg)

### 💡 The Alexandria Parchment Grid
Take a look at **Diagram 1**, where numbers from 1 to 30 are arranged in rows of 6:

1. **Number 1**: Crossed out immediately (by definition, 1 is neither prime nor composite).
2. **Prime 2**:
   - 2 is circled as our first prime.
   - We start crossing out multiples at **$2^2 = 4$** ($4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30$).
   - Half of the entire grid vanishes in a single sweep!
3. **Prime 3**:
   - 3 is the next surviving number, so 3 is prime!
   - *Look closely at where we begin*: Should we cross out $3 \times 2 = 6$? **NO!** 6 was already crossed out by 2!
   - The very first unmarked multiple of 3 is **$3^2 = 9$**!
   - Multiples crossed out: $9, 15, 21, 27$. (Notice $12, 18, 24, 30$ were already eliminated by 2).
4. **Prime 5**:
   - 4 was crossed out. Next surviving number is 5 (prime!).
   - Where do we begin?
     - $5 \times 2 = 10$ (struck by 2)
     - $5 \times 3 = 15$ (struck by 3)
     - $5 \times 4 = 20$ (struck by 2)
   - The very first unmarked multiple of 5 is **$5^2 = 25$**!
5. **Stop at $\sqrt{N}$**:
   - The next candidate is $7$. But $7^2 = 49 > 30$.
   - Since $7^2 > 30$, **every composite number $\le 30$ has already been crossed out**!
   - All remaining unmarked numbers ($7, 11, 13, 17, 19, 23, 29$) are guaranteed primes!

```cpp
for (long long i = 2; i * i <= n; ++i) {
    if (isPrime[i]) {
        // ALWAYS start at i * i, stepping by i:
        for (long long j = i * i; j <= n; j += i) {
            isPrime[j] = false;
        }
    }
}
```

---

## 2. Complexity Proof: The Prime Harmonic Series Staircase

![Diagram 2: Harmonic Sum Complexity Proof](assets/diagram2_harmonic_sum_time_proof.svg)

### 📈 Why is the Sieve So Fast?
Take a look at **Diagram 2**. How much work does each prime do?
* Prime 2 crosses out $\frac{N}{2}$ numbers (50% of the array).
* Prime 3 crosses out $\frac{N}{3}$ numbers (33.3% of the array).
* Prime 5 crosses out $\frac{N}{5}$ numbers (20.0% of the array).
* Prime 7 crosses out $\frac{N}{7}$ numbers (14.3% of the array).

The total number of inner loop operations across all primes $p \le N$ is:
$$\text{Total Operations} = N \left( \frac{1}{2} + \frac{1}{3} + \frac{1}{5} + \frac{1}{7} + \frac{1}{11} + \dots \right) = N \sum_{p \le N} \frac{1}{p}$$

### 📜 Euler's Reciprocal Prime Sum (1737)
In 1737, Leonhard Euler proved that the sum of the reciprocals of primes grows at the rate of:
$$\sum_{p \le N} \frac{1}{p} = \ln(\ln N) + \mathcal{O}(1)$$
Multiplying by $N$ gives the legendary time complexity:
$$\mathcal{O}(N \log \log N)$$

* **How slow is $\log \log N$?**
  - For $N = 10^3$: $\ln(\ln 10^3) \approx 1.93$
  - For $N = 10^6$: $\ln(\ln 10^6) \approx 2.62$
  - For $N = 10^9$: $\ln(\ln 10^9) \approx 3.03$
* For any realistic constraint in computer science ($N \le 10^9$), $\log \log N \le 3.5$.
* This means the Sieve executes **at most $\approx 3N$ operations**—running at virtually the speed of a single linear loop!

---

## 3. Euler's Linear Sieve: The Single-Strike Invariant

![Diagram 3: Euler's Linear Sieve Single Strike](assets/diagram3_linear_sieve_euler_single_strike.svg)

### ⚡ The Hidden Flaw in Standard Sieve
Look at **Diagram 3**. In standard Sieve, composite numbers with multiple prime factors are crossed out multiple times:
* $12$: crossed out by $2$ ($2 \times 6$) and by $3$ ($3 \times 4$).
* $30$: crossed out by $2$ ($2 \times 15$), by $3$ ($3 \times 10$), and by $5$ ($5 \times 6$).
These redundant writes waste precious CPU cache bandwidth!

### 🎯 Euler's Single-Strike Solution: Strict $\mathcal{O}(N)$
Euler's Linear Sieve enforces one strict mathematical rule:
> **Single-Strike Invariant**: Every composite number $C$ must be crossed out **EXACTLY ONCE**, by its unique **Smallest Prime Factor (SPF)**!

Look at the inner loop:
```cpp
for (int i = 2; i <= n; ++i) {
    if (spf[i] == 0) {
        spf[i] = i; // i is prime!
        primes.push_back(i);
    }
    for (int p : primes) {
        if (p > spf[i] || (long long)i * p > n) break;
        spf[i * p] = p; // p is guaranteed the SPF of (i * p)!
        if (i % p == 0) break; // <--- THE MAGIC LINE!
    }
}
```

* **Why does `if (i % p == 0) break;` work?**
  Let $i = 6$ (primes list has $\{2, 3, 5\}$):
  1. $p = 2$: marks $6 \times 2 = 12$ with `spf[12] = 2`.
  2. Check: $6 \% 2 == 0$ is TRUE! **We BREAK immediately!**
  3. *Why?* If we didn't break and continued to $p = 3$, we would mark $6 \times 3 = 18$ with `spf = 3`.
     But $18 = 2 \times 9$, so $18$'s smallest prime factor is **2**, not 3!
     Later, when $i = 9$ and $p = 2$, $9 \times 2 = 18$ would be crossed out AGAIN!
  4. By breaking as soon as $p$ divides $i$, we guarantee that **no number is ever crossed out more than once**.
* **Result**: Exactly $(N - 1)$ marking operations. Strict $\mathcal{O}(N)$ linear time!

---

## 4. Segmented Sieve: The 1 MB Range Window

![Diagram 4: Segmented Sieve Range Window](assets/diagram4_segmented_sieve_range_window.svg)

### 🏢 The 1 Terabyte Problem
Suppose Google or Uber asks:
*"Find all prime numbers in the range $[L, R]$ where $L = 10^{12}$ and $R = 10^{12} + 10^6$."*

If you try to allocate a standard sieve array of size $R = 10^{12}$:
$$10^{12} \text{ bytes} = 1,000 \text{ Gigabytes} = \mathbf{1 \text{ Terabyte of RAM!}}$$
Your program will crash with an immediate `OutOfMemoryError`.

### 🪟 The Sliding Window Architecture
Look at **Diagram 4** for a concrete trace on range $[L, R] = [20, 35]$:

1. **Tier 1 (Base Primes up to $\sqrt{R} = \sqrt{35} \approx 5$)**:
   - Small base primes needed: $\{2, 3, 5\}$.
   - *Key Invariant*: Any composite number $\le 35$ must have a prime factor $\le 5$. Therefore, testing multiples of only $2, 3, 5$ is mathematically sufficient to cross out all composites in $[20, 35]$!

2. **Tier 2 (The 16-Cell Window Array $[20 .. 35]$)**:
   - We allocate an array of size $(R - L + 1) = 35 - 20 + 1 = 16$.
   - **Offset Indexing**: cell `idx` represents real number $(L + \text{idx}) = 20 + \text{idx}$.
   - For each base prime $p$, find starting position: $\text{start} = \max(p^2, \lceil L / p \rceil \cdot p)$:
     - **$p = 2$**: starts at $20$ (idx 0), steps by $+2 \to$ strikes $20, 22, 24, 26, 28, 30, 32, 34$.
     - **$p = 3$**: starts at $21$ (idx 1), steps by $+3 \to$ strikes $21, 24, 27, 30, 33$.
     - **$p = 5$**: starts at $25$ (idx 5), steps by $+5 \to$ strikes $25, 30, 35$.
   - **Surviving Primes**:
     - `window[3]` $\to 20 + 3 = \mathbf{23}$ (Prime!)
     - `window[9]` $\to 20 + 9 = \mathbf{29}$ (Prime!)
     - `window[11]` $\to 20 + 11 = \mathbf{31}$ (Prime!)

* **Big Tech Production Scale**: When $R = 10^{12}$ and window size is $10^6$, standard sieve would need 1 Terabyte of RAM and crash. Segmented sieve needs only **1 Megabyte** of RAM and fits entirely inside the CPU's ultra-fast L3 cache!

---

## 5. 30-Second Rapid Revision Flashcard Matrix

![Diagram 5: Sieve Variants Architecture Spectrum](assets/diagram5_sieve_variants_flashcard.svg)

Review this table on mobile before entering your interview:

| # | Sieve Variant | Core Invariant / Mechanism | Time / Memory Footprint |
| :-: | :--- | :--- | :--- |
| **1** | **Standard Sieve** | Inner loop starts at $i^2$; outer loop stops at $\sqrt{N}$ | $\mathcal{O}(N \log \log N)$ time, $\mathcal{O}(N)$ bits RAM |
| **2** | **Odd-Only Sieve** | Skips all evens; index $k$ maps to odd number $(2k + 1)$ | $\mathcal{O}(N \log \log N)$ (2x faster), $\mathcal{O}(N/16)$ bytes RAM |
| **3** | **Euler's Linear Sieve** | `if (i % p == 0) break;` enforces single-strike SPF | strictly $\mathcal{O}(N)$ time, $\mathcal{O}(N)$ integer array |
| **4** | **Segmented Sieve** | Base primes up to $\sqrt{R}$ sieve window $[L, R]$ with offset $(x - L)$ | $\mathcal{O}(\sqrt{R} + (R - L))$ time, $\mathcal{O}(R - L)$ RAM (1 MB) |
| **5** | **Harmonic Bound** | $\sum_{p \le N} \frac{1}{p} \sim \ln(\ln N) \le 3.5$ for $N \le 10^9$ | Proves Sieve is practically linear in hardware caches |

---

## 6. Clean Production C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

namespace SieveMath {

    // 1. Standard Sieve of Eratosthenes: O(N log log N) time, O(N) bits
    vector<bool> standardSieve(int n) {
        if (n < 0) return {};
        vector<bool> isPrime(n + 1, true);
        if (n >= 0) isPrime[0] = false;
        if (n >= 1) isPrime[1] = false;

        for (long long i = 2; i * i <= n; ++i) {
            if (isPrime[i]) {
                for (long long j = i * i; j <= n; j += i) {
                    isPrime[j] = false;
                }
            }
        }
        return isPrime;
    }

    // 2. Euler's Linear Sieve: Strictly O(N) time with SPF generation
    struct LinearSieveResult {
        vector<int> primes;
        vector<int> spf; // Smallest Prime Factor
    };

    LinearSieveResult linearSieve(int n) {
        vector<int> primes;
        vector<int> spf(n + 1, 0);

        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || (long long)i * p > n) break;
                spf[i * p] = p; // p is guaranteed the SPF of (i * p)
                if (i % p == 0) break; // Single-strike invariant!
            }
        }
        return {primes, spf};
    }

    // 3. Segmented Sieve: Range [L, R] up to R = 10^12 using O(R - L) RAM
    vector<long long> segmentedSieve(long long L, long long R) {
        if (L < 1 || R < L) return {};
        long long limit = sqrt(R);
        auto basePrimes = linearSieve(limit).primes;

        vector<bool> isPrimeSegment(R - L + 1, true);
        if (L <= 1) {
            for (long long i = L; i <= min(R, 1LL); ++i) {
                isPrimeSegment[i - L] = false;
            }
        }

        for (long long p : basePrimes) {
            long long start = ((L + p - 1) / p) * p;
            start = max(start, p * p); // Prime cannot strike itself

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
```

---

*Keep this guide bookmarked for your interview revisions! Up next in Maths: Modular Exponentiation & Fast Matrix Exponentiation.*
