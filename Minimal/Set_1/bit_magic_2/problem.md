# Bit Magic II (Bitwise Operations Toolkit)

## Problem Summary & Core Pattern
- **Problem**: Implement a suite of essential 64-bit integer bitwise utility functions:
  1. Print 64-bit binary representation.
  2. Find Most Significant Bit (`MSB`).
  3. Find Rightmost Set Bit (`RSB` / LSB index).
  4. Check if a number is a Power of 2.
  5. Find the largest Power of 2 Divisor (`num & -num`).
  6. Compute the smallest Power of 2 $\ge N$ (Next Power of 2).
- **Core Pattern**: **Bitwise Arithmetic & Hardware Intrinsics**. Leveraging bit properties (`n & -n`, `n & (n - 1)`, bit-smearing, and intrinsics like `__builtin_clzll` and `__builtin_ctzll`) to execute operations in $\mathcal{O}(1)$ constant hardware time.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Geohash Cell Rescaling & Bitmasks)**: "Uber's location service partitions spatial map coordinates using H3 hierarchical spatial indexing. Given a 64-bit cell ID, extract the highest active resolution level (MSB), isolate the lowest active tile sub-mask (RSB), and round up memory buffer allocation to the next power of 2."
- 🏢 **Meta (Dynamic Ring Buffer Allocation)**: "Meta's real-time messaging pipeline maintains circular queues for incoming message streams. To ensure fast bitwise modulo operations (`index & (capacity - 1)`), compute the smallest power-of-2 capacity $\ge N$ for any arbitrary payload size $N$."
- 🔍 **Google (Memory Allocator & Slab Management)**: "Google's TCMalloc slab allocator needs to identify the largest power-of-2 chunk size dividing an allocation request size $N$ (`num & -num`) to determine alignment and eliminate internal fragmentation."
- 📦 **Amazon (Bitmask Permission Tracing & Hardware Acceleration)**: "Amazon Security Services manages permission bitsets across 64 security roles. Write constant-time $\mathcal{O}(1)$ utilities to inspect active high-priority bits (MSB), lowest permission flags (RSB), and validate power-of-2 role masks."

---

## Key Edge Cases to Speak Out Loud
- **Zero Input (`N = 0`)**: `MSB` and `RSB` have no set bits (return `-1`); `power_of_2(0)` returns `false`; `__builtin_clzll(0)` is Undefined Behavior (UB) and must be guarded.
- **Negative Numbers (`N < 0`)**: Sign bit is set at index 63 (`MSB = 63` in 2's complement). `N & -N` still correctly isolates the lowest set bit.
- **Power of 2 Inputs (`N = 1, 2, 4, 8, 16 ...`)**: `smallest_2_k_number_greater_than_n(N)` should return $N$ itself.
- **Max 64-bit Boundary (`N = 2^62` or `2^63 - 1`)**: Shifting `1LL << 63` sets the sign bit; shifting by $\ge 64$ is Undefined Behavior in C++.
- **$N = 1$**: $2^0 = 1$ is a valid power of 2; verify boundary checks for $N \le 1$.

---

## Follow-up Questions (Round 2)
1. **Constant-Time $\mathcal{O}(1)$ Execution**: "How do you eliminate bit-scanning `for` loops to execute `MSB` and `RSB` in single CPU instructions?"
   - *Answer*: Use GCC intrinsics `__builtin_clzll` (Count Leading Zeros $\to$ `MSB = 63 - __builtin_clzll(n)`) and `__builtin_ctzll` (Count Trailing Zeros $\to$ `RSB = __builtin_ctzll(n)`).
2. **Next Power of 2 via Bit Smearing**: "How do you round up $N$ to the next power of 2 in $\mathcal{O}(1)$ without loops or intrinsics?"
   - *Answer*: Bit-smearing trick: `n--; n |= n >> 1; n |= n >> 2; n |= n >> 4; n |= n >> 8; n |= n >> 16; n |= n >> 32; return n + 1;`.
3. **Brian Kernighan's Algorithm**: "How do you count set bits in time proportional only to the number of set bits?"
   - *Answer*: Repeatedly clear LSB using `n &= (n - 1)` in a `while (n)` loop.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does `n & -n` isolate the rightmost set bit?**
  - *A*: In 2's complement, `-n = ~n + 1`. Inverting `n` flips all bits. Adding `1` ripples through trailing zeros up to and including the lowest set bit (flipping it back to `1`), while all higher bits remain inverted. Thus, `n & (~n + 1)` isolates the LSB bit mask.
- **Q: Why is `(n & (n - 1)) == 0` the optimal power-of-2 check?**
  - *A*: A power of 2 has exactly one set bit (`1000_2`). Subtracting `1` flips that set bit to `0` and all trailing zeros to `1` (`0111_2`). Bitwise ANDing them yields `0`.
- **Q: What is the risk of using `1 << bit` instead of `1LL << bit`?**
  - *A*: In C++, `1` is a 32-bit signed integer literal. Shifting `1 << 35` causes 32-bit integer overflow and undefined behavior. `1LL` ensures 64-bit literal promotion.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Bitwise Tricks & Intrinsics ($\mathcal{O}(1)$ Optimal)
```cpp
int msbO1(unsigned long long n) {
    if (n == 0) return -1;
    return 63 - __builtin_clzll(n);
}

int rsbO1(unsigned long long n) {
    if (n == 0) return -1;
    return __builtin_ctzll(n);
}

bool isPowerOfTwoO1(unsigned long long n) {
    return n > 0 && (n & (n - 1)) == 0;
}

unsigned long long nextPowerOfTwo(unsigned long long n) {
    if (n <= 1) return 1;
    n--;
    n |= n >> 1; n |= n >> 2; n |= n >> 4;
    n |= n >> 8; n |= n >> 16; n |= n >> 32;
    return n + 1;
}
```

### Approach 2: Linear Bit Loop (Naive)
```cpp
int msbLoop(long long n) {
    if (n <= 0) return (n == 0 ? -1 : 63);
    for (int bit = 63; bit >= 0; bit--) {
        if (n & (1LL << bit)) return bit;
    }
    return -1;
}
```

### Trade-off Comparison Matrix
| Operation | Loop Approach | Bit-Trick / Intrinsic | Time | Space | Best Use Case |
|---|---|---|---|---|---|
| **MSB** | `for(63..0)` scan | `63 - __builtin_clzll(n)` | $\mathcal{O}(1)$ vs $\mathcal{O}(64)$ | $\mathcal{O}(1)$ | Real-time system / H3 spatial indexing |
| **RSB (LSB)** | Loop / `msb(n^(n-1))` | `__builtin_ctzll(n)` / `n & -n` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Fenwick Tree (BIT) operations |
| **Power of 2** | Bit count loop | `(n > 0) && !(n & (n - 1))` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Ring buffer capacity validation |
| **Next Power of 2** | `1LL << (msb + 1)` | Bit Smearing (`n |= n >> k`) | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Dynamic array / Hash table sizing |

---

## Pitfalls & Code Bugs to Avoid
1. **Undefined Behavior on Zero Input with Builtins**: Calling `__builtin_clzll(0)` or `__builtin_ctzll(0)` yields undefined behavior. Always check `if (n == 0)` first.
2. **Missing `1LL` Suffix**: Using `1 << bit` instead of `1LL << bit` leads to 32-bit signed overflow for `bit >= 31`.
3. **Shift Out of Bounds ($\ge 64$)**: Shifting by 64 bits or more causes hardware-level undefined behavior in C++.
4. **Signed Right Shift**: Right-shifting negative signed integers performs arithmetic shift (sign extension), filling top bits with `1`s instead of `0`s. Use `unsigned long long` for bit manipulation.

---

## Time & Space Complexity
- **Time Complexity**:
  - Loop Implementation: $\mathcal{O}(64) = \mathcal{O}(1)$ scalar operations.
  - Intrinsics / Bit-Smearing: $\mathcal{O}(1)$ single hardware instruction (`BSR` / `LZCNT` / `TZCNT`).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
