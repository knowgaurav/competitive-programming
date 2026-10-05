---
title: "Greatest Common Divisor (GCD) & Euclidean Algorithm"
aliases:
  - "GCD"
  - "Euclidean Algorithm"
  - "Greatest Common Divisor"
  - "Stein's Binary GCD"
type: problem
topic: maths
patterns:
  - euclidean_algorithm
  - number_theory
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/euclidean_algorithm
note_read_min: 12
first_learn_min: 35
recall_min: 8
solve_min: 20
estimate_basis: "Core mathematical primitive; Euclidean remainder property, Stein's binary GCD, and Extended GCD Bezout identity"
status: unassessed
last_reviewed:
next_review:
---

# Greatest Common Divisor (GCD) & Euclidean Algorithm — Big Tech Interview Field Notes

> **Quick Pitch (Say this before you code)**:
> *"The Euclidean algorithm computes $\gcd(a, b)$ in logarithmic time $\mathcal{O}(\log(\min(a, b)))$ using the fundamental invariant $\gcd(a, b) = \gcd(b, a \pmod b)$ until $b = 0$. By division-first ordering, we also prevent integer overflow in LCM via $(a / \gcd(a, b)) \times b$."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given two integers $a$ and $b$, find their **Greatest Common Divisor (GCD)**—the largest positive integer that divides both $a$ and $b$ without leaving a remainder. In competitive programming and Big Tech systems, GCD forms the computational backbone of cryptographic handshakes (RSA), distributed hash ring partition sizing, clock synchronization, and modular arithmetic.

* **The Interviewer's Trap (The Naive Loop & Negative Modulo Traps)**:
  * 🗣️ **Interviewer**: *"Can't we just run a loop from $\min(a, b)$ downwards to 1 and return the first integer that divides both?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That naive brute-force loop runs in linear time $\mathcal{O}(\min(a, b))$. If $a = 10^{18}$ and $b = 10^{18} - 1$, your loop will execute $10^{18}$ iterations, completely freezing the CPU and hitting an instant Time Limit Exceeded (TLE) error!
    Furthermore, naive repeated subtraction ($a = a - b$) degrades to $\mathcal{O}(a)$ when $a = 10^9$ and $b = 1$. The only acceptable interview solution is the **Modulo Euclidean Algorithm**, which drops the values exponentially in $\mathcal{O}(\log(\min(a, b)))$ steps."*

* **The Core Mental Leap (The Euclidean Invariant)**:
  * If an integer $d$ divides both $a$ and $b$, then by the Division Algorithm ($a = q \cdot b + r$), $d$ **must also divide the remainder** $r = a - q \cdot b$.
  * Conversely, any divisor of $b$ and $r$ must divide $q \cdot b + r = a$.
  * Therefore, the set of common divisors of $(a, b)$ is **identical** to the set of common divisors of $(b, a \pmod b)$.
  * This guarantees the invariant:
    $$\gcd(a, b) = \gcd(b, a \pmod b)$$
  * Because $a \pmod b < b$, the second argument strictly shrinks. When $b$ hits $0$, every integer divides $0$, so the greatest common divisor is simply $a$!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Batching Dispatch Windows & Geospatial Grid Alignment)**:
  > *"Uber's dispatch matchmaking engine batches rider requests into discrete temporal intervals across multiple city zones. Zone A batches every 12 seconds, while Zone B batches every 18 seconds. To guarantee that cross-zone pooling and driver dispatch cycles synchronize without queue drift, the scheduler computes $\text{lcm}(12, 18) = 36$ seconds using GCD. How do you implement safe GCD/LCM calculation that never overflows under microsecond-resolution epoch timestamps?"*

* 🏢 **Meta (Consistent Hash Ring Vnode Partition Sizing)**:
  > *"In Meta's distributed cache (Memcached / Cassandra clusters), servers and cache keys are mapped onto a 64-bit integer ring $[0, 2^{64}-1]$. When allocating virtual nodes (vnodes) to servers with step size $S$, we must ensure that the step size and ring size $M$ are coprime ($\gcd(S, M) = 1$) so that vnodes cycle through every single partition before repeating. Explain how you verify this coprimality at cluster startup."*

* 🔍 **Google (RSA Key Generation & Distributed Secret Sharing)**:
  > *"Google's identity infrastructure utilizes public-key cryptography. In RSA key generation, an encryption exponent $e$ must satisfy $\gcd(e, \phi(N)) = 1$. Furthermore, the decryption key $d$ is computed as the modular multiplicative inverse: $e \cdot d \equiv 1 \pmod{\phi(N)}$. How does the Extended Euclidean Algorithm extract this inverse in logarithmic time?"*

* 📦 **Amazon (Warehouse Robotic Conveyor Belt Synchronization)**:
  > *"Inside an automated Amazon fulfillment center, Kiva warehouse bots transfer bins between two intersecting conveyor lines. Line 1 has package slots spaced 48 cm apart; Line 2 has slots spaced 18 cm apart. Transfer gates can only trigger when both slot boundaries align perfectly. Demonstrate how GCD determines the tile-pitch alignment interval and prevents physical bin collisions."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **One Argument is Zero (`b == 0` or `a == 0`)**:
   - *Verbal Script*: *"Every positive integer divides 0 because $0 = k \cdot 0$. Therefore, $\gcd(a, 0) = |a|$. My base case explicitly returns `a` when `b == 0`."*
2. **Both Arguments are Zero (`a == 0 && b == 0`)**:
   - *Verbal Script*: *"Mathematically, every non-zero integer divides 0, so $\gcd(0, 0)$ is formally undefined or conventionally set to 0. I clarify with the interviewer whether we should return 0 or throw an exception."*
3. **Negative Numbers (`a < 0` or `b < 0`)**:
   - *Verbal Script*: *"GCD is strictly defined as a positive integer: $\gcd(-a, b) = \gcd(a, b)$. Furthermore, in C++ and Java, the `%` operator retains the sign of the numerator (e.g. `-48 % 18 = -12`). To prevent negative remainder cycles, I apply `std::abs()` to both numbers upfront."*
4. **The `INT_MIN` Overflow Hazard**:
   - *Verbal Script*: *"In signed 32-bit integers, `abs(INT_MIN)` causes undefined behavior because $|-2^{31}| = 2^{31}$, which exceeds `INT_MAX` ($2^{31}-1$). I cast inputs to 64-bit `long long` before taking the absolute value."*
5. **Initial Order Inverted (`a < b`, e.g., $\gcd(18, 48)$)**:
   - *Verbal Script*: *"If the caller passes $a < b$, the very first modulo step computes $18 \pmod{48} = 18$, naturally flipping the parameters to $(48, 18)$. An explicit swap before the loop is completely redundant."*
6. **Coprime Numbers ($\gcd(a, b) == 1$)**:
   - *Verbal Script*: *"If two numbers share no common factors other than 1 (such as 13 and 17), the algorithm runs all the way until the remainder hits 1, returning 1."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why does the Euclidean algorithm run in logarithmic time? Can you prove it without hand-waving?"*
  * 🧑‍💻 **Candidate Answer**: *"Yes! We can prove that in at most two steps, the first argument drops by **at least 50%**:
    - **Case 1**: If $b \le a / 2$, then since the remainder $r = a \pmod b < b$, we immediately have $r < a / 2$.
    - **Case 2**: If $b > a / 2$, then $b$ can only go into $a$ once (quotient $q = 1$). Thus $r = a - b < a - a/2 = a/2$.
    In both cases, $a \pmod b < a / 2$. Since $a$ is replaced by $b$ in step 1 and by $a \pmod b$ in step 2, the value halves at least once every 2 iterations. This guarantees that the loop terminates in at most $2 \log_2(\min(a, b)) = \mathcal{O}(\log(\min(a, b)))$ iterations."*

* 🗣️ **Interviewer**: *"What is the absolute worst-case input pair that forces the maximum number of iterations?"*
  * 🧑‍💻 **Candidate Answer**: *"Consecutive Fibonacci numbers! For example, $(F_7, F_6) = (13, 8)$. Because $F_{k+1} = 1 \cdot F_k + F_{k-1}$, the quotient $q$ is strictly **1** at every single division step. Quotient 1 produces the slowest possible reduction.
    By **Gabriel Lamé's Theorem (1844)**—the first complexity theorem ever published—the number of division steps for $\gcd(a, b)$ with $a > b$ never exceeds:
    $$\text{Steps} \le 5 \times \text{number of decimal digits in } b$$
    For a 64-bit integer ($b \approx 10^{18}$, 19 digits), the Euclidean algorithm finishes in at most $5 \times 19 = 95$ steps!"*

* 🗣️ **Interviewer**: *"What if the CPU hardware does not have a hardware division or modulo unit (e.g. low-power ARM Cortex-M0 or FPGA)? How do you compute GCD efficiently?"*
  * 🧑‍💻 **Candidate Answer**: *"We use **Stein's Algorithm (Binary GCD)**! Stein's algorithm replaces expensive division and modulo with single-cycle bitwise shifts and subtractions:
    1. If both $u$ and $v$ are even: $\gcd(2u, 2v) = 2 \cdot \gcd(u, v)$ (shift right, track common powers of 2).
    2. If $u$ is even and $v$ is odd: $\gcd(2u, v) = \gcd(u, v)$ (discard factor of 2).
    3. If both are odd: $\gcd(u, v) = \gcd(|u - v|, \min(u, v))$. Because the difference of two odd numbers is always even, the subsequent step immediately shifts right again!"*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: Finding Bézout's Identity & Modular Multiplicative Inverse
* **The Ask**: *"Find integer solutions $(x, y)$ such that $a \cdot x + b \cdot y = \gcd(a, b)$."*
* **The Solution**: Use the **Extended Euclidean Algorithm**. When returning up the recursion stack from $(b, a \pmod b)$ with coefficients $(x_1, y_1)$, back-substitute using $a \pmod b = a - \lfloor a/b \rfloor \cdot b$:
  $$x = y_1, \quad y = x_1 - \lfloor a/b \rfloor \cdot y_1$$
* **Application**: If $\gcd(a, m) = 1$, then $a \cdot x + m \cdot y = 1 \implies a \cdot x \equiv 1 \pmod m$. The resulting $x$ normalized by `(x % m + m) % m` is the **Modular Multiplicative Inverse** of $a$ modulo $m$.

### Curveball 2: Range GCD Queries on an Array in $\mathcal{O}(1)$ Time
* **The Ask**: *"Given an array of $N$ numbers, answer $Q$ range GCD queries $\gcd(A[L \dots R])$ where $Q \le 10^6$."*
* **The Solution**: Use a **Sparse Table (RMQ structure)**!
  - Because GCD is **idempotent** ($\gcd(x, x) = x$), we can overlap two power-of-2 ranges:
    $$\gcd(A[L \dots R]) = \gcd(\text{Table}[k][L], \text{Table}[k][R - 2^k + 1])$$
    where $k = \lfloor \log_2(R - L + 1) \rfloor$.
  - Precomputation: $\mathcal{O}(N \log N \cdot \log(\text{MAX}))$.
  - Each Query: strictly $\mathcal{O}(\log(\text{MAX}))$ time, with **zero dependence on range length $(R - L)$**!

### Curveball 3: Subarray GCD Property (At Most $\mathcal{O}(\log(\text{MAX}))$ Distinct Values)
* **The Ask**: *"How many unique GCD values can all possible contiguous subarrays of an array have?"*
* **The Solution**: As you extend a subarray to the right, its GCD can only **stay the same or divide by at least 2** ($\gcd(g, x) \le g/2$ whenever it changes). Therefore, for any fixed left endpoint $L$, there are at most $\mathcal{O}(\log_2(\text{MAX}))$ distinct GCD values. Across all $N$ endpoints, there are at most $\mathcal{O}(N \log(\text{MAX}))$ distinct subarray GCDs, which can be computed in $\mathcal{O}(N \log^2(\text{MAX}))$ time.

---

## 6. Alternative Solutions & Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Naive Brute Force Loop** | $\mathcal{O}(\min(a, b))$ | $\mathcal{O}(1)$ | Trivial | Never. Instant rejection for $a, b > 10^7$. |
| **Repeated Subtraction** | $\mathcal{O}(\max(a, b))$ | $\mathcal{O}(1)$ | Low | Only when explaining the historical Greek origin. |
| **Iterative Euclidean (Standard)** | $\mathcal{O}(\log(\min(a, b)))$ | $\mathcal{O}(1)$ | Clean & Elegant | **Default Go-To Choice**. Rock-solid, zero stack overhead. |
| **Recursive Euclidean** | $\mathcal{O}(\log(\min(a, b)))$ | $\mathcal{O}(\log(\min(a, b)))$ stack | One-liner | Great for quick coding, but uses call stack frames. |
| **Stein's Binary GCD** | $\mathcal{O}(\log(\max(a, b)))$ bit ops | $\mathcal{O}(1)$ | Intermediate bitwise | Embedded systems, FPGAs, or when modulo is banned. |
| **Extended Euclidean** | $\mathcal{O}(\log(\min(a, b)))$ | $\mathcal{O}(\log(\min(a, b)))$ stack | Advanced | Required whenever solving linear Diophantine equations or modular inverses. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The LCM Overflow Bug**:
   ```cpp
   // FATAL BUG: a * b overflows 32-bit (and potentially 64-bit) integers!
   long long badLcm(long long a, long long b) {
       return (a * b) / std::gcd(a, b); 
   }

   // PRO FIX: Divide BEFORE multiplying!
   long long safeLcm(long long a, long long b) {
       if (a == 0 || b == 0) return 0;
       return (a / std::gcd(a, b)) * b;
   }
   ```
   *Explanation*: Because $\gcd(a, b)$ divides $a$ cleanly with remainder 0, `(a / gcd)` is guaranteed to be an exact integer. Performing the division first keeps intermediate numbers small and completely eliminates premature overflow!

2. ⚠️ **Negative Modulo in C++ and Java**:
   In C++ and Java, `-48 % 18` evaluates to `-12`. If you don't take `abs()` beforehand, your loop may pass negative values into subsequent iterations or fail the `b != 0` check.

3. ⚠️ **`std::abs(INT_MIN)` Undefined Behavior**:
   In 32-bit systems, `INT_MIN` is `-2147483648`, while `INT_MAX` is `+2147483647`. Calling `std::abs(-2147483648)` overflows and triggers compiler undefined behavior. Always cast to `long long` before taking `std::abs()`.

4. ⚠️ **Zero Division in LCM**:
   If either input is 0, $\text{lcm}(a, 0)$ is 0. If you write `(a / gcd(a, 0)) * b` when $a = 0, b = 0$, you divide by $\gcd(0, 0) = 0$, crashing the process with `SIGFPE` (Floating Point Exception). Always check `if (a == 0 || b == 0) return 0;` first.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **Iterative Modulo Euclidean**: $\mathcal{O}(\log(\min(a, b)))$ operations.
  - By Lamé's Theorem, the maximum number of modulo operations is strictly bounded by $5 \times \log_{10}(\min(a, b))$. For 32-bit integers ($\le 2 \times 10^9$), it takes at most **47 iterations**. For 64-bit integers ($\le 9 \times 10^{18}$), it takes at most **95 iterations** (sub-microsecond execution).
* **Space Complexity**:
  - **Iterative Algorithm**: $\mathcal{O}(1)$ auxiliary space. Only two 64-bit integer registers are manipulated in-place.
  - **Recursive Algorithm**: $\mathcal{O}(\log(\min(a, b)))$ auxiliary stack space (at most 95 stack frames for 64-bit inputs).
