---
title: "Prime Factorization & Divisor Combinatorics"
aliases:
  - "Prime Factorization"
  - "Trial Division"
  - "Wheel Factorization"
  - "Smallest Prime Factor (SPF)"
type: problem
topic: maths
patterns:
  - trial_division
  - prime_factorization
  - number_theory
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/prime_factorization
note_read_min: 12
first_learn_min: 35
recall_min: 8
solve_min: 20
estimate_basis: "Core mathematical primitive; Sqrt(N) reflection boundary, 6k+-1 wheel optimization, and O(log N) SPF sieve factorization"
status: unassessed
last_reviewed:
next_review:
---

# Prime Factorization & Divisor Combinatorics — Big Tech Interview Field Notes

> **Quick Pitch (Say this before you code)**:
> *"Every composite number $N$ must have at least one prime factor $\le \sqrt{N}$, and at most one prime factor $> \sqrt{N}$. By extracting prime factors sequentially up to $\sqrt{N}$, we achieve an $\mathcal{O}(\sqrt{N})$ trial division or $\mathcal{O}(\log N)$ per query with a precomputed Smallest Prime Factor (SPF) sieve."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an integer $N \ge 2$, decompose $N$ into its unique canonical prime factors:
  $$N = p_1^{e_1} \cdot p_2^{e_2} \cdots p_k^{e_k}$$
  where each $p_i$ is a distinct prime number and $e_i \ge 1$. From this prime representation, we can directly compute the total number of divisors $\tau(N) = \prod (e_i + 1)$, the sum of divisors $\sigma(N) = \prod \frac{p_i^{e_i+1}-1}{p_i-1}$, and answer modular divisibility queries in sub-millisecond time.

* **The Interviewer's Trap (The Naive Loop & Composite Check Traps)**:
  * 🗣️ **Interviewer**: *"Can't we just loop from $2$ to $N$, check `if (isPrime(d) && N % d == 0)`, and divide out $d$?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That approach is doubly flawed!
    1. First, running all the way to $N$ takes $\mathcal{O}(N)$ time. For $N = 10^{12}$, an $\mathcal{O}(N)$ loop will execute for 15 minutes and immediately hit TLE. Factors always appear in complementary pairs $(d, N/d)$, so you never need to check beyond $\sqrt{N}$.
    2. Second, you **never need an `isPrime()` check**! By repeatedly dividing out factor $d$ until $N \% d \neq 0$, all smaller prime factors are already stripped away. When $d$ reaches a composite number like 4, 6, 8, or 9, $N$ is no longer divisible by 2 or 3, so it cannot possibly be divisible by those composite numbers. Every divisor found is mathematically guaranteed to be prime for free!"*

* **The Core Mental Leap (The $\sqrt{N}$ Boundary & One Giant Factor)**:
  * **Proof by Contradiction**: If $N = a \cdot b$ and both $a > \sqrt{N}$ and $b > \sqrt{N}$, then $a \cdot b > \sqrt{N} \cdot \sqrt{N} = N$, which is impossible. Therefore, at least one factor must be $\le \sqrt{N}$.
  * **The One Giant Factor Rule**: $N$ can have **at most one** prime factor strictly greater than $\sqrt{N}$. If after dividing out all prime factors up to $\sqrt{N}$, the remaining value of $N$ is strictly greater than 1, that remaining $N$ is guaranteed to be a prime number!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Dynamic Ride Batch Geohash Partitioning)**:
  > *"Uber's dispatch matchmaking engine clusters trips into rectangular spatial tiles. When grid dimensions must tile into $N$ dispatch buckets with balanced aspect ratios, the backend service computes all factor pairs $(W, H)$ where $W \times H = N$ with $|W - H|$ minimized. Explain how prime factorization allows generating all valid grid layouts in under 1 millisecond."*

* 🏢 **Meta (Feed Photo Mosaic & Grid Layout Optimization)**:
  > *"When an Instagram or Facebook post contains $N$ media attachments, the frontend rendering engine arranges them into a multi-column collage. The layout engine requires the exact set of divisors of $N$ to pick optimal row and column splits without leaving blank cells. How do you extract all divisors from the prime factorization using combinatorial backtracking?"*

* 🔍 **Google (Distributed Prime Sharding & Consistent Ring Keys)**:
  > *"Google's Spanner distributed database partitions key ranges across tablet servers. To distribute hash keys uniformly across shards without harmonic resonance or cyclic clustering, hash bucket multipliers are chosen using large primes. How does the cluster health daemon verify coprimality and extract prime factors for dynamic ring rebalancing?"*

* 📦 **Amazon (Warehouse Cartonization & Box Volume Optimization)**:
  > *"Inside an automated Amazon fulfillment center, robotic box-packers select the smallest corrugated cardboard carton capable of packing $N$ cubic item units. The algorithm checks all integer 3D bounding dimensions $X \times Y \times Z = N$. Show how prime factorization bounds the combinatorial search space of carton dimensions."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Input $N \le 1$ ($N = 0, 1$ or negative)**:
   - *Verbal Script*: *"Prime factorization is strictly defined for integers $N \ge 2$. For $N \le 1$, I return an empty list immediately. For negative numbers, I clarify whether we extract $-1$ as a unit factor."*
2. **$N$ is a Prime Number (e.g. $N = 10^9 + 7$)**:
   - *Verbal Script*: *"If $N$ is prime, no integer $d \le \sqrt{N}$ will divide it. The loop finishes with $n = \text{original } N$. The post-loop check `if (n > 1)` correctly captures the entire prime as a single factor with exponent 1."*
3. **$N$ is a Pure Power of Two ($N = 2^k$, e.g. $1024 = 2^{10}$)**:
   - *Verbal Script*: *"The initial `while (n % 2 == 0)` completely reduces $N$ down to 1 in $\mathcal{O}(\log N)$ steps. The subsequent loop for odd numbers terminates immediately because $d = 3 > \sqrt{1}$."*
4. **$N$ is a Perfect Square ($N = P^2$)**:
   - *Verbal Script*: *"If $N = 49$, the loop hits $d = 7$ where $d \times d = 49 \le 49$. It extracts $7^2$ and reduces $n$ to 1, leaving no leftover factor."*
5. **The 32-bit Integer Overflow Hazard ($d \times d \le n$)**:
   - *Verbal Script*: *"In C++, writing `for (int d = 3; d * d <= n; d += 2)` will overflow a signed 32-bit `int` when $d \ge 46341$, causing an infinite loop! I always declare `d` as 64-bit `long long` or write `d <= n / d`."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why does trial division stop at $\sqrt{N}$, but the while-loops inside update $N$ dynamically (`n /= d`)? Does that change the time bound?"*
  * 🧑‍💻 **Candidate Answer**: *"Updating $n$ dynamically by `n /= d` actually **accelerates** the algorithm! As factors are divided out, $n$ shrinks, meaning $\sqrt{n}$ becomes smaller and the loop terminates even earlier. In the worst case (when $N$ is prime), $n$ never shrinks and the loop runs for exactly $\lfloor \sqrt{N} \rfloor / 2$ iterations, which is strictly $\mathcal{O}(\sqrt{N})$."*

* 🗣️ **Interviewer**: *"How can we optimize trial division to do fewer operations without precomputing a full sieve?"*
  * 🧑‍💻 **Candidate Answer**: *"We use the **6k ± 1 Wheel Factorization**!
    All integers can be written modulo 6 as $6k, 6k+1, 6k+2, 6k+3, 6k+4, 6k+5$. Notice that:
    - $6k, 6k+2, 6k+4$ are even (multiples of 2).
    - $6k+3$ is a multiple of 3.
    After checking 2 and 3 upfront, **every remaining prime must be of the form $6k - 1$ or $6k + 1$**.
    By stepping $d += 6$ and testing $d$ and $d + 2$, we skip 4 out of every 6 numbers, eliminating **66.7% of all modulo operations**!"*

* 🗣️ **Interviewer**: *"What if the problem requires factorizing $Q = 10^5$ queries on numbers up to $10^6$? Can we still use $\mathcal{O}(\sqrt{N})$ trial division?"*
  * 🧑‍💻 **Candidate Answer**: *"No! For $Q = 10^5$, trial division takes $10^5 \times \sqrt{10^6} = 10^5 \times 10^3 = 10^8$ operations, which hits TLE in a 1-second limit.
    Instead, we precompute a **Smallest Prime Factor (SPF) Sieve** up to $10^6$ in $\mathcal{O}(\text{MAX} \log \log \text{MAX})$ time (~15 ms).
    Then for each query $X$, we simply look up $p = \text{spf}[X]$, divide $X /= p$, and repeat until $X = 1$. Each query executes in strictly **$\mathcal{O}(\log X)$ time** (~20 operations), answering all $10^5$ queries in just 10 ms!"*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: How Many Divisors Can a Number Have? (The Divisor Bound)
* **The Ask**: *"If $N \le 10^9$, what is the maximum number of divisors $\tau(N)$? Can we safely generate and sort them in RAM?"*
* **The Solution**: 
  - For $N \le 10^9$, the maximum number of divisors is only **1,344** (achieved by $N = 735,134,400 = 2^6 \cdot 3^3 \cdot 5^2 \cdot 7 \cdot 11 \cdot 13 \cdot 17$).
  - For $N \le 10^{18}$, the maximum number of divisors is only **103,680**.
  - Any algorithm generating all divisors will never exceed 1,344 elements for standard 32-bit limits, meaning storing and sorting all divisors is instantaneous!

### Curveball 2: Generating All Divisors Without Sorting
* **The Ask**: *"Generate all divisors in strictly sorted ascending order without calling `std::sort()`."*
* **The Solution**: Use two lists during a single $\sqrt{N}$ pass:
  ```cpp
  vector<long long> smallDivs, largeDivs;
  for (long long d = 1; d * d <= n; ++d) {
      if (n % d == 0) {
          smallDivs.push_back(d);
          if (d * d != n) largeDivs.push_back(n / d);
      }
  }
  // smallDivs is already sorted ascending!
  // largeDivs is sorted descending, so reverse it and append:
  reverse(largeDivs.begin(), largeDivs.end());
  smallDivs.insert(smallDivs.end(), largeDivs.begin(), largeDivs.end());
  ```

### Curveball 3: Pollard's Rho Algorithm for $N \le 10^{18}$
* **The Ask**: *"What if $N \le 10^{18}$ and $\mathcal{O}(\sqrt{N}) \approx 10^9$ operations is too slow?"*
* **The Solution**: Use **Pollard's Rho randomized algorithm**!
  - By Floyd's cycle-finding and the Birthday Paradox, a collision modulo an unknown prime factor $p$ occurs in $\mathcal{O}(p^{1/2}) \le \mathcal{O}(N^{1/4})$ expected iterations.
  - For $N = 10^{18}$, $N^{1/4} \approx 31,622$ steps—factoring 64-bit numbers in under 1 millisecond.

---

## 6. Alternative Solutions & Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Naive Loop to $N$** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Trivial | Never. Instant rejection for $N > 10^7$. |
| **Standard Trial Division** | $\mathcal{O}(\sqrt{N})$ | $\mathcal{O}(1)$ | Low | **Default Go-To Choice** for single query $N \le 10^{12}$. |
| **6k ± 1 Wheel Factorization** | $\mathcal{O}(\sqrt{N})$ (3x faster) | $\mathcal{O}(1)$ | Medium | Pick when constraints are tight ($N \approx 10^{14}$ in 1 sec). |
| **Precomputed SPF Sieve** | $\mathcal{O}(\log N)$ per query | $\mathcal{O}(\text{MAX})$ RAM | Medium | **Mandatory** when $Q \ge 10^4$ queries on $N \le 10^7$. |
| **Pollard's Rho Algorithm** | $\mathcal{O}(N^{1/4})$ expected | $\mathcal{O}(1)$ | Advanced / CP | Only when asked about $N \approx 10^{18}$ in specialized rounds. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The 32-bit Integer Overflow in `d * d <= n`**:
   ```cpp
   // FATAL BUG: d * d overflows 32-bit signed int when d >= 46341!
   for (int d = 3; d * d <= n; d += 2) // Infinite loop if n is large prime!

   // PRO FIX: Declare d as 64-bit long long:
   for (long long d = 3; d * d <= n; d += 2)
   ```

2. ⚠️ **Forgetting the Leftover Prime Factor (`if (n > 1)`)**:
   If $N = 34 = 2 \times 17$, $\sqrt{34} \approx 5.83$. The loop checks $d = 2, 3, 5$. Factor 2 is extracted, leaving $n = 17$. Neither 3 nor 5 divides 17. The loop finishes.
   If you forget `if (n > 1) factors.push_back({n, 1});`, you will return only $\{2\}$, completely losing the prime factor 17!

3. ⚠️ **Duplicate Counting in Divisor Pairs When $N$ is a Square**:
   When listing divisors of 36, at $d = 6$, $N / d = 36 / 6 = 6$. Always check `if (d * d != n)` before inserting $N / d$, otherwise 6 will be added twice!

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **Single Number Factorization**: $\mathcal{O}(\sqrt{N})$ operations. For $N \le 10^9$, $\sqrt{N} \approx 31,622$ iterations ($\approx 0.1 \text{ ms}$). For $N \le 10^{12}$, $\sqrt{N} \approx 10^6$ operations ($\approx 3 \text{ ms}$).
  - **SPF Sieve Factorization**: $\mathcal{O}(\text{MAX} \log \log \text{MAX})$ precomputation once, then strictly $\mathcal{O}(\log N)$ per query ($< 25$ pointer hops for $N \le 10^7$).
* **Space Complexity**:
  - **Trial Division**: $\mathcal{O}(1)$ auxiliary space. The output vector holds at most $\log_2(N)$ prime factor pairs (at most 30 pairs for any 32-bit integer).
  - **SPF Sieve**: $\mathcal{O}(\text{MAX})$ auxiliary RAM (e.g. 4 MB for $\text{MAX} = 10^6$).
