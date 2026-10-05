---
title: "Modular Exponentiation & Matrix Exponentiation — Big Tech Interview Guide"
aliases:
  - "Modular Exponentiation"
  - "Binary Exponentiation"
  - "Matrix Exponentiation"
type: problem
topic: maths
patterns:
  - modular_exponentiation
  - binary_exponentiation
  - divide_and_conquer
  - matrix_exponentiation
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/modular_exponentiation
approaches:
  - name: "Iterative Binary Exponentiation"
    file: "notes.md#1-the-squaring-ladder-iterative-binary-exponentiation"
    time: "O(log B)"
    space: "O(1)"
  - name: "Recursive Binary Exponentiation"
    file: "notes.md#6-clean-production-c-implementations"
    time: "O(log B)"
    space: "O(log B)"
  - name: "Fermat Modular Inverse (Negative Exponents)"
    file: "notes.md#4-fermats-little-theorem-modular-inverse"
    time: "O(log M)"
    space: "O(1)"
  - name: "Matrix Exponentiation (Linear Recurrences)"
    file: "notes.md#5-matrix-exponentiation-olog-n-recurrences"
    time: "O(D^3 log N)"
    space: "O(D^2)"
parent_hub: "[[Maths/README]]"
study_budgets:
  learn_min: 20
  recall_min: 8
  re_solve_min: 12
---

# Modular Exponentiation & Matrix Exponentiation: Big Tech Interview Guide

> **Core Pattern**: Bitwise Exponent Halving & Repeated Squaring  
> **Key Companies**: Uber, Meta (Facebook), Google, Amazon, Apple, Microsoft  
> **Difficulty**: Fundamental to Senior Escalation  

---

## 1. Problem Summary & The "Aha!" Moment

### ⚡ The 60-Second Quick Pitch
> *"To compute $(A^B) \pmod M$, we never perform $B$ linear multiplications. Instead, we decompose $B$ into its binary representation and repeatedly square the base in $\mathcal{O}(\log B)$ steps. Whenever the current least significant bit of $B$ is 1, we multiply the squared base into our accumulator, applying the modulo reduction $(X \times Y) \pmod M = ((X \pmod M) \times (Y \pmod M)) \pmod M$ at every step to prevent 64-bit integer overflow."*

### 🗣️ Problem in Plain English
You are given three integers: base $A$, exponent $B$, and modulus $M$. You must compute:
$$(A^B) \pmod M$$
If $B = 10^{18}$, multiplying $A$ by itself $B$ times would take over **31.7 years of CPU compute time** and cause integer overflow on step 2. You need an algorithm that finishes in under **1 millisecond** with $\mathcal{O}(1)$ auxiliary memory.

### 🪤 The Interviewer's Trap
A candidate enthusiastically codes:
```cpp
// ❌ Disastrous Interview Trap
long long naivePower(long long a, long long b, long long m) {
    long long ans = 1;
    for (int i = 0; i < b; ++i) {
        ans = (ans * a) % m;
    }
    return ans;
}
```
* **Why it fails**: When the interviewer increases constraints to $B = 10^{18}$, this loop runs $10^{18}$ times, exceeding typical Big Tech time limits ($10^8$ ops/sec) by 10 orders of magnitude $\to$ **Instant Time Limit Exceeded (TLE)**! Furthermore, if `a` is negative, C++ remainder `%` produces negative outputs!

### 💡 The Core Mental Leap (The "Aha!" Moment)
Every integer exponent $B$ has a unique representation in base 2:
$$B = b_k 2^k + b_{k-1} 2^{k-1} + \dots + b_1 2^1 + b_0 2^0 \quad (b_i \in \{0, 1\})$$
This means any power $A^B$ factors into powers of two:
$$A^{13} = A^{8 + 4 + 1} = A^8 \times A^4 \times A^1$$
Instead of computing $A \times A \times A \dots$, we generate $A^1 \to A^2 \to A^4 \to A^8 \to A^{16}$ by simply **squaring the base** at each step:
$$\text{base} = (\text{base} \times \text{base}) \pmod M$$
We inspect the rightmost bit of $B$ with `(B & 1)` and shift right with `B >>= 1`.
* Number of steps for $B = 10^{18}$: $\approx \log_2(10^{18}) \approx \mathbf{60 \text{ iterations}}$!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Ride Token Cryptography & Dispatch Tickets)**:
  *"When a rider completes a trip, dispatch generates a digital signature token using RSA public-key encryption. RSA encryption relies fundamentally on calculating $C = M^e \pmod N$ where $e$ and $N$ are 2048-bit integers. How do we ensure encryption completes in microseconds per trip without locking up dispatch servers?"*
  $\implies$ **Answer**: Modular exponentiation via binary square-and-multiply using Montgomery multiplication to avoid division.

* 🏢 **Meta (Distributed Rate Limiter & Secret Token Generation)**:
  *"Our API gateways verify billions of rate-limiting tokens per minute using Diffie-Hellman key exchange. Each gateway computes $K = (g^a \pmod p)^b \pmod p$. How do you structure this calculation in production C++ services to prevent signed 64-bit integer overflow when $p \approx 10^{14}$?"*
  $\implies$ **Answer**: Use iterative binary exponentiation with `__int128` intermediate casting or binary additive multiplication.

* 🔍 **Google (PageRank Markov Chains & Graph Path Counting)**:
  *"Given a web graph represented by adjacency matrix $A$, how many distinct directed paths of exact length $K = 10^{12}$ exist between node $U$ and node $V$?"*
  $\implies$ **Answer**: The number of walks of length $K$ is given by entry $(U, V)$ of matrix power $A^K$. Solved via Matrix Exponentiation in $\mathcal{O}(V^3 \log K)$ instead of intractable $\mathcal{O}(K \cdot V^2)$ simulation.

* 📦 **Amazon (KMS Asymmetric Key Verification & Order Sharding)**:
  *"AWS KMS encrypts S3 bucket customer envelopes. During high-throughput Prime Day traffic, millions of cipher blocks must compute modular inverses $A^{-1} \pmod M$ to decrypt payloads. How do we compute modular inverses without running heavy extended GCD algorithms?"*
  $\implies$ **Answer**: If $M$ is prime, Fermat's Little Theorem gives $A^{-1} \equiv A^{M-2} \pmod M$, computable via a single modular exponentiation call!

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **$B = 0$ (Zero Exponent)**:
   - Must return $1 \pmod M$.
   - *Trap*: If $M = 1$, $(A^0) \pmod 1 = 1 \pmod 1 = 0$! Always test `if (mod == 1) return 0;`.
2. **Negative Base $A < 0$**:
   - In C++, `-7 % 5` returns `-2`, not `3`.
   - *Fix*: Normalize base before entering the loop: `base = (base % mod + mod) % mod;`.
3. **Negative Exponent $B < 0$**:
   - Division is undefined in standard modular arithmetic.
   - *Fix*: If $M$ is prime, apply Fermat's Little Theorem: $A^{-B} \equiv (A^{-1})^{|B|} \equiv (A^{M-2})^{|B|} \pmod M$.
4. **Modulus $M > 2^{31} - 1$ (Multiplication Overflow)**:
   - If $M = 10^{14}$, squaring `base = (base * base)` reaches $10^{28}$, overflowing standard `long long` ($9.22 \times 10^{18}$).
   - *Fix*: Cast to `__int128`: `(__int128)base * base % mod`.
5. **$A = 0, B = 0$**:
   - By mathematical convention in CP / competitive specs, $0^0 \equiv 1$, so returning 1 is standard unless the interviewer specifically mandates an undefined error flag.

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why do you prefer the iterative `while (exp > 0)` loop over the recursive divide-and-conquer function?"*
  🧑‍💻 **Candidate**: *"The iterative loop runs in strictly $\mathcal{O}(1)$ auxiliary space and avoids $\mathcal{O}(\log B)$ stack frame allocations. More importantly, it keeps all state in CPU hardware registers, avoiding function call overhead and branch mispredictions, which makes it 2–3x faster in real-world C++ micro-benchmarks."*

* 🗣️ **Interviewer**: *"What happens if our compiler does not support `__int128` (e.g. 32-bit embedded platforms or older MSVC) and $M = 10^{15}$?"*
  🧑‍💻 **Candidate**: *"We replace direct multiplication with Russian Peasant Modular Addition (`safeMultiplyMod`). Just as binary exponentiation decomposes multiplication into repeated squarings, Russian Peasant decomposes multiplication into repeated doublings: $(A + A) \pmod M$. Because the sum of two numbers $< M$ never exceeds $2 \times 10^{15}$, it fits comfortably within 64-bit signed integers ($9.22 \times 10^{18}$) and never overflows."*

* 🗣️ **Interviewer**: *"Can we use Fermat's Little Theorem $A^{M-2} \pmod M$ to find modular inverse if $M$ is composite (e.g., $M = 10^9$ or $M = 26$)?"*
  🧑‍💻 **Candidate**: *"No! Fermat's Little Theorem requires $M$ to be strictly prime. For composite moduli, we must either use Euler's Totient Theorem $A^{\phi(M)-1} \pmod M$ if $\gcd(A, M) = 1$, or the Extended Euclidean Algorithm to solve the Bézout identity $A x + M y = \gcd(A, M)$."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: Astronomical Fibonacci in $\mathcal{O}(\log N)$
* **Interviewer Prompt**: *"Compute the $N$-th Fibonacci number for $N = 10^{18}$ modulo $10^9 + 7$."*
* **The Solution**: 
  - Standard iterative DP takes $\mathcal{O}(N)$ time (TLE for $10^{18}$).
  - Formulate the recurrence as a matrix transition:
    $$\begin{bmatrix} F_{n+1} \\ F_n \end{bmatrix} = \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix} \begin{bmatrix} F_n \\ F_{n-1} \end{bmatrix} \implies \begin{bmatrix} F_{n+1} & F_n \\ F_n & F_{n-1} \end{bmatrix} = \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix}^n$$
  - Exponentiate the $2 \times 2$ matrix using binary exponentiation in $\mathcal{O}(2^3 \log N) = \mathcal{O}(\log N)$ time (under 60 matrix multiplications)!

### Curveball 2: Power of Power Tower: $A^{B^C} \pmod M$
* **Interviewer Prompt**: *"Compute $A^{(B^C)} \pmod M$ where $M$ is prime."*
* **The Solution**:
  - We CANNOT simply compute $B^C \pmod M$ because the exponent does NOT wrap around modulo $M$!
  - By Fermat's Little Theorem, powers repeat every **$M - 1$** steps:
    $$A^E \equiv A^{E \pmod{M - 1}} \pmod M$$
  - Therefore, we first compute $E' = (B^C) \pmod{M - 1}$, and then compute $A^{E'} \pmod M$!

---

## 6. Alternative Solutions & Trade-off Matrix

```cpp
// Production Iterative Binary Exponentiation
long long power(long long base, long long exp, long long mod) {
    if (mod == 1) return 0;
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
```

| Approach | Time Complexity | Auxiliary Space | Max Safe Modulus | Recommended Interview Use |
| :--- | :---: | :---: | :---: | :--- |
| **Linear Multiplicative Loop** | $\mathcal{O}(B)$ | $\mathcal{O}(1)$ | $M \le 2 \times 10^9$ | ❌ Never (TLE for $B > 10^7$) |
| **Recursive Divide & Conquer** | $\mathcal{O}(\log B)$ | $\mathcal{O}(\log B)$ stack | $M \le 2 \times 10^9$ | ⚠️ Fine if asked for recursion |
| **Iterative Binary Exponentiation** | $\mathcal{O}(\log B)$ | $\mathcal{O}(1)$ | $M \le 2 \times 10^9$ | ✅ **Gold Standard for FAANG** |
| **Iterative with `__int128` Cast** | $\mathcal{O}(\log B)$ | $\mathcal{O}(1)$ | $M \le 10^{18}$ | ✅ **Best for 64-bit Moduli** |
| **Matrix Exponentiation** | $\mathcal{O}(D^3 \log N)$ | $\mathcal{O}(D^2)$ | Any $M$ | ✅ **Linear Recurrences & Graphs** |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Forgetting `long long` for Result**:
   - Writing `int res = 1;` causes overflow during `res * base` when `base > 46340`.
2. **Missing Modulo on Base Before Loop**:
   - If input $A > M$, initial `base * base` overflows before modulo reduction kicks in. Always do `base %= mod;` on line 1!
3. **C++ `%` on Negative Numbers**:
   - If `base = -3` and `mod = 10`, C++ evaluates `-3 % 10 = -3`. Always normalize with `base = (base % mod + mod) % mod;`.
4. **Bitwise Precedence Trap**:
   - Writing `if (exp & 1 == 1)` evaluates `1 == 1` first because `==` has higher precedence than `&`! Always write `if (exp & 1)` or `if ((exp & 1) == 1)`.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - $\mathcal{O}(\log_2 B)$ multiplication operations.
  - Since $B \le 2^{64} - 1$, the loop runs at most **64 times**.
  - Clock cycles: $\approx 150 \text{ cycles}$, executing in under **0.000001 seconds** (nanoseconds)!
* **Space Complexity**:
  - Strictly $\mathcal{O}(1)$ auxiliary space. Three scalar CPU registers (`base`, `exp`, `result`). Zero stack frames.
