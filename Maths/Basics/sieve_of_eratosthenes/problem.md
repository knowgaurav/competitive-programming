---
title: "Sieve of Eratosthenes & Prime Generation"
aliases:
  - "Sieve of Eratosthenes"
  - "Prime Sieve"
  - "Euler's Linear Sieve"
  - "Segmented Sieve"
type: problem
topic: maths
patterns:
  - sieve_of_eratosthenes
  - prime_generation
  - number_theory
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/sieve_of_eratosthenes
note_read_min: 12
first_learn_min: 35
recall_min: 8
solve_min: 20
estimate_basis: "Core mathematical primitive; Sieve grid elimination, harmonic series O(N log log N) proof, Euler's linear sieve, and segmented range sieving"
status: unassessed
last_reviewed:
next_review:
---

# Sieve of Eratosthenes & Prime Generation — Big Tech Interview Field Notes

> **Quick Pitch (Say this before you code)**:
> *"The Sieve of Eratosthenes finds all prime numbers up to $N$ in quasi-linear $\mathcal{O}(N \log \log N)$ time by iteratively marking multiples of each discovered prime starting at $i^2$. For tight constraints, Euler's linear sieve eliminates redundant writes in strict $\mathcal{O}(N)$, while the Segmented Sieve handles ranges up to $10^{12}$ using only $\mathcal{O}(\sqrt{R} + (R - L))$ memory."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an integer $N$, generate all prime numbers strictly less than or equal to $N$, or precompute a boolean lookup table `isPrime[x]` to answer prime-testing queries in $\mathcal{O}(1)$ time. In large-scale systems, prime sieves power cryptographic key-pair generation, hash function bucket size selection, load balancer shard coprime strides, and competitive programming combinatorics.

* **The Interviewer's Trap (The Naive Loop & Double Marking Traps)**:
  * 🗣️ **Interviewer**: *"Can't we just test each number from 2 to $N$ with trial division?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That takes $\mathcal{O}(N \sqrt{N})$ time. For $N = 10^7$, trial division executes over $3 \times 10^{10}$ operations, taking 30 seconds and hitting an immediate Time Limit Exceeded (TLE) error!
    Instead of testing each number independently, the Sieve of Eratosthenes flips the problem inside out: once we discover a prime $p$, we eliminate all its future multiples in bulk! Because the sum of reciprocal primes $\sum_{p \le N} \frac{1}{p} \approx \ln(\ln N)$, the sieve runs in $\mathcal{O}(N \log \log N)$ time—finishing $N = 10^7$ in just 0.08 seconds."*

* **The Core Mental Leap (The $i^2$ Starting Rule)**:
  * When marking multiples of a prime $i$, **we never need to start at $2i, 3i, \dots, (i-1)i$**!
  * *Why?* Because for any multiple $k \cdot i$ where $k < i$, $k$ must have some prime factor $p \le k < i$. That smaller prime factor $p$ has **already crossed out $k \cdot i$** during an earlier iteration!
  * Therefore, the very first unmarked multiple of $i$ is guaranteed to be **$i \times i$**.
  * This single optimization means the outer loop can stop at $\sqrt{N}$ ($i \times i \le N$), leaving all remaining unmarked numbers up to $N$ as guaranteed primes!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Batch Ride Matchmaking Dynamic Primes)**:
  > *"In Uber's batch dispatch optimization, ride-pooling matching cycles require prime bucket modulus values to distribute vehicle trajectories uniformly across ring hash slots. When scaling matchmaking capacity to $10^7$ geohash spatial keys, how do you generate the nearest larger prime in sub-millisecond latency?"*

* 🏢 **Meta (Distributed Key-Value Store Memcached Slabs)**:
  > *"Meta's Memcached memory allocator shards cache items into discrete prime-sized slab classes to prevent harmonic hash collisions. The cluster configuration daemon must generate all prime hash-bucket sizes up to $N = 10^7$ during cold startup. Explain how a space-optimized odd-only sieve halves memory to fit within L3 CPU cache."*

* 🔍 **Google (RSA Key Discovery & Cryptographic Primality Sieving)**:
  > *"Google's security infrastructure validates prime candidate intervals for public key generation. When testing whether any numbers in an arbitrary range $[L, R]$ (where $L = 10^{12}$ and $R = 10^{12} + 10^6$) are prime, we cannot allocate an array of $10^{12}$ bytes. Demonstrate how a Segmented Sieve processes this interval using only 1 MB of memory."*

* 📦 **Amazon (Catalog SKU Sharding & Distributed Bloom Filters)**:
  > *"Inside Amazon's item catalog service, high-throughput Bloom filters use $K$ independent prime hash multipliers. The service precomputes prime multipliers at startup using Euler's Linear Sieve to simultaneously extract Smallest Prime Factors for on-the-fly SKU factorization. How does Euler's linear sieve achieve strict $\mathcal{O}(N)$ runtime?"*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Input $N < 2$ ($N = 0$ or $N = 1$)**:
   - *Verbal Script*: *"There are no prime numbers less than 2. For $N < 2$, the sieve returns an empty list or an array of false values. I guard `isPrime[0] = isPrime[1] = false` explicitly."*
2. **Input $N = 2$ (The Smallest and Only Even Prime)**:
   - *Verbal Script*: *"2 is the sole even prime. For odd-only sieves, 2 must be handled as a special case or explicitly prepended to the result."*
3. **The 32-bit Integer Overflow Hazard ($i \times i \le N$)**:
   - *Verbal Script*: *"When $N \approx 10^9$, writing `for (int i = 2; i * i <= n; ++i)` will overflow a signed 32-bit `int` as soon as $i \ge 46,341$, producing negative values and an infinite loop! I always declare `i` as 64-bit `long long`."*
4. **Segmented Sieve Lower Bound $L \le 2$**:
   - *Verbal Script*: *"If the range $[L, R]$ starts at 1, cell `1 - L` must be explicitly marked composite (`isPrimeSegment[1 - L] = false`) because 1 is not prime."*
5. **Prime Protection in Segmented Sieve (`start = max(start, p * p)`)**:
   - *Verbal Script*: *"When marking multiples of $p$ in $[L, R]$, the starting multiple cannot be $p$ itself! If $L \le p$, the first multiple to mark must be $p \times p$ (or $2p$), otherwise the prime will cross itself out."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why is the time complexity of the Sieve $\mathcal{O}(N \log \log N)$? Where does that strange $\log \log N$ come from?"*
  * 🧑‍💻 **Candidate Answer**: *"The total number of inner-loop operations across all primes $p \le N$ is:
    $$\text{Total Ops} = \sum_{p \le N} \frac{N}{p} = N \sum_{p \le N} \frac{1}{p}$$
    In 1737, Leonhard Euler proved that the sum of the reciprocals of prime numbers diverges like $\ln(\ln N) + M$, where $M \approx 0.2615$ is the Meissel-Mertens constant.
    Therefore, the running time is strictly $\mathcal{O}(N \log \log N)$.
    For all practical purposes ($N \le 10^9$), $\ln(\ln 10^9) \approx 3.03$. The sieve does at most $\approx 3N$ operations—running at virtually linear speed!"*

* 🗣️ **Interviewer**: *"What is the difference between standard Sieve and Euler's Linear Sieve?"*
  * 🧑‍💻 **Candidate Answer**: *"In standard Sieve, composite numbers with multiple prime factors are crossed out multiple times (e.g., 12 is struck by 2 and by 3; 30 is struck by 2, 3, and 5).
    In **Euler's Linear Sieve**, we enforce the **single-strike invariant**: every composite number is marked **EXACTLY ONCE** by its unique Smallest Prime Factor (SPF). We achieve this with the line `if (i % p == 0) break;`. This bounds the algorithm to strictly $\mathcal{O}(N)$ operations with zero redundant writes."*

* 🗣️ **Interviewer**: *"How would you find all primes in the range $[10^{12}, 10^{12} + 10^6]$?"*
  * 🧑‍💻 **Candidate Answer**: *"We use a **Segmented Sieve**!
    1. Precompute all primes up to $\sqrt{R} = \sqrt{10^{12}} = 10^6$ using standard sieve (~1 MB RAM).
    2. Allocate a boolean array of size $(R - L + 1) = 10^6$ in RAM, where index `idx` represents number $L + idx$.
    3. For each base prime $p$, find its first multiple $\ge L$, and strike multiples across the window.
    Total memory is only **1 MB** instead of 1,000 Gigabytes, and execution finishes in under 20 milliseconds!"*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: Prime Counting Function $\pi(N)$ in Sub-Linear Time (Meissel-Lehmer)
* **The Ask**: *"Find the total number of primes $\pi(N)$ for $N = 10^{11}$ in under 1 second."*
* **The Solution**: An $\mathcal{O}(N)$ sieve cannot allocate $10^{11}$ bytes. Use the **Meissel-Lehmer algorithm** or **Lucy-Hedgehog DP**, which counts primes in $\mathcal{O}(N^{3/4})$ or $\mathcal{O}(N^{2/3})$ time without generating individual primes.

### Curveball 2: Space Optimization to $N / 16$ Bytes
* **The Ask**: *"Sieve up to $N = 10^8$ in a restricted embedded environment with only 8 MB of RAM."*
* **The Solution**: 
  - An array of $10^8$ bytes takes 100 MB (exceeds 8 MB).
  - Use an **Odd-Only Bitset**: skip all evens, so only $N/2 = 5 \times 10^7$ numbers are tracked.
  - A C++ `vector<bool>` or `bitset` stores 8 booleans per byte.
  - Total memory: $\frac{5 \times 10^7}{8} \approx \mathbf{6.25 \text{ MB}}$ RAM! Fits comfortably within 8 MB.

### Curveball 3: Goldbach's Conjecture Verification
* **The Ask**: *"Verify that every even integer $E \le 10^7$ can be expressed as the sum of two primes ($E = p_1 + p_2$)."*
* **The Solution**: Precompute `isPrime` using Sieve in 0.08s. For each even $E$, iterate through primes $p \le E / 2$. If `isPrime[E - p]` is true, pair $(p, E - p)$ is found in $\mathcal{O}(1)$ average time.

---

## 6. Alternative Solutions & Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Trial Division for All** | $\mathcal{O}(N \sqrt{N})$ | $\mathcal{O}(1)$ | Trivial | Never for $N > 10^5$. |
| **Standard Sieve** | $\mathcal{O}(N \log \log N)$ | $\mathcal{O}(N)$ bits | Low | **Default Go-To Choice**. 5 lines of code, rock solid. |
| **Odd-Only Sieve** | $\mathcal{O}(N \log \log N)$ (2x faster) | $\mathcal{O}(N / 16)$ bytes | Medium | Pick when memory limit is tight ($\le 64 \text{ MB}$). |
| **Euler's Linear Sieve** | strictly $\mathcal{O}(N)$ | $\mathcal{O}(N)$ ints | Medium | Pick when precomputing SPF array or multiplicative functions. |
| **Segmented Sieve** | $\mathcal{O}(\sqrt{R} + (R - L))$ | $\mathcal{O}(R - L)$ | Advanced | **Mandatory** when querying range $[L, R]$ where $R \ge 10^9$. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **32-Bit Integer Overflow in `i * i <= n`**:
   ```cpp
   // FATAL BUG: i * i overflows signed int at i = 46,341:
   for (int i = 2; i * i <= n; ++i) 

   // PRO FIX: Declare i as 64-bit long long:
   for (long long i = 2; i * i <= n; ++i)
   ```

2. ⚠️ **Forgetting to Mark 0 and 1 as Non-Prime**:
   If you initialize `vector<bool> isPrime(n + 1, true)` and forget `isPrime[0] = isPrime[1] = false;`, your solution will claim that 0 and 1 are prime numbers!

3. ⚠️ **Segmented Sieve Prime Self-Elimination**:
   ```cpp
   // FATAL BUG: start is 2, so prime 2 crosses out 2!
   long long start = ((L + p - 1) / p) * p;

   // PRO FIX: A prime can only cross out multiples >= p * p:
   start = max(start, p * p);
   ```

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **Standard Sieve**: $\mathcal{O}(N \log \log N)$ operations. For $N = 10^7$, $\log \log(10^7) \approx 2.77$, executing $\approx 2.8 \times 10^7$ loop steps in $\approx 80 \text{ ms}$.
  - **Euler's Linear Sieve**: strictly $\mathcal{O}(N)$ operations ($\approx 10^7$ writes for $N = 10^7$).
  - **Segmented Sieve**: $\mathcal{O}(\sqrt{R} \log \log \sqrt{R} + (R - L) \log \log \sqrt{R})$ operations.
* **Space Complexity**:
  - **Standard Sieve**: $\mathcal{O}(N)$ bits ($\approx 1.25 \text{ MB}$ RAM for $N = 10^7$ using `vector<bool>`).
  - **Linear Sieve**: $\mathcal{O}(N)$ 32-bit integers ($\approx 40 \text{ MB}$ RAM for $N = 10^7$ storing `spf`).
  - **Segmented Sieve**: $\mathcal{O}(\sqrt{R} + (R - L))$ memory ($\approx 1 \text{ MB}$ for $R - L = 10^6$).
