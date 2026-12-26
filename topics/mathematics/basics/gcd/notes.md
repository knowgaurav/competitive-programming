---
title: GCD & Euclidean Algorithm — Teacher's Visual Masterclass
aliases:
- GCD Visual Notes
- Euclidean Algorithm Intuition
- Stein's Algorithm Notes
type: support
topic: maths
patterns:
- euclidean_algorithm
- number_theory
tags:
- dsa/type/support
- dsa/topic/maths
- dsa/pattern/euclidean_algorithm
parent_problem: '[[topics/mathematics/basics/gcd/problem]]'
note_read_min: 15
estimate_basis: Visual geometry tile-fitting trace, modulo state transitions, Extended GCD back-substitution, and binary GCD
---

# GCD & Euclidean Algorithm — Teacher's Visual Masterclass

[GCD](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Euclidean Remainder Invariant & Number Theory Primitives  
> **Difficulty**: Fundamental (Core Big Tech Building Block)  
> **Key Companies**: Uber, Meta, Google, Amazon, Apple, Microsoft  

---

## 👨‍🏫 A Quick Note From Your Mentor

*Welcome! Have you ever wondered why the Euclidean algorithm—discovered over 2,300 years ago in ancient Alexandria—is still running inside every single CPU, cryptographic handshake, and distributed database on Earth today?*

*Most textbooks introduce GCD with dry algebraic symbols and modulo equations like $a \equiv r \pmod b$. But math is not meant to be memorized as cold symbols. Math is visual!*

*When Euclid first wrote this algorithm around 300 BC, he didn't have computers, algebra, or programming languages. He thought of numbers as **physical wooden rods** and **geometric floor tiles**. Once you see GCD as a physical tile-fitting puzzle on our whiteboard below, you will never forget the intuition, you will instantly ace every probing question in your interviews, and you will understand exactly why it runs in logarithmic time.*

*Let's break down the Euclidean algorithm, the modulo state ladder, the Fibonacci worst-case trap, the Extended Euclidean back-substitution dance, and Stein's binary GCD together step by step!*

---

## 1. Geometric Intuition: The Tile-Fitting Floor Puzzle

![Diagram 1: Geometric Tile-Fitting Insight](assets/diagram1_geometric_euclidean_tile_fitting.svg)

### 💡 The Tile-Fitting Analogy
Imagine you are a contractor tasked with tiling a large rectangular bathroom floor that measures **$48$ meters long and $18$ meters wide** ($48 \times 18$).
* **The Rule**: You must tile the entire floor using identical, square ceramic tiles with whole-number dimensions. You are not allowed to cut or break any tile!
* **The Goal**: What is the **largest possible square tile** you can buy to tile the room with zero gaps and zero waste?

Take a look at **Diagram 1**:

1. **Step 1: Fit the Largest Obvious Square ($18 \times 18$)**:
   Since the room is $18$ meters tall, the biggest square tile you could possibly try first is $18 \times 18$.
   - We place one $18 \times 18$ tile at the left.
   - We place a second $18 \times 18$ tile right next to it.
   - Together, they cover $18 + 18 = 36$ meters of the $48$-meter length ($48 = 2 \times 18 + 12$).
   - What's left over? An uncovered strip measuring **$12 \times 18$ meters**!

2. **The Crucial Mental Leap (The Invariant)**:
   *Notice this carefully*: Whatever mystery square tile size perfectly tiles the original $48 \times 18$ floor **MUST ALSO perfectly tile the leftover $12 \times 18$ strip**! Why? Because the two $18 \times 18$ tiles are already multiples of $18$. If our tile divides $18$ and divides $48$, it must divide their difference $48 - 2 \times 18 = 12$!
   $$\gcd(48, 18) \equiv \gcd(18, 12)$$
   Just like that, our problem has shrunk from a giant $48 \times 18$ room to a smaller $18 \times 12$ room!

3. **Step 2: Fit the Next Square ($12 \times 12$) into $18 \times 12$**:
   - We place one $12 \times 12$ tile into the $18 \times 12$ strip ($18 = 1 \times 12 + 6$).
   - Leftover remainder: an uncovered strip measuring **$6 \times 12$ meters**!
   $$\gcd(18, 12) \equiv \gcd(12, 6)$$

4. **Step 3: Fit the Next Square ($6 \times 6$) into $12 \times 6$**:
   - The width is $12$ and the height is $6$.
   - We can place **exactly two $6 \times 6$ tiles** ($12 = 2 \times 6 + 0$).
   - The remainder is **ZERO**! The tiles fit like a glove with zero gaps!
   
* **The Verdict**: The largest square tile that cleanly tiles the original floor is **$6 \times 6$ meters**. Therefore, $\gcd(48, 18) = 6$!

---

## 2. The Modulo State Transition Ladder & Invariant Proof

![Diagram 2: Modulo State Transition Ladder](assets/diagram2_modulo_state_transition_ladder.svg)

### 🪜 Tracing the State Transition Ladder
In code, we don't carry physical wooden tiles; we use the `%` (modulo) operator. Notice how each floor step corresponds to a clean state update:

$$\text{State: } (a, b) \longrightarrow (b, a \pmod b)$$

Let's walk down the ladder from **Diagram 2**:
* **State 0**: $(48, 18) \implies 48 \pmod{18} = 12$. Next state: $(18, 12)$.
* **State 1**: $(18, 12) \implies 18 \pmod{12} = 6$. Next state: $(12, 6)$.
* **State 2**: $(12, 6) \implies 12 \pmod 6 = 0$. Next state: $(6, 0)$.
* **State 3 (Base Case)**: $b == 0$. When the second number is 0, the first number ($a = 6$) is our answer!

```cpp
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
```

### 🔍 The 60-Second Mathematical Proof
If an interviewer asks, *"Prove to me why $\gcd(a, b) = \gcd(b, a \pmod b)$"*, here is the crystal-clear 3-step proof to recite:

1. By integer division: $a = q \cdot b + r$, which means $r = a - q \cdot b$.
2. **Forward**: If an integer $d$ divides both $a$ and $b$, then $d$ must divide $(a - q \cdot b) = r$. Thus, $d$ is a common divisor of $b$ and $r$.
3. **Backward**: If an integer $d$ divides both $b$ and $r$, then $d$ must divide $(q \cdot b + r) = a$. Thus, $d$ is a common divisor of $a$ and $b$.

Since the set of common divisors for $(a, b)$ is identical to the set of common divisors for $(b, r)$, their **greatest common divisor must be identical**! $\blacksquare$

### ⚡ Why Does it Shrink at Logarithmic Speed?
Why is this algorithm so ridiculously fast? Because in every **2 iterations**, the value of $a$ drops by **at least 50%**:
* **Case A**: If $b \le a / 2$, then $r = a \pmod b < b \le a / 2$.
* **Case B**: If $b > a / 2$, then $b$ fits into $a$ only once ($q = 1$), so $r = a - b < a - a/2 = a/2$.

In both cases, the remainder $r < a / 2$. Since $a$ becomes $r$ after 2 steps, the problem size halves at least every 2 steps, guaranteeing $\mathcal{O}(\log(\min(a, b)))$ convergence!

---

## 3. The Worst-Case Input: Lamé's Theorem & The Fibonacci Staircase

![Diagram 3: Worst-Case Fibonacci Staircase](assets/diagram3_worst_case_fibonacci_staircase.svg)

### 🌀 What is the Slowest Input for GCD?
In an interview, you might be asked: *"What two numbers make the Euclidean algorithm do the most work?"*

Look at **Diagram 3**. The algorithm shrinks fastest when the quotient $q$ is large (e.g. $1000 \pmod{3} = 1$, instantly dropping $1000 \to 1$). Therefore, the algorithm runs the **slowest** when the quotient is as small as possible at every single step: **$q = 1$**.

What sequence of numbers satisfies $a = 1 \cdot b + r$?
$$a = b + r \implies F_{k+1} = F_k + F_{k-1}$$
**The Fibonacci sequence!**

Let's trace $(F_7, F_6) = (13, 8)$:
1. $13 = 1 \times 8 + 5 \implies (13, 8) \to (8, 5) \quad [q = 1]$
2. $8 = 1 \times 5 + 3 \implies (8, 5) \to (5, 3) \quad [q = 1]$
3. $5 = 1 \times 3 + 2 \implies (5, 3) \to (3, 2) \quad [q = 1]$
4. $3 = 1 \times 2 + 1 \implies (3, 2) \to (2, 1) \quad [q = 1]$
5. $2 = 2 \times 1 + 0 \implies (2, 1) \to (1, 0) \quad [\text{Done, } \gcd = 1]$

Every single division yields quotient $1$ until the final boundary!

### 📜 Gabriel Lamé's Theorem (1844)
In 1844, French mathematician Gabriel Lamé proved what is considered the **very first complexity bound in computer science history**:
> **Lamé's Bound**: The number of division steps required to compute $\gcd(a, b)$ with $a > b$ never exceeds **$5 \times (\text{number of decimal digits of } b)$**.

Why? Because Fibonacci numbers grow exponentially at the rate of the Golden Ratio $\phi = \frac{1 + \sqrt{5}}{2} \approx 1.618$.
$$\text{Steps } k \le \frac{\log_{10} b}{\log_{10} \phi} \approx 4.785 \times \log_{10} b \le 5 \times D$$
* For a 32-bit integer ($b \le 2 \times 10^9$, 10 digits): **at most 47 iterations**.
* For a 64-bit integer ($b \le 9 \times 10^{18}$, 19 digits): **at most 95 iterations**.
Even in the worst possible scenario in the universe, GCD finishes in under 100 CPU operations!

---

## 4. Extended Euclidean Algorithm: Bézout's Identity & Stack Unwinding

![Diagram 4: Extended GCD & Bezout Unwinding](assets/diagram4_extended_gcd_bezout_unwinding.svg)

### 🗝️ What is Bézout's Identity?
Bézout's identity states that for any two non-zero integers $a$ and $b$, there exist integers $x$ and $y$ such that:
$$a \cdot x + b \cdot y = \gcd(a, b)$$

This is essential in competitive programming and systems design for computing **Modular Multiplicative Inverses** ($a \cdot x \equiv 1 \pmod m$).

### 🔄 The Two-Way Dance: Down and Back Up
Look at **Diagram 4**. Think of the Extended Euclidean Algorithm like walking down a spiral staircase to find a golden key, and then walking back up the stairs rewiring coefficients:

1. **The Downward Descent (Normal GCD)**:
   We recurse down until the base case $b == 0$:
   - `extgcd(35, 15)` calls `extgcd(15, 5)`
   - `extgcd(15, 5)` calls `extgcd(5, 0)` [Base Case Hit!]
   - At base case $(5, 0)$, we know $5 \cdot (1) + 0 \cdot (0) = 5$. So base coefficients are **$x_1 = 1, y_1 = 0$**.

2. **The Upward Unwinding (Back-Substitution)**:
   How do we convert coefficients $(x_1, y_1)$ of $(b, a \pmod b)$ into coefficients $(x, y)$ of $(a, b)$?
   From the division algorithm:
   $$a \pmod b = a - \left\lfloor \frac{a}{b} \right\rfloor \cdot b$$
   We know from the recursive call:
   $$b \cdot x_1 + (a \pmod b) \cdot y_1 = g$$
   Substitute $a \pmod b$:
   $$b \cdot x_1 + \left(a - \left\lfloor \frac{a}{b} \right\rfloor \cdot b\right) \cdot y_1 = g$$
   Regroup by terms of $a$ and $b$:
   $$a \cdot \underbrace{y_1}_{x} + b \cdot \underbrace{\left(x_1 - \left\lfloor \frac{a}{b} \right\rfloor \cdot y_1\right)}_{y} = g$$

Look how clean and symmetrical that is!
* New $x = y_1$
* New $y = x_1 - \lfloor a / b \rfloor \cdot y_1$

Let's trace it back up:
* Frame 2 (Base): returns $(g=5, x=1, y=0)$
* Frame 1 $(a=15, b=5, q=3)$:
  $x = y_1 = 0$
  $y = x_1 - 3 \cdot y_1 = 1 - 3(0) = 1$
  *Check: $15(0) + 5(1) = 5$ [Holds!]*
* Frame 0 $(a=35, b=15, q=2)$:
  $x = y_1 = 1$
  $y = x_1 - 2 \cdot y_1 = 0 - 2(1) = -2$
  *Check: $35(1) + 15(-2) = 35 - 30 = 5$ [Holds!]*

### 🚀 Finding the Modular Inverse in 1 Line
To find $x$ such that $a \cdot x \equiv 1 \pmod m$:
1. Run `auto [g, x, y] = extendedGcd(a, m);`
2. If $g \neq 1$, no inverse exists (they must be coprime).
3. If $g == 1$, return `(x % m + m) % m;` (normalizes negative $x$ to $[0, m-1]$).

---

## 5. Binary GCD (Stein's Algorithm) & Safe LCM Shield

![Diagram 5: Binary GCD & Safe LCM Flashcard](assets/diagram5_binary_gcd_and_lcm_flashcard.svg)

### 🏎️ Stein's Algorithm: GCD at the Speed of Light
On modern x86/ARM CPUs, integer division (`/`) and modulo (`%`) take **20 to 40 clock cycles**, while bit shifts (`>> 1`) and subtractions (`-`) take **1 single cycle**.

In 1967, Josef Stein published the **Binary GCD algorithm**, eliminating all division:
1. **Both Even**: $\gcd(2u, 2v) = 2 \cdot \gcd(u, v)$ (Factor out 2 via bit shift `>> 1`).
2. **One Even, One Odd**: $\gcd(2u, v) = \gcd(u, v)$ (Discard 2, since 2 cannot divide an odd number).
3. **Both Odd**: $\gcd(u, v) = \gcd(|u - v|, \min(u, v))$.
   *Teacher's Secret*: The difference of two odd numbers is **always even**! Thus, the very next operation immediately triggers a fast bit shift!

Using the hardware instruction `__builtin_ctzll` (count trailing zeros), we can extract common powers of 2 in a single instruction.

### 🛡️ The Safe LCM Shield: Divide BEFORE Multiplying!
The mathematical formula for the Least Common Multiple is:
$$\text{lcm}(a, b) = \frac{a \cdot b}{\gcd(a, b)}$$

* **The Rookie Blunder**:
  ```cpp
  return (a * b) / gcd(a, b); // OVERFLOWS!
  ```
  If $a = 10^9$ and $b = 2 \cdot 10^9$, their true LCM is $2 \cdot 10^9$ (fits in standard integer). But $a \cdot b = 2 \cdot 10^{18}$, which explodes signed 32-bit `int` into negative garbage numbers!
* **The Pro Shield**:
  ```cpp
  return (a / gcd(a, b)) * b; // SAFE & CLEAN!
  ```
  Because $\gcd(a, b)$ divides $a$ with **zero remainder**, `a / gcd` is guaranteed to be an integer. Performing division first keeps the intermediate product tiny and completely prevents overflow!

---

## 6. 30-Second Rapid Revision Flashcard Matrix

Review this table on mobile before entering your interview:

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- |
| **1** | **Tile-Fitting Floor** | Floor remainder tile invariance | *"GCD is the largest square tile that cleanly covers an $a \times b$ floor. Remainder $a \pmod b$ preserves the exact same tile size: $\gcd(a, b) = \gcd(b, a \pmod b)$."* |
| **2** | **Modulo Ladder** | Fast logarithmic halving | *"Every two division steps, the primary argument is guaranteed to shrink by at least 50%, bounding runtime to $\mathcal{O}(\log(\min(a, b)))$ with $\mathcal{O}(1)$ space."* |
| **3** | **Fibonacci Staircase** | Lamé's Theorem worst case | *"Consecutive Fibonacci numbers $(F_{k+1}, F_k)$ force quotient 1 at every step, taking the absolute maximum steps. By Lamé's theorem, steps never exceed $5 \times \text{digits}(b)$."* |
| **4** | **Unwinding Carpet** | Bézout's identity $(x, y)$ | *"Extended GCD back-substitutes coefficients from base case $(1, 0)$ via $x = y_1, y = x_1 - \lfloor a/b \rfloor y_1$. Normalizing $x$ modulo $m$ gives the modular multiplicative inverse."* |
| **5** | **Division-First Shield** | Safe LCM overflow protection | *"Always calculate LCM as `(a / gcd(a, b)) * b` rather than multiplying first. This guarantees no intermediate integer overflow."* |

---

## 7. Clean Production C++ Implementation

```cpp
#include <iostream>
#include <tuple>
#include <cmath>

using namespace std;

namespace MathUtils {

    // 1. Standard Iterative Euclidean GCD: O(log(min(a, b))) time, O(1) space
    long long gcd(long long a, long long b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            long long r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    // 2. Safe LCM with Division-First Ordering: Prevents premature overflow
    long long lcm(long long a, long long b) {
        if (a == 0 || b == 0) return 0;
        a = abs(a);
        b = abs(b);
        return (a / gcd(a, b)) * b;
    }

    // 3. Extended Euclidean Algorithm: Computes gcd and Bezout coefficients (x, y)
    // Satisfies: a * x + b * y = gcd(a, b)
    tuple<long long, long long, long long> extendedGcd(long long a, long long b) {
        if (b == 0) {
            return {a >= 0 ? a : -a, a >= 0 ? 1 : -1, 0};
        }
        auto [g, x1, y1] = extendedGcd(b, a % b);
        long long x = y1;
        long long y = x1 - (a / b) * y1;
        return {g, x, y};
    }

    // 4. Modular Multiplicative Inverse: Finds x such that (a * x) % m == 1
    long long modInverse(long long a, long long m) {
        auto [g, x, y] = extendedGcd(a, m);
        if (g != 1) return -1; // Inverse exists if and only if a and m are coprime
        return (x % m + m) % m; // Normalize to [0, m - 1]
    }

} // namespace MathUtils
```

---

*Keep this guide bookmarked for your interview revisions! Up next in Maths: Prime Factorization, Sieve of Eratosthenes, and Modular Exponentiation.*
