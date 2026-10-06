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
  - dsa/pattern/prime_factorization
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

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Number theory](../../Patterns/number_theory.md) · [Prime factorization](../../Patterns/prime_factorization.md)

**Study budget (mentor estimate):** learn 30 min · recall 8 min · timed re-solve 15 min. **This file:** about 10 min to read, included in learning. Start with the iterative guide; the other two are optional comparisons, so do not add every reading budget to the first-learning target.

| Implemented approach | Visual revision guide | Time / auxiliary space | Read and trace |
| --- | --- | --- | --- |
| `Solution::isUgly` | [BFS queue exploration](./bfs_queue.md) | O(P) / O(W); loose O(3ᵈ) bounds | 12 min |
| `IterativeFactorDivision::isUgly` | [Three explicit division loops](./iterative_factor_division.md) | O(log n) / O(1) | 10 min |
| `ConciseLoop::isUgly` | [Outer factor and inner division loops](./concise_loop.md) | O(log n) / O(1) | 8 min |

`P` counts inspected queue occurrences, `W` is peak queue size, and `d` counts factors 2, 3, and 5 with multiplicity. All three implementations are in [solution.cpp](./solution.cpp). The [official LeetCode statement](https://leetcode.com/problems/ugly-number/description/) labels the problem Easy and specifies the signed 32-bit input range.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this before you code)**:
> *"An ugly number is a positive integer whose only prime factors belong to $\{2, 3, 5\}$. By the Fundamental Theorem of Arithmetic, prime factorization is unique and order-independent. We reject non-positive inputs $n \le 0$ immediately, deterministically divide out all factors of 2, 3, and 5 in $\mathcal{O}(\log n)$ time, and check if the residual reduces to 1."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an integer $n$, return `true` if $n$ is an **ugly number**, and `false` otherwise. An ugly number is defined as a positive integer whose prime factors are limited strictly to $2$, $3$, and $5$. Numbers like $6 = 2 \times 3$, $8 = 2^3$, and $30 = 2 \times 3 \times 5$ are ugly. Numbers containing any other prime factor like $14 = 2 \times 7$ or $22 = 2 \times 11$ are not ugly. By convention, $1$ is considered an ugly number because it has no prime factors at all.

* **The Interviewer's Trap (Branching BFS vs Deterministic Division)**:
  * 🗣️ **Interviewer**: *"Could you treat factor reduction as a state search? For instance, using a BFS queue where each level pops `curr`, checks divisibility by 2, 3, and 5, and enqueues `curr / 2`, `curr / 3`, and `curr / 5` until reaching 1?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"The queue is correct, but different factor-removal orders can repeat a quotient. For 84, the implementation processes two copies of 14 and three copies of 7 before rejecting the input. Its actual cost is O(P) time and O(W) queue space, with loose O(3ᵈ) bounds in factor depth. Successful inputs may return earlier: for 30, the saved code returns at the first front value 5. Unique prime factorization lets me follow one removal order instead, using O(log n) time and O(1) space. A positive signed 32-bit input needs at most 30 successful divisions in total."*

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

These are hypothetical interview exercises, not claims about the companies' production systems.

* 🚗 **Uber (Fare-processing batches)**:
  > *"Suppose a fare-processing exercise allows a batch to be split repeatedly into 2, 3, or 5 equal groups. Can the batch size be reduced to single items using only those splits?"*

* 🏢 **Meta (Independent work splitting)**:
  > *"In a toy notification-batching system, only fan-outs of 2, 3, and 5 are allowed. Validate a requested batch size. Would exploring every order of independent splits repeat work?"*

* 🔍 **Google (A tiny validator)**:
  > *"A hypothetical task-batching API accepts only positive sizes made from prime factors 2, 3, and 5. Implement the check using constant auxiliary memory and explain why the removal order does not matter."*

* 📦 **Amazon (Packaging exercise)**:
  > *"Imagine a packaging puzzle where each group can be divided into 2, 3, or 5 equal groups. Can a batch of 420 reach single items? Which factor proves that it cannot?"*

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
    - After the positivity guard, a loop can use `while ((n & 1) == 0) n >>= 1;`.
    - A compiler-specific trailing-zero intrinsic can remove powers of 2 in one shift for a positive nonzero input. Whether either version is faster depends on compiler and hardware; a benchmark is needed. These are alternatives, not separate saved implementations."*

* 🗣️ **Interviewer**: *"What is the maximum possible number of division steps your algorithm can perform for any 32-bit integer?"*
  * 🧑‍💻 **Candidate Answer**: *"For a positive 32-bit signed integer, $n \le 2^{31} - 1 \approx 2.14 \times 10^9$:
    - The maximum power of 2 is $\lfloor\log_2(2^{31}-1)\rfloor = 30$ divisions.
    - The maximum power of 3 is $\lfloor\log_3(2^{31}-1)\rfloor = 19$ divisions.
    - The maximum power of 5 is $\lfloor\log_5(2^{31}-1)\rfloor = 13$ divisions.
    Those are separate per-prime maxima, not a tight combined bound. Every successful division reduces the current value by at least 2, so the total is at most floor(log₂ n), hence 30 successful divisions for this range. The input 2³⁰ reaches that bound. There are also three final failing loop checks and constant guard/comparison overhead; no wall-clock timing is implied."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Round 2 Escalation 1: Ugly Number II (LeetCode 264 — Find the $N$-th Ugly Number)**:
  - *Interviewer Prompt*: *"Now, instead of checking if a single number is ugly, generate the $n$-th ugly number in ascending order (where ugly numbers are $1, 2, 3, 4, 5, 6, 8, 9, 10, 12, \dots$)."*
  - *Candidate Strategy*: *"Testing numbers sequentially with `isUgly` has an O(K log K) upper bound where K is the n-th ugly number; it wastes work on non-ugly candidates.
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
    Precompute the LCMs with overflow-safe arithmetic, then each count query uses constant work under fixed-word arithmetic. The search needs O(log MAX) count queries, plus the one-time GCD/LCM preprocessing."*

* 🎯 **Round 2 Escalation 3: Super Ugly Number (LeetCode 313)**:
  - *Interviewer Prompt*: *"What if the prime factors are not just $\{2, 3, 5\}$, but an arbitrary array of $k$ primes `primes = [2, 7, 13, 19]`?"*
  - *Candidate Strategy*: *"We generalize the 3-pointer DP into a $k$-pointer approach:
    Use a **Min-Heap (Priority Queue)** storing tuples `(next_val, prime, pointer_index)`.
    Append the minimum once. Advance and replace every heap entry with that same minimum, using the next `dp` value for its corresponding prime, so duplicate products are not appended again.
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
| **Iterative Factor Division (Recommended)** | O(log n), at most 30 successful divisions for signed 32-bit inputs | O(1) | Low | Direct proof and three visible phases; keep the positivity guard. |
| **Concise factor loop (also saved)** | O(log n) | O(1) | Low | Same factor stripping with a fixed outer list. |
| **Bitwise + Modulo Division** | $\mathcal{O}(\log n)$ | $\mathcal{O}(1)$ | Low-Medium | **Demonstrates low-level CPU fluency**: Shows understanding of hardware division cost. |
| **Recursive Factor Division** | $\mathcal{O}(\log n)$ | $\mathcal{O}(\log n)$ stack | Low | Academic / functional style; unnecessary call stack overhead. |
| **BFS State Queue Search** | O(P); loose O(3ᵈ) upper bound | O(W); loose O(3ᵈ) upper bound | Higher | Correct saved search; repeated paths can make it expensive. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The $n \le 0$ Infinite Loop Trap**:
   ```cpp
   using namespace std;

   // BUG: If n == 0, n % 2 is 0, and 0 / 2 is 0 -> Infinite Loop!
   while (n % 2 == 0) n /= 2;
   ```
   *Explanation*: Always place `if (n <= 0) return false;` at the very beginning of the function.

2. ⚠️ **Unnecessary Loops for Composite Factors**:
   *Some candidates write loops for `4`, `6`, `8`, etc.*
   *Explanation*: If you have already removed all factors of 2 and 3, $n$ cannot possibly be divisible by 4, 6, 8, 9, 10, etc. Checking primes $\{2, 3, 5\}$ alone is strictly necessary and sufficient.

3. ⚠️ **Negative Modulo Operator in C++**:
   In C++, `-6 % 2` evaluates to `0`, and `-6 / 2` evaluates to `-3`. Reject negatives because they are outside the definition. Division by positive 2, 3, or 5 does not overflow even for `INT_MIN`; attempting to negate `INT_MIN` in the same signed type would be a separate overflow trap. No absolute-value conversion is needed here.

4. ⚠️ **Forgetting that $1$ is Ugly**:
   If your code checks `if (n % 2 != 0 && n % 3 != 0 && n % 5 != 0) return false;` before checking if $n == 1$, it will incorrectly classify $1$ as not ugly. Testing `return n == 1;` after the reduction loops avoids this bug entirely.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **$\mathcal{O}(\log n)$ Operations**:
    In each iteration where $n$ is divisible by a factor $f \in \{2, 3, 5\}$, $n$ is reduced by at least a factor of $2$.
    The maximum number of divisions is:
    $$a+b+c \le \lfloor\log_2 n\rfloor \le 30$$
    For a positive signed 32-bit input, the total is at most **30 successful divisions**, plus three terminating divisibility checks and constant guard/comparison work. In that bounded domain it is also valid to describe the maximum work as constant; O(log n) explains how the algorithm scales with positive n in a fixed-word operation model. No measured nanosecond result is available.

* **Space Complexity**:
  - **$\mathcal{O}(1)$ Auxiliary Space**:
    The three-loop implementation carries one local integer and uses no growing container or recursion. The concise version also carries a scalar factor and a fixed three-element initializer list. Both use O(1) auxiliary space; that means constant-size state, not literally zero bytes. Local arithmetic uses the by-value parameter and does not mutate the caller's integer.
