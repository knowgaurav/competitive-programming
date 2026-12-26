# Tricky Sum (Sum of Two Integers Without `+` or `-`)

## Problem Summary & Core Pattern
- **Problem**: Calculate the sum of two 32-bit signed integers $A$ and $B$ without using arithmetic operators `+` or `-`.
- **Core Pattern**: **Bitwise Full-Adder / Half-Adder Simulation (XOR & AND Carry)**. Binary addition of two numbers separates into two components:
  1. `a ^ b`: computes the sum of bits without carry (Half-Adder Sum).
  2. `(a & b) << 1`: isolates the carry bits and shifts them to the next significant bit.
  Repeating this until carry becomes 0 yields the exact sum in $\mathcal{O}(1)$ time.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Embedded Telematics Bitwise ALU)**: "Uber's hardware telematics unit runs on an ultra-constrained microcontroller where arithmetic addition circuitry is disabled for low-power fault tolerance. Implement an integer accumulator using only bitwise logical gates (AND, OR, XOR, shifts)."
- 🏢 **Meta (GPU Shader Instruction Emulation)**: "Meta's graphics and VR engine compiles low-level shader routines for hardware architectures lacking direct signed 32-bit addition instructions. Emulate full addition using hardware bitwise primitives."
- 🔍 **Google (Custom Silicon TPU ALU Design)**: "Google TPU hardware designers simulate hardware ripple-carry adders in software. Implement integer addition without high-level arithmetic operators to verify digital circuit logic."
- 📦 **Amazon (Warehouse Sensor Delta Register Accumulation)**: "Amazon Robotics microcontroller reads 32-bit sensor delta registers. Compute total displacement without using high-level arithmetic operators in firmware."

---

## Key Edge Cases to Speak Out Loud
- **Negative Numbers (2's Complement)**: One or both operands are negative (e.g., $A = -5, B = 3$). Bitwise logic naturally handles 2's complement when operands are cast to `unsigned int`.
- **Opposites ($A = -B$)**: Sum results in `0`.
- **Zero Operand ($A = 0$ or $B = 0$)**: Immediate return of the other operand without entering loops.
- **Integer Overflow Boundaries ($A = \text{INT\_MAX}, B = 1$)**: In signed integer arithmetic, overflow is undefined; casting to `unsigned int` wraps deterministically modulo $2^{32}$.
- **Carry Propagation to Bit 31**: Left shifting bit 31 into bit 32 naturally gets masked out in 32-bit registers.

---

## Follow-up Questions (Round 2)
1. **How do you implement Subtraction ($A - B$) without `-`?**
   - *Answer*: Since $A - B = A + (-B)$ and in 2's complement $-B = \sim B + 1$, compute subtraction using `bitwiseAdd(A, bitwiseAdd(~B, 1))`.
2. **How do you implement Multiplication ($A \times B$) without `*`?**
   - *Answer*: Russian Peasant Multiplication: repeatedly check the lowest bit of $B$ (`if (B & 1) res = bitwiseAdd(res, A)`), shift $A \ll 1$, and shift $B \gg 1$.
3. **How do you implement Division ($A / B$) without `/`?**
   - *Answer*: Bit-shifting subtraction: find the largest shift $k$ such that $(B \ll k) \le A$, subtract $B \ll k$ from $A$, and accumulate $1 \ll k$ into the quotient.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does `(a & b) << 1` cause Undefined Behavior (UB) if `a` and `b` are signed `int`?**
  - *A*: In C++, left-shifting a signed integer where the sign bit changes or shifting a negative number is undefined behavior. Casting to `unsigned int` guarantees modular arithmetic modulo $2^{32}$.
- **Q: What is the maximum number of iterations in the `while (b != 0)` loop?**
  - *A*: At most 32 iterations, because in each step the carry bit is shifted left by at least 1 position. After 32 shifts, all carry bits have propagated past bit 31 and `b` becomes 0.
- **Q: How does this simulate digital logic hardware?**
  - *A*: `a ^ b` represents a Half-Adder Sum ($S = A \oplus B$), and `(a & b) << 1` represents Carry generation ($C_{out} = A \land B$). Cascading them produces a Full Ripple-Carry Adder.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Iterative Carry Propagation ($\mathcal{O}(1)$ Loop - Optimal)
```cpp
int getSum(int A, int B) {
    unsigned a = static_cast<unsigned>(A);
    unsigned b = static_cast<unsigned>(B);
    while (b != 0) {
        unsigned carry = (a & b) << 1;
        a = a ^ b;
        b = carry;
    }
    return static_cast<int32_t>(a);
}
```

### Approach 2: Bit-by-Bit 32-Mask Full Adder Simulation ($\mathcal{O}(32)$ Loop)
```cpp
int bitByBitAdd(int A, int B) {
    unsigned a = static_cast<unsigned>(A);
    unsigned b = static_cast<unsigned>(B);
    unsigned res = 0, carry = 0;

    for (int i = 0; i < 32; i++) {
        unsigned mask = 1u << i;
        if ((a & mask) && (b & mask)) {
            if (carry) res |= mask;
            else carry = 1;
        } else if ((a & mask) || (b & mask)) {
            if (!carry) res |= mask;
        } else if (carry) {
            res |= mask;
            carry = 0;
        }
    }
    return static_cast<int32_t>(res);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Negative Numbers? | Best Use Case |
|---|---|---|---|---|
| **Iterative Carry (`^` & `& << 1`)** | $\mathcal{O}(1)$ ($\le 32$ iters) | $\mathcal{O}(1)$ | Yes (with `unsigned` cast) | **Optimal / FAANG Standard**: Cleanest, fastest |
| **Bit-by-Bit 32-Mask Loop** | $\mathcal{O}(1)$ (exactly 32 iters) | $\mathcal{O}(1)$ | Yes | Hardware logic emulation / explicit carry tracing |
| **Recursive Carry** | $\mathcal{O}(1)$ ($\le 32$ frames) | $\mathcal{O}(1)$ call stack | Yes | Functional style |

---

## Pitfalls & Code Bugs to Avoid
1. **Signed Left-Shift Overflow**: `(a & b) << 1` on signed negative values causes UB / compiler sanitizer crashes. Always cast to `unsigned int`.
2. **Looping 31 bits instead of 32 bits**: In bit-by-bit masks, looping `i < 31` misses the sign bit (bit 31), corrupting negative numbers. Must loop all `32` bits (`0` to `31`).
3. **Operator Precedence Confusion**: `(A & (1 << i))` vs `A & 1 << i`. Bitwise `&` has lower precedence than `<<` and comparison operators `==`, requiring strict parentheses.
4. **Neglecting Carry on Last Bit**: Ensure that carry propagating past bit 31 is safely discarded (natural in 32-bit unsigned types).

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(1)$ constant time (at most 32 bitwise iterations for 32-bit integers).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
