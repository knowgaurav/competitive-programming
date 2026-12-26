---
title: Prime Factorization & Divisors — Teacher's Visual Masterclass
aliases:
- Prime Factorization Notes
- Trial Division Sqrt Boundary
- Wheel Factorization 6k+-1
- SPF Sieve Factorization
type: support
topic: maths
patterns:
- trial_division
- prime_factorization
- number_theory
tags:
- dsa/type/support
- dsa/topic/maths
- dsa/pattern/prime_factorization
parent_problem: '[[topics/mathematics/basics/prime-factorization/problem]]'
note_read_min: 15
estimate_basis: Visual Sqrt(N) boundary, complementary factor pairs, 6k+-1 wheel clock, SPF sieve linked pointer hops, and divisor combinatorics
---

# Prime Factorization & Divisors — Teacher's Visual Masterclass

[Prime Factorization](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Complementary Factor Pairs, Sqrt(N) Boundary & SPF Pointer Hops  
> **Difficulty**: Fundamental (Core Big Tech Building Block)  
> **Key Companies**: Uber, Meta, Google, Amazon, Apple, Microsoft  

---

## 👨‍🏫 A Quick Note From Your Mentor

*Welcome! Have you ever thought of integers as chemical molecules?*

*In chemistry, every molecule in the physical universe is made of fundamental chemical elements—hydrogen, oxygen, carbon. Water is $H_2O$. Table salt is $NaCl$.*

*In mathematics, the **Fundamental Theorem of Arithmetic** tells us the exact same thing: **every single integer $N \ge 2$ is uniquely built from prime "atoms"**!*
$$360 = 2^3 \times 3^2 \times 5^1$$

*Once you know the prime recipe of a number, you instantly hold the keys to all its divisors, its modular powers, and its cryptographic secrets. But how do we find these prime atoms without wasting millions of CPU cycles?*

*Let's walk through the $\sqrt{N}$ reflection boundary, the composite protection shield, the $6k \pm 1$ wheel clock, and the blazing-fast Smallest Prime Factor (SPF) sieve together on our whiteboard below!*

---

## 1. The Sqrt(N) Reflection Boundary & The One Giant Factor

![Diagram 1: Sqrt(N) Reflection Boundary](assets/diagram1_trial_division_sqrt_boundary.svg)

### 💡 The Mirror Analogy
Take a look at **Diagram 1**. When someone asks you to find the factors of $36$, notice how they always arrive in **complementary pairs** $(d, 36/d)$:
* $1 \times 36 = 36$
* $2 \times 18 = 36$
* $3 \times 12 = 36$
* $4 \times 9 = 36$
* **$6 \times 6 = 36$ $\longleftarrow$ The Mirror Line ($\sqrt{36} = 6$)**
* $9 \times 4 = 36$ (Already found!)
* $12 \times 3 = 36$ (Already found!)
* $18 \times 2 = 36$ (Already found!)
* $36 \times 1 = 36$ (Already found!)

Notice what happens at $6 = \sqrt{36}$! The number $6$ acts like a **two-way mirror**.
If you search up to $6$, you have already discovered the smaller partner of every single factor pair! Searching past $6$ is 100% wasted work because every factor you find on the right ($9, 12, 18, 36$) has its smaller twin ($4, 3, 2, 1$) on the left!

### 🔍 The 30-Second Proof by Contradiction
*Why is this guaranteed for EVERY composite number?*
1. Suppose $N$ is composite, meaning $N = a \times b$ where $a, b > 1$.
2. Assume for contradiction that **both** $a > \sqrt{N}$ and $b > \sqrt{N}$.
3. Multiply them together:
   $$a \times b > \sqrt{N} \times \sqrt{N} = N$$
4. But $a \times b = N$! We get $N > N$, a logical impossibility!
5. Therefore, our assumption was false: **at least one factor must be $\le \sqrt{N}$**! $\blacksquare$

### 🌟 The "One Giant Factor" Rule
This leads to one of the most powerful tricks in competitive programming and interview coding:
> **Theorem**: An integer $N$ can have **at most one** prime factor strictly greater than $\sqrt{N}$.

*Why?* If $N$ had two prime factors $p_1, p_2 > \sqrt{N}$, their product $p_1 \times p_2 > \sqrt{N} \times \sqrt{N} = N$, which would exceed $N$!
* **The Coding Consequence**: We only need to run our loop up to $\sqrt{N}$! If after extracting all prime factors $\le \sqrt{N}$, the remaining number $n$ is still $> 1$, then that remaining $n$ **MUST be prime**!
* *Example*: Take $N = 34 = 2 \times 17$. Here $\sqrt{34} \approx 5.83$. Our loop tests $d = 2, 3, 5$. We divide by 2, leaving $n = 17$. The loop finishes without ever checking 17! We simply check `if (n > 1) factors.push_back({17, 1});` and we capture the giant factor in $\mathcal{O}(1)$!

---

## 2. The Shrinking State Ladder & The Composite Shield

![Diagram 2: Division and Shrink Ladder](assets/diagram2_division_and_shrink_ladder.svg)

### 🪜 Tracing $N = 360$ Step by Step
Look at **Diagram 2**. How does trial division safely strip factors?

1. **Stage 1 (Strip all 2s)**:
   $360 \to 180 \to 90 \to 45$.
   We record factor $\{2, \text{exp: } 3\}$.
   *Key State Change*: The remaining number is **45**, which is strictly **ODD**!
2. **Stage 2 (Strip all 3s)**:
   $45 \to 15 \to 5$.
   We record factor $\{3, \text{exp: } 2\}$.
   *Key State Change*: The remaining number is **5**, which is no longer divisible by 3.
3. **Stage 3 (Test $d = 5$)**:
   $5 / 5 = 1$. Remainder = 0.
   We record factor $\{5, \text{exp: } 1\}$.
   $n$ has reached 1, so the factorization is completely done!
   $$360 = 2^3 \times 3^2 \times 5^1$$

### 🛡️ Why Does Trial Division NEVER Add Composite Numbers?
In an interview, you will almost certainly be asked:
*"Your loop tests $d = 3, 5, 7, 9, 11, 13, 15\dots$ Why doesn't it accidentally add $9$ or $15$ as prime factors?"*

Here is the mentor answer:
* Any composite number like $9$ is composed of smaller primes ($9 = 3 \times 3$).
* Because our while-loop at $d = 3$ **exhaustively extracted every single factor of 3**, by the time $d$ reaches 9, $N$ contains **zero factors of 3 left**!
* A number that is not divisible by 3 cannot possibly be divisible by 9!
* Therefore, every divisor that divides $N$ during the loop is **guaranteed to be prime**, with zero need for an expensive `isPrime()` function!

---

## 3. The 6k ± 1 Wheel Clock: Skipping 66.7% of Numbers

![Diagram 3: 6k +- 1 Wheel Clock](assets/diagram3_wheel_factorization_6k_plus_minus_1.svg)

### 🕒 The Wheel Modulo Clock
Standard trial division checks all odd numbers ($d += 2$), skipping 50% of integers (all evens). Can we do better?

Look at **Diagram 3**. Let's examine all integers modulo 6:
* $6k + 0$: Divisible by 2 and 3 $\longrightarrow$ **Composite** (Skip!)
* **$6k + 1$**: Not divisible by 2 or 3 $\longrightarrow$ **Prime Candidate!**
* $6k + 2$: Even ($2(3k+1)$) $\longrightarrow$ **Composite** (Skip!)
* $6k + 3$: Multiple of 3 ($3(2k+1)$) $\longrightarrow$ **Composite** (Skip!)
* $6k + 4$: Even ($2(3k+2)$) $\longrightarrow$ **Composite** (Skip!)
* **$6k + 5 \equiv 6k - 1$**: Not divisible by 2 or 3 $\longrightarrow$ **Prime Candidate!**

Out of every 6 consecutive integers, **only 2 can possibly be prime**: $6k - 1$ and $6k + 1$!
By handling 2 and 3 upfront and then incrementing $d += 6$ to test $d$ and $d + 2$, we skip **4 out of every 6 numbers—a 66.7% reduction in CPU operations**!

```cpp
// 1. Strip 2 and 3
while (n % 2 == 0) { ... n /= 2; }
while (n % 3 == 0) { ... n /= 3; }

// 2. Step by 6: test 6k - 1 and 6k + 1
for (long long d = 5; d * d <= n; d += 6) {
    while (n % d == 0) { ... n /= d; }      // 6k - 1
    while (n % (d + 2) == 0) { ... n /= (d + 2); } // 6k + 1
}
if (n > 1) factors.push_back({n, 1});
```

---

## 4. The SPF Sieve: O(log N) Query Factorization

![Diagram 4: SPF Sieve Factorization](assets/diagram4_spf_sieve_log_n_factorization.svg)

### ⚡ The Problem with $Q = 100,000$ Queries
If a problem gives you a single number $N = 10^9$, $\mathcal{O}(\sqrt{N}) \approx 31,622$ operations is instant.
But what if the problem gives you **$100,000$ numbers** up to $10^6$ to factorize?
$$\text{Naive Trial Division: } 10^5 \times \sqrt{10^6} = 10^5 \times 1,000 = 10^8 \text{ operations} \longrightarrow \text{\textbf{TLE!}}$$

### 🎯 The SPF (Smallest Prime Factor) Pointer Hop
Take a look at **Diagram 4**.
During precomputation, we build an array `spf[x]` where each cell holds the **smallest prime factor that divides $x$**:
* `spf[84] = 2`
* `spf[42] = 2`
* `spf[21] = 3`
* `spf[7]  = 7`

Now watch how factorizing $84$ becomes a lightning-fast chain of pointer hops:
1. Look up `p = spf[84] = 2`. Record factor 2. Update $n = 84 / 2 = 42$.
2. Look up `p = spf[42] = 2`. Record factor 2. Update $n = 42 / 2 = 21$.
3. Look up `p = spf[21] = 3`. Record factor 3. Update $n = 21 / 3 = 7$.
4. Look up `p = spf[7]  = 7`. Record factor 7. Update $n = 7 / 7 = 1$ (Finished!).

Each division step cuts $n$ by at least 2. Therefore, any number $N$ is completely factorized in **at most $\log_2(N)$ steps**!
For $N \le 10^6$, $\log_2(10^6) \approx 20$ operations.
$$100,000 \text{ queries} \times 20 \text{ ops} \approx 2 \times 10^6 \text{ ops } (\approx \textbf{10 ms})!$$

---

## 5. Divisor Combinatorics: Count & Sum Formulas

![Diagram 5: Divisor Formulas & Flashcard](assets/diagram5_factor_count_and_sum_flashcard.svg)

Once you have the prime factorization $N = p_1^{e_1} \cdot p_2^{e_2} \cdots p_k^{e_k}$, you can answer two classic Big Tech interview questions in $\mathcal{O}(1)$ time:

### 1. Total Number of Divisors: $\tau(N) = \prod (e_i + 1)$
* **Combinatorial Intuition**: To construct any divisor $d$ of $N$, you must pick what power of each prime factor to include:
  - For prime $p_1$: you can choose $p_1^0, p_1^1, p_1^2, \dots, p_1^{e_1}$ $\longrightarrow (e_1 + 1)$ independent choices!
  - For prime $p_2$: you have $(e_2 + 1)$ independent choices.
* By the Multiplication Rule of Combinatorics:
  $$\tau(N) = (e_1 + 1) \cdot (e_2 + 1) \cdots (e_k + 1)$$
* *Example for $360 = 2^3 \times 3^2 \times 5^1$*:
  $$\tau(360) = (3 + 1) \times (2 + 1) \times (1 + 1) = 4 \times 3 \times 2 = 24 \text{ divisors!}$$

### 2. Sum of All Divisors: $\sigma(N)$
* By expanding the algebraic product using the distributive law:
  $$\sigma(N) = (1 + p_1 + \dots + p_1^{e_1}) \cdot (1 + p_2 + \dots + p_2^{e_2}) \cdots$$
* Using the geometric series sum formula $1 + p + \dots + p^e = \frac{p^{e+1}-1}{p-1}$:
  $$\sigma(N) = \prod_{i=1}^{k} \frac{p_i^{e_i+1} - 1}{p_i - 1}$$
* *Example for $360$*:
  $$\sigma(360) = (1+2+4+8) \times (1+3+9) \times (1+5) = 15 \times 13 \times 6 = 1170$$

---

## 6. 30-Second Rapid Revision Flashcard Matrix

Review this table on your phone right before your technical interview:

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | **$\sqrt{N}$ Mirror Boundary** | Complementary factor reflection | *"Every composite number has a prime factor $\le \sqrt{N}$ and at most one $> \sqrt{N}$. If after testing up to $\sqrt{N}$ the remaining $n > 1$, it is prime."* |
| **2** | **Shrinking Ladder** | Composite protection guarantee | *"Stripping smaller primes exhaustively guarantees we never divide by composites. Every divisor found is guaranteed prime without any `isPrime()` check."* |
| **3** | **$6k \pm 1$ Clock** | Wheel modulo skip | *"All primes $> 3$ are of form $6k \pm 1$. Stripping 2 and 3 then stepping $d += 6$ skips 66.7% of all modulo operations in $\mathcal{O}(\sqrt{N})$."* |
| **4** | **SPF Array Hops** | $\mathcal{O}(\log N)$ multi-query speed | *"For $Q \ge 10^4$ queries, precompute the Smallest Prime Factor sieve. Each query is a pointer hop $n /= \text{spf}[n]$ finishing in at most $\log_2 N$ steps."* |
| **5** | **Combinatorial Power** | Divisor count & sum formulas | *"$\tau(N) = \prod (e_i + 1)$ and $\sigma(N) = \prod \frac{p_i^{e_i+1}-1}{p_i-1}$. For $N \le 10^9$, $\max \tau(N) \le 1,344$, guaranteeing safe in-memory divisor sorting."* |

---

## 7. Clean Production C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

namespace PrimeMath {

    // 1. 6k +- 1 Wheel Factorization: O(sqrt(N)) time, O(1) space
    vector<pair<long long, int>> factorize(long long n) {
        vector<pair<long long, int>> factors;
        if (n <= 1) return factors;

        // Strip factor 2
        if (n % 2 == 0) {
            int count = 0;
            while (n % 2 == 0) { count++; n /= 2; }
            factors.push_back({2, count});
        }

        // Strip factor 3
        if (n % 3 == 0) {
            int count = 0;
            while (n % 3 == 0) { count++; n /= 3; }
            factors.push_back({3, count});
        }

        // Test 6k - 1 and 6k + 1 candidates up to sqrt(N)
        for (long long d = 5; d * d <= n; d += 6) {
            if (n % d == 0) {
                int count = 0;
                while (n % d == 0) { count++; n /= d; }
                factors.push_back({d, count});
            }
            long long d2 = d + 2;
            if (d2 * d2 <= n && n % d2 == 0) {
                int count = 0;
                while (n % d2 == 0) { count++; n /= d2; }
                factors.push_back({d2, count});
            }
        }

        // Leftover prime factor > sqrt(N)
        if (n > 1) {
            factors.push_back({n, 1});
        }
        return factors;
    }

    // 2. Divisor Count: tau(N) = Product(e_i + 1)
    long long countDivisors(long long n) {
        auto factors = factorize(n);
        long long count = 1;
        for (const auto& [prime, exp] : factors) {
            count *= (exp + 1);
        }
        return count;
    }

    // 3. Sum of Divisors: sigma(N)
    long long sumOfDivisors(long long n) {
        auto factors = factorize(n);
        long long totalSum = 1;
        for (const auto& [prime, exp] : factors) {
            long long term = 1, curPower = 1;
            for (int i = 1; i <= exp; ++i) {
                curPower *= prime;
                term += curPower;
            }
            totalSum *= term;
        }
        return totalSum;
    }

} // namespace PrimeMath
```

---

*Keep this guide bookmarked for your interview revisions! Up next in Maths: Sieve of Eratosthenes & Modular Exponentiation.*
