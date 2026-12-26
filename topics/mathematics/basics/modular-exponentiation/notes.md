---
title: Modular Exponentiation & Matrix Exponentiation — Teacher's Visual Masterclass
aliases:
- Modular Exponentiation Notes
- Binary Exponentiation Notes
- Matrix Exponentiation Notes
type: support
topic: maths
patterns:
- modular_exponentiation
- binary_exponentiation
- matrix_exponentiation
tags:
- dsa/type/support
- dsa/topic/maths
- dsa/pattern/modular_exponentiation
parent_problem: '[[topics/mathematics/basics/modular-exponentiation/problem]]'
note_read_min: 15
estimate_basis: Visual squaring ladder trace, bit shift register machine, overflow cliff protection, Fermat modular clock cycle, and matrix squaring pipeline
---

# Modular Exponentiation & Matrix Exponentiation — Teacher's Visual Masterclass

[Modular Exponentiation](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Bitwise Exponent Halving & Repeated Squaring  
> **Difficulty**: Fundamental to Senior Escalation  
> **Target Companies**: Uber, Meta, Google, Amazon, Apple, Microsoft  

---

## 👨‍🏫 A Quick Note From Your Mentor

*Welcome! Picture standing in front of our whiteboard together.*

*If someone asks you to calculate $3^{13}$, the instinctive brute-force reaction is to multiply 3 by itself 13 times: $3 \times 3 \times 3 \times \dots \times 3$. That feels manageable for 13, but what if they ask for $3^{1,000,000,000}$? Your computer would freeze for minutes, and for $3^{10^{18}}$, it would take over 31 years!*

*Here is the central philosophical breakthrough of binary exponentiation:*
> **Don't climb the mountain one single pebble at a time—double your altitude at every single step!**

*Because every number can be written as a sum of powers of two (binary), we only ever need to compute $A^1, A^2, A^4, A^8, A^{16} \dots$ by repeatedly squaring our current value. In just 4 squarings, we can reach $A^{16}$. In 60 squarings, we can reach numbers larger than all the atoms in the universe!*

*Let's break down the squaring ladder, the bit-register machine, 64-bit overflow prevention, Fermat's modular clock, and matrix exponentiation together step by step below!*

---

## 1. The Squaring Ladder: Iterative Binary Exponentiation

![Diagram 1: Binary Exponentiation Squaring Ladder](assets/diagram1_binary_exponentiation_ladder.svg)

### 🪜 Walking the Ladder: $3^{13} \pmod{1000}$
Look at **Diagram 1**, where we trace the calculation of $3^{13} \pmod{1000} = 323$.

First, let's write 13 in binary:
$$13 = 8 + 4 + 1 = (1101)_2$$
This tells us:
$$3^{13} = 3^8 \times 3^4 \times 3^1$$
Notice that $3^2$ is missing because bit 1 is $0$!

Let's watch the two synchronized tracks on our whiteboard:
1. **Track A (The Squaring Ladder - Base)**:
   - **Step 0 ($2^0 = 1$)**: Base $= 3^1 = 3$. Bit is **1** (Active!) $\to$ Multiply accumulator: $\text{acc} = 1 \times 3 = 3$.
   - **Step 1 ($2^1 = 2$)**: Base $= 3^2 = 9$. Bit is **0** (Inactive!) $\to$ Skip accumulator! $\text{acc}$ remains $3$.
   - **Step 2 ($2^2 = 4$)**: Base $= 3^4 = 81$. Bit is **1** (Active!) $\to$ Multiply accumulator: $\text{acc} = 3 \times 81 = 243$.
   - **Step 3 ($2^3 = 8$)**: Base $= 3^8 = 6561 \equiv 561 \pmod{1000}$. Bit is **1** (Active!) $\to$ Multiply accumulator:
     $$\text{acc} = (243 \times 561) \pmod{1000} = 136323 \pmod{1000} = \mathbf{323}$$

* **Total Cost**: Only **4 base squarings** and **3 accumulator multiplications** = 7 operations total, instead of 13!
* For an exponent of $10^{18}$, binary exponentiation finishes in **60 operations** instead of $10^{18}$!

---

## 2. The Bit Register Machine: Why `exp & 1` and `exp >>= 1` Work

![Diagram 2: Bit Decomposition Shift Register](assets/diagram2_bit_decomposition_squaring.svg)

### ⚙️ How the CPU Executes the Loop
Look at **Diagram 2**. Inside your computer's CPU, the exponent integer $B = 13$ sits inside a hardware register as raw bits:
`[ 0 0 0 0 1 1 0 1 ]`

Notice how each line of our C++ loop operates directly on these bits:
```cpp
while (exp > 0) {
    if (exp & 1) result = (result * base) % mod; // 1. Test lowest bit
    base = (base * base) % mod;                 // 2. Square the base
    exp >>= 1;                                  // 3. Shift bits right
}
```

1. **`exp & 1` (The Parity Probe)**:
   - Performs a bitwise AND with `1`.
   - If the lowest bit is `1`, `exp` is odd $\implies$ this power of 2 contributes to our final answer.
   - *Pro-Tip*: `(exp & 1)` is 3x faster than `(exp % 2 != 0)` because it requires zero arithmetic division circuitry!

2. **`exp >>= 1` (The Right Shift)**:
   - Slides all bits in the register one position to the right.
   - The old lowest bit is discarded, and the next power of 2 becomes the new lowest bit.
   - Equivalent to integer division by 2 (`exp / 2`), but executes in a single clock cycle!

* **Termination**: When all high bits have shifted out (`exp == 0`), the loop halts cleanly with zero redundant iterations!

---

## 3. The 64-Bit Overflow Cliff & The Safety Shield

![Diagram 3: 64-Bit Overflow Cliff & Modulo Safety Shield](assets/diagram3_modulo_multiplication_overflow.svg)

### ⚠️ The Multiplicative Overflow Danger
Look at **Diagram 3**. In C++, a signed 64-bit `long long` has a maximum limit of:
$$2^{63} - 1 \approx 9.22 \times 10^{18}$$

Suppose an interviewer sets the modulus to $M = 10^{14}$ or $10^{18}$:
- Your `base` variable will be smaller than $M$ (e.g., $\text{base} \approx 10^{14}$).
- But look what happens when you square it:
  $$\text{base} \times \text{base} \approx 10^{14} \times 10^{14} = \mathbf{10^{28}}$$
- Because $10^{28} \gg 9.22 \times 10^{18}$, the 64-bit integer overflows into **negative garbage numbers**, producing completely wrong remainders!

### 🛡️ The Two Production Shields

1. **Shield 1: `__int128` Casting (GCC & Clang Standard)**:
   Modern 64-bit compilers provide a 128-bit integer type capable of holding numbers up to $3.4 \times 10^{38}$:
   ```cpp
   result = (__int128)result * base % mod;
   base = (__int128)base * base % mod;
   ```
   - *Why it's elite*: Generates zero overhead, compiles into standard 64-bit paired CPU registers (`RDX:RAX`), and runs in 1 clock cycle.

2. **Shield 2: Russian Peasant Binary Multiplication (`safeMultiplyMod`)**:
   If you are on an embedded platform or MSVC without `__int128`, decompose multiplication into **modular addition**:
   ```cpp
   long long safeMultiplyMod(long long a, long long b, long long mod) {
       long long res = 0;
       a %= mod;
       while (b > 0) {
           if (b & 1) res = (res + a) % mod;
           a = (a + a) % mod;
           b >>= 1;
       }
       return res;
   }
   ```
   - Since $a < \text{mod}$, $(a + a) < 2 \times \text{mod} < 2 \times 10^{18} < 2^{63} - 1$.
   - **Zero overflow is mathematically guaranteed!**

---

## 4. Fermat's Little Theorem: The Modular Clock Cycle

![Diagram 4: Fermat's Little Theorem Modular Clock](assets/diagram4_fermat_little_theorem_cycle.svg)

### 🔄 The Cyclic Clock of Powers
Look at **Diagram 4**. In 1640, Pierre de Fermat proved that if $p$ is a prime number, multiplying any integer $a$ (where $\gcd(a, p) = 1$) by itself repeatedly forms a **closed cyclical orbit** modulo $p$:
$$a^{p - 1} \equiv 1 \pmod p$$

Look at our radial wheel for $a = 3$ and prime $p = 7$:
- $3^0 \equiv 1$
- $3^1 \equiv 3$
- $3^2 \equiv 2$
- $3^3 \equiv 6$
- $3^4 \equiv 4$
- $3^5 \equiv 5$
- $3^6 \equiv 1$ $\to$ **Complete 360° rotation back to 1!**

### 🎯 The Modular Multiplicative Inverse ($a^{-1}$)
In regular math, dividing by 3 means multiplying by $\frac{1}{3}$. But in modular arithmetic, fractions do not exist!
Instead, we want a whole integer $X$ such that:
$$(a \times X) \equiv 1 \pmod p$$
$X$ is called the **Modular Multiplicative Inverse**, written as $a^{-1}$.

Look how easily Fermat's equation unlocks this:
$$a^{p - 1} \equiv 1 \implies a \times [a^{p - 2}] \equiv 1 \pmod p$$
Therefore:
$$\mathbf{a^{-1} \equiv a^{p - 2} \pmod p}$$

* **Example**: Inverse of $3 \pmod 7$:
  $$3^{-1} \equiv 3^{7 - 2} = 3^5 = 243 \equiv \mathbf{5} \pmod 7$$
  *Verification*: $(3 \times 5) \pmod 7 = 15 \pmod 7 = \mathbf{1}$!
* We can compute the inverse of any number in $\mathcal{O}(\log p)$ using our existing `power(a, p - 2, p)` function!

---

## 5. Matrix Exponentiation: $\mathcal{O}(\log N)$ Linear Recurrences

![Diagram 5: Matrix Exponentiation Grid](assets/diagram5_matrix_exponentiation_grid.svg)

### 📈 Scaling Fibonacci to $N = 10^{18}$
Look at **Diagram 5**. Suppose an interviewer asks for the $10^{18}$-th Fibonacci number modulo $10^9 + 7$.
Dynamic programming takes $\mathcal{O}(N)$ time, which crashes on $10^{18}$.

We rewrite the recurrence $F(n) = F(n-1) + F(n-2)$ into matrix form:
$$\begin{bmatrix} F_{n+1} \\ F_n \end{bmatrix} = \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix} \begin{bmatrix} F_n \\ F_{n-1} \end{bmatrix}$$
By repeated substitution:
$$\begin{bmatrix} F_{n+1} & F_n \\ F_n & F_{n-1} \end{bmatrix} = \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix}^n$$

Instead of computing $n$ matrix multiplications, we apply **Binary Exponentiation on the Matrix**!
- $M^1 \to M^2 \to M^4 \to M^8 \dots$
- For a $2 \times 2$ matrix, multiplying two matrices takes $2^3 = 8$ scalar operations.
- For $N = 10^{18}$: $\approx 60 \text{ matrix squarings} \times 8 \text{ ops} \approx \mathbf{480 \text{ operations total}}$!
- Computes in **0.0001 seconds** in C++!

---

## 6. 30-Second Rapid Revision Flashcard Matrix

Review this table on mobile before entering your interview:

| # | Technique | Core Invariant / Mechanism | Time Complexity | Auxiliary Space |
| :-: | :--- | :--- | :---: | :---: |
| **1** | **Iterative Binary Exponentiation** | Repeated base squaring: `exp >>= 1`, `base = (base * base) % m` | $\mathcal{O}(\log B)$ | $\mathcal{O}(1)$ |
| **2** | **Parity Probe** | `(exp & 1)` tests lowest bit; multiplies into accumulator | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| **3** | **Overflow Shield** | Cast `(__int128)` for moduli $> 2^{31}-1$ to prevent 64-bit overflow | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| **4** | **Fermat Modular Inverse** | $a^{-1} \equiv a^{p-2} \pmod p$ computes division/negative exponents | $\mathcal{O}(\log p)$ | $\mathcal{O}(1)$ |
| **5** | **Matrix Exponentiation** | Exponentiates transition matrix $M^N$ for linear recurrences | $\mathcal{O}(D^3 \log N)$ | $\mathcal{O}(D^2)$ |

---

## 7. Clean Production C++ Implementations

```cpp
#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

namespace ModuloMath {

    // 1. Standard Iterative Binary Exponentiation in O(log exp)
    long long power(long long base, long long exp, long long mod) {
        if (mod == 1) return 0;
        long long result = 1;
        base %= mod;
        if (base < 0) base += mod;

        while (exp > 0) {
            if (exp & 1) {
                result = (__int128)result * base % mod;
            }
            base = (__int128)base * base % mod;
            exp >>= 1;
        }
        return result;
    }

    // 2. Modular Inverse via Fermat's Little Theorem: a^(p-2) % p
    long long modInverse(long long a, long long primeMod) {
        return power(a, primeMod - 2, primeMod);
    }

    // 3. Handling Negative Exponents: a^(-k) % p
    long long powerWithNegative(long long base, long long exp, long long primeMod) {
        if (exp < 0) {
            long long invBase = modInverse(base, primeMod);
            return power(invBase, -exp, primeMod);
        }
        return power(base, exp, primeMod);
    }

    // 4. Matrix Exponentiation for O(log N) Fibonacci
    struct Matrix2x2 {
        long long mat[2][2];
        Matrix2x2() {
            mat[0][0] = 0; mat[0][1] = 0;
            mat[1][0] = 0; mat[1][1] = 0;
        }
        static Matrix2x2 identity() {
            Matrix2x2 id;
            id.mat[0][0] = 1; id.mat[1][1] = 1;
            return id;
        }
        Matrix2x2 multiply(const Matrix2x2& o, long long m) const {
            Matrix2x2 res;
            for (int r = 0; r < 2; ++r) {
                for (int c = 0; c < 2; ++c) {
                    for (int k = 0; k < 2; ++k) {
                        res.mat[r][c] = (res.mat[r][c] + (__int128)mat[r][k] * o.mat[k][c]) % m;
                    }
                }
            }
            return res;
        }
    };

    long long getFibonacci(long long n, long long mod) {
        if (n == 0) return 0;
        if (n == 1) return 1 % mod;

        Matrix2x2 t;
        t.mat[0][0] = 1; t.mat[0][1] = 1;
        t.mat[1][0] = 1; t.mat[1][1] = 0;

        Matrix2x2 res = Matrix2x2::identity();
        long long exp = n - 1;
        while (exp > 0) {
            if (exp & 1) res = res.multiply(t, mod);
            t = t.multiply(t, mod);
            exp >>= 1;
        }
        return res.mat[0][0] % mod;
    }
}
```
