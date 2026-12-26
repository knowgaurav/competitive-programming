---
title: "Ugly Number"
aliases:
  - "Ugly Number"
  - "LeetCode 263"
  - "Prime Factorization 2, 3, 5"
type: problem
topic: maths
patterns:
  - number_theory
  - prime_factorization
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/number_theory
note_read_min: 10
first_learn_min: 30
recall_min: 8
solve_min: 15
estimate_basis: "Elementary number theory primitive; deterministic prime stripping vs BFS branching, edge cases for n <= 0"
status: unassessed
last_reviewed:
next_review:
---

# Ugly Number — Big Tech Interview Field Notes

> **Quick Pitch (Say this before you code)**:
> *"An ugly number is a positive integer whose only prime factors belong to $\{2, 3, 5\}$. By the Fundamental Theorem of Arithmetic, prime factorization is unique and order-independent. We reject non-positive inputs $n \le 0$ immediately, deterministically divide out all factors of 2, 3, and 5 in $\mathcal{O}(\log n)$ time, and check if the residual reduces to 1."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an integer $n$, return `true` if $n$ is an **ugly number**, and `false` otherwise. An ugly number is defined as a positive integer whose prime factors are limited strictly to $2$, $3$, and $5$. Numbers like $6 = 2 \times 3$, $8 = 2^3$, and $30 = 2 \times 3 \times 5$ are ugly. Numbers containing any other prime factor like $14 = 2 \times 7$ or $22 = 2 \times 11$ are not ugly. By convention, $1$ is considered an ugly number because it has no prime factors at all.

* **The Interviewer's Trap (Branching BFS vs Deterministic Division)**:
  * 🗣️ **Interviewer**: *"Could you treat factor reduction as a state search? For instance, using a BFS queue where each level pops `curr`, checks divisibility by 2, 3, and 5, and enqueues `curr / 2`, `curr / 3`, and `curr / 5` until reaching 1?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"While a BFS queue correctly explores factor transitions, it falls into a major algorithmic trap: **exponential redundant branching**! 
    Because multiplication is commutative ($2 \times 3 = 3 \times 2$), reducing $30$ pushes both $15$ ($30/2$) and $10$ ($30/3$). Next, $15$ branches to $5$ and $10$ branches to $5$. Without an explicit `visited` hash set, your queue explodes with duplicate states, wasting $\mathcal{O}(3^d)$ memory and CPU cycles.
    Because prime factorization is **strictly unique**, there is zero ambiguity or choice. We do not need a search tree! We simply eliminate all factors of $2$ in a tight linear loop, then all factors of $3$, then all factors of $5$. The loop finishes in at most $65$ CPU iterations using $\mathcal{O}(1)$ space."*

* **The Core Mental Leap (The Fundamental Theorem of Arithmetic)**:
  * Any positive integer $n$ can be uniquely expressed as:
    $$n = 2^a \cdot 3^b \cdot 5^c \cdot k$$
    where $\gcd(k, 30) = 1$ (meaning $k$ shares no factors with $2$, $3$, or $5$).
  * The integer $n$ is an ugly number **if and only if $k = 1$**.
  * By dividing $n$ by $2$ until $n \pmod 2 \ne 0$, we strip $2^a$.
  * By dividing $n$ by $3$ until $n \pmod 3 \ne 0$, we strip $3^b$.
  * By dividing $n$ by $5$ until $n \pmod 5 \ne 0$, we strip $5^c$.
  * What remains is precisely $k$. If $k == 1$, return `true`; otherwise, $k$ contains at least one prime factor $\ge 7$, so return `false`.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Dynamic Surge Multiplier Prime Denominator Validation)**:
  > *"In Uber's dynamic pricing and fare-splitting calculation engine, surge rates and currency multipliers are quantized to rational numbers whose denominators must divide evenly into binary-coded decimal or standard clock-based epoch fractions ($2, 3, 5$). Any denominator containing foreign prime factors (such as 7, 11, or 13) introduces recurring infinite repeating fractions in floating-point representations, causing micro-cent accounting drift. How do you validate that an incoming surge scale factor denominator is strictly 5-smooth (ugly) in sub-microsecond latency?"*

* 🏢 **Meta (Media Transcoding Aspect Ratio & DCT Macroblock Sizing)**:
  > *"When Instagram and Facebook Reels transcode user-uploaded video streams, hardware video encoders (H.264/H.265/AV1) mandate that video frame dimensions $(W \times H)$ be decomposed into Discrete Cosine Transform (DCT) macroblocks of sizes $2 \times 2$, $3 \times 3$, or $5 \times 5$ for optimal hardware pipeline parallelism without padding overhead. Implement an ingestion validator to determine whether a given dimension is validly decomposable into these hardware primitive factors."*

* 🔍 **Google (Borg Cluster Resource Bin-Packing & Power-of-Two/Three Strides)**:
  > *"Google's Borg container cluster scheduler schedules distributed jobs with memory allocation footprints aligned along harmonic geometric strides ($2^a 3^b 5^c$) to prevent physical RAM fragmentation across NUMA nodes. Design a fast pre-filter that inspects customer resource requests and flags non-conforming allocations before committing them to the distributed Paxos log."*

* 📦 **Amazon (Warehouse Kiva Bot Velocity Harmonic Tuning)**:
  > *"Amazon Robotics fulfillment centers coordinate thousands of drive units using discrete stepper-motor pulse frequencies. Stepper motor gears synchronize rotation speeds if the driving pulse frequency has only low prime factors $\{2, 3, 5\}$, matching standard gearbox gear teeth combinations. How do you verify motor timing parameters on embedded microcontrollers with minimal memory overhead?"*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Non-Positive Numbers ($n \le 0$)**:
   - *Verbal Script*: *"The formal definition states that ugly numbers are positive integers. Any $n \le 0$ must return `false` immediately. In particular, for $n = 0$, entering a `while (n % 2 == 0)` loop without checking `n > 0` triggers an immediate infinite loop because $0 \pmod 2 == 0$ and $0 / 2 == 0$ forever."*
2. **The Base Unit ($n = 1$)**:
   - *Verbal Script*: *"By problem definition, $1$ is an ugly number. $1 = 2^0 \cdot 3^0 \cdot 5^0$, meaning it possesses zero prime factors outside $\{2, 3, 5\}$. My code naturally passes through all division loops without modifying $n$ and checks `n == 1`, returning `true`."*
3. **Pure Powers of a Single Prime ($n = 2^{30}, 3^{19}, 5^{13}$)**:
   - *Verbal Script*: *"Numbers like $1024 = 2^{10}$ or $243 = 3^5$ have only one prime factor. The first or second division loop consumes the entire number down to 1, and subsequent loops never execute."*
4. **Numbers with Foreign Prime Factors ($n = 14, 21, 26, 35, 49$)**:
   - *Verbal Script*: *"A number like $14 = 2 \times 7$ reduces to $7$ after dividing by 2. Because $7 \pmod 3 \ne 0$ and $7 \pmod 5 \ne 0$, the remaining residual is 7, which fails `n == 1` and returns `false`."*
5. **Integer Limits (`INT_MAX` and `INT_MIN`)**:
   - *Verbal Script*: *"In 32-bit signed integers, `INT_MIN` is negative and immediately caught by the guard `if (n <= 0) return false;`. `INT_MAX` ($2^{31}-1 = 2147483647$) is a prime number (Mersenne prime $M_{31}$); it cannot be divided by 2, 3, or 5, leaving $n > 1$ and returning `false` without overflowing."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why does the order of division (dividing by 2 first, then 3, then 5) not matter? What if dividing by 5 first changed the outcome?"*
  * 🧑‍💻 **Candidate Answer**: *"By the **Fundamental Theorem of Arithmetic**, every positive integer has an essentially unique prime factorization. The prime factors of an integer are independent building blocks. Because $2, 3,$ and $5$ are pairwise coprime primes ($\gcd(2, 3) = \gcd(3, 5) = \gcd(2, 5) = 1$), removing all instances of factor 2 can never introduce, destroy, or modify the count of factor 3 or factor 5. Multiplicative division operations commute:
    $$\frac{n}{2^a \cdot 3^b \cdot 5^c} = \left(\left(n \div 2^a\right) \div 3^b\right) \div 5^c = \left(\left(n \div 5^c\right) \div 3^b\right) \div 2^a$$
    Therefore, any sequential order produces the exact same residual $k$."*

* 🗣️ **Interviewer**: *"Can we optimize the factor 2 division using bitwise operations instead of modulo and integer division?"*
  * 🧑‍💻 **Candidate Answer**: *"Yes! In binary representation, dividing out all factors of 2 corresponds to shifting out trailing zeros:
    - We can use a loop: `while ((n & 1) == 0) n >>= 1;` which replaces expensive hardware division (`idiv`) with single-cycle bitwise AND and bitwise shift.
    - Or in a single operation using compiler intrinsics: `n >>= __builtin_ctz(n);` (count trailing zeros), stripping all powers of 2 in $\mathcal{O}(1)$ machine cycles!"*

* 🗣️ **Interviewer**: *"What is the maximum possible number of division steps your algorithm can perform for any 32-bit integer?"*
  * 🧑‍💻 **Candidate Answer**: *"For a positive 32-bit signed integer, $n \le 2^{31} - 1 \approx 2.14 \times 10^9$:
    - The maximum power of 2 is $\lfloor\log_2(2^{31}-1)\rfloor = 30$ divisions.
    - The maximum power of 3 is $\lfloor\log_3(2^{31}-1)\rfloor = 19$ divisions.
    - The maximum power of 5 is $\lfloor\log_5(2^{31}-1)\rfloor = 13$ divisions.
    Even in the theoretical worst-case, the sum of division steps across all three loops never exceeds $30 + 19 + 13 = 62$ operations. In practice, this executes in less than $5$ nanoseconds on modern hardware."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Round 2 Escalation 1: Ugly Number II (LeetCode 264 — Find the $N$-th Ugly Number)**:
  - *Interviewer Prompt*: *"Now, instead of checking if a single number is ugly, generate the $n$-th ugly number in ascending order (where ugly numbers are $1, 2, 3, 4, 5, 6, 8, 9, 10, 12, \dots$)."*
  - *Candidate Strategy*: *"Testing numbers sequentially with `isUgly` takes $\mathcal{O}(K \log K)$ where $K$ is the $n$-th ugly number (and $K$ grows rapidly, taking minutes for $n = 1690$).
    Instead, we use **3-Pointer Dynamic Programming**:
    Maintain an array `dp` of size $n$, initialized with `dp[0] = 1`. Maintain three indices $p_2 = 0, p_3 = 0, p_5 = 0$.
    At each step $i$:
    $$dp[i] = \min(dp[p_2] \times 2, dp[p_3] \times 3, dp[p_5] \times 5)$$
    Advance each pointer whose product matches $dp[i]$ (advancing both $p_2$ and $p_3$ when $dp[i] == 6$ to deduplicate).
    This computes the $n$-th ugly number in strict $\mathcal{O}(n)$ time and $\mathcal{O}(n)$ space!"*

* 🎯 **Round 2 Escalation 2: Ugly Number III (LeetCode 1201 — Divisible by $a, b,$ or $c$)**:
  - *Interviewer Prompt*: *"Find the $n$-th positive integer divisible by at least one of $a$, $b$, or $c$."*
  - *Candidate Strategy*: *"Notice that 'Ugly Number III' changes the definition from prime factorization to multiples of $a, b, c$.
    Because the function $F(M) = \text{count of numbers } \le M \text{ divisible by } a, b, \text{ or } c$ is monotonically increasing, we can **Binary Search** over the range $[1, 2 \times 10^9]$.
    To compute $F(M)$ in $\mathcal{O}(1)$, we use the **Inclusion-Exclusion Principle**:
    $$F(M) = \frac{M}{a} + \frac{M}{b} + \frac{M}{c} - \frac{M}{\text{lcm}(a,b)} - \frac{M}{\text{lcm}(b,c)} - \frac{M}{\text{lcm}(a,c)} + \frac{M}{\text{lcm}(a,b,c)}$$
    Binary search converges in $\mathcal{O}(\log(\text{MAX}) \cdot \log(\min(a, b, c)))$ time."*

* 🎯 **Round 2 Escalation 3: Super Ugly Number (LeetCode 313)**:
  - *Interviewer Prompt*: *"What if the prime factors are not just $\{2, 3, 5\}$, but an arbitrary array of $k$ primes `primes = [2, 7, 13, 19]`?"*
  - *Candidate Strategy*: *"We generalize the 3-pointer DP into a $k$-pointer approach:
    Use a **Min-Heap (Priority Queue)** storing tuples `(next_val, prime, pointer_index)`.
    Extract the minimum value, insert it into `dp`, and push the next multiple `dp[pointer_index + 1] * prime`.
    Time complexity: $\mathcal{O}(n \log k)$, auxiliary space: $\mathcal{O}(n + k)$."*

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Production Implementation (Iterative Division)

```cpp
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    bool isUgly(int n) {
        // Guard: negative numbers and zero cannot be ugly
        if (n <= 0) return false;

        // Strip factors of 2, 3, and 5 sequentially
        for (int factor : {2, 3, 5}) {
            while (n % factor == 0) {
                n /= factor;
            }
        }

        // If only 2, 3, and 5 were present, the residual must be 1
        return n == 1;
    }
};
```

### Bitwise-Optimized Implementation

```cpp
#include <iostream>

using namespace std;

class SolutionBitwise {
public:
    bool isUgly(int n) {
        if (n <= 0) return false;

        // Strip all powers of 2 via bitwise right shift
        while ((n & 1) == 0) {
            n >>= 1;
        }

        while (n % 3 == 0) n /= 3;
        while (n % 5 == 0) n /= 5;

        return n == 1;
    }
};
```

### Trade-Off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Iterative Factor Division (Recommended)** | $\mathcal{O}(\log n)$ (max 62 ops) | $\mathcal{O}(1)$ | Low | **Default Choice**: Clean, concise, zero edge case traps, production standard. |
| **Bitwise + Modulo Division** | $\mathcal{O}(\log n)$ | $\mathcal{O}(1)$ | Low-Medium | **Demonstrates low-level CPU fluency**: Shows understanding of hardware division cost. |
| **Recursive Factor Division** | $\mathcal{O}(\log n)$ | $\mathcal{O}(\log n)$ stack | Low | Academic / functional style; unnecessary call stack overhead. |
| **BFS State Queue Search** | $\mathcal{O}(3^d)$ unpruned | $\mathcal{O}(3^d)$ queue | High | **Anti-pattern**: Highlights redundant branching and poor algorithmic choice. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The $n \le 0$ Infinite Loop Trap**:
   ```cpp
   // BUG: If n == 0, n % 2 is 0, and 0 / 2 is 0 -> Infinite Loop!
   while (n % 2 == 0) n /= 2; 
   ```
   *Explanation*: Always place `if (n <= 0) return false;` at the very beginning of the function.

2. ⚠️ **Unnecessary Loops for Composite Factors**:
   *Some candidates write loops for `4`, `6`, `8`, etc.*
   *Explanation*: If you have already removed all factors of 2 and 3, $n$ cannot possibly be divisible by 4, 6, 8, 9, 10, etc. Checking primes $\{2, 3, 5\}$ alone is strictly necessary and sufficient.

3. ⚠️ **Negative Modulo Operator in C++**:
   In C++, `-6 % 2` evaluates to `0`, and `-6 / 2` evaluates to `-3`. If negative numbers are not caught upfront, a negative number could loop until `-1`, returning `false`, but wasting CPU cycles and risking signed overflow on `INT_MIN`.

4. ⚠️ **Forgetting that $1$ is Ugly**:
   If your code checks `if (n % 2 != 0 && n % 3 != 0 && n % 5 != 0) return false;` before checking if $n == 1$, it will incorrectly classify $1$ as not ugly. Testing `return n == 1;` after the reduction loops avoids this bug entirely.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **$\mathcal{O}(\log n)$ Operations**:
    In each iteration where $n$ is divisible by a factor $f \in \{2, 3, 5\}$, $n$ is reduced by at least a factor of $2$.
    The maximum number of divisions is:
    $$\lfloor\log_2 n\rfloor + \lfloor\log_3 n\rfloor + \lfloor\log_5 n\rfloor \le 30 + 19 + 13 = 62 \text{ operations}$$
    For 32-bit signed integers, the loop executes at most **62 times**, which takes less than **5 nanoseconds** (effectively $\mathcal{O}(1)$ runtime for bounded integers).

* **Space Complexity**:
  - **$\mathcal{O}(1)$ Auxiliary Space**:
    The algorithm performs in-place arithmetic on the input integer parameter `n` using CPU registers. Zero heap allocation, zero arrays, and zero recursion frames are created. Memory consumption is exactly **0 additional bytes**.
