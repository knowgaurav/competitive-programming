# Reverse Bits

## Problem Summary & Core Pattern
- **Problem**: Given a 32-bit unsigned integer $N$, reverse its binary bits and return the resulting 32-bit unsigned integer.
- **Core Pattern**: **Bit Manipulation (Bitwise Shift & Masking / Divide-and-Conquer Swapping)**.

---

## FAANG Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Driver Dispatch Beacon ID Encoding)**: "In Uber's low-power telemetry system, device IDs are transmitted over narrow RF bands with reversed bit significance. Given an incoming 32-bit hardware identifier `N`, reverse its bit representation to restore the normalized dispatch device ID."
- 🏢 **Meta (Facebook Media Packet Header Translation)**: "When transcoding legacy binary image headers for fast SIMD processing, endianness/bit-order must be flipped across 32-bit words. Write an in-place bit-reversal module for 32-bit bitmasks."
- 🔍 **Google (Bit-Reversal Permutation in FFT)**: "Implement a bit-reversal routine used to reorder input arrays for parallel Fast Fourier Transform (FFT) butterfly computations on 32-bit index registers."
- 📦 **Amazon (Ad Category Bitmask Index Hash Inversion)**: "To optimize ad campaign index lookup distribution in memory, invert the bit polarity and order of a 32-bit target ad classification bitmask."

---

## Key Edge Cases to Speak Out Loud
- **All Zeros ($N = 0$)**: Binary `00000000 00000000 00000000 00000000`. Output should be `0`.
- **All Ones ($N = 4294967295 = 2^{32}-1$)**: Binary `11111111 11111111 11111111 11111111`. Output should be `4294967295`.
- **Single Bit at LSB ($N = 1$)**: Binary `00...0001`. Reversed becomes `10...0000` ($2^{31} = 2147483648$).
- **Single Bit at MSB ($N = 2^{31}$)**: Binary `10...0000`. Reversed becomes `00...0001` ($1$).
- **Alternating Bits ($N = \text{0x55555555}$ or $\text{0xAAAAAAAA}$)**: Bit pattern `0101...0101` reverses to `1010...1010`.

---

## Follow-up Questions (Round 2)
1. **Function Called Repeatedly ($10^7$ times / High-Throughput Streaming)**: "If this function is called billions of times in a real-time system, how can you optimize execution time?"
   - *Answer*: Precompute a 256-entry Lookup Table (LUT) caching 8-bit reversed values in memory. Reversing a 32-bit integer then takes 4 table lookups: `(lut[n & 0xFF] << 24) | (lut[(n >> 8) & 0xFF] << 16) | (lut[(n >> 16) & 0xFF] << 8) | lut[(n >> 24) & 0xFF]`. Time drops to $\mathcal{O}(1)$ with minimal memory footprint (256 bytes).
2. **Constant Time Swapping without Loops ($\mathcal{O}(1)$ Parallel Bitwise Swaps)**: "Can you reverse bits in $\mathcal{O}(1)$ time without a 32-iteration loop or external memory?"
   - *Answer*: Use parallel divide-and-conquer bitwise swapping: swap adjacent 16-bit blocks, then 8-bit, 4-bit, 2-bit, and 1-bit nibble pairs using bitmasks (`0x0000FFFF`, `0x00FF00FF`, `0x0F0F0F0F`, `0x33333333`, `0x55555555`).
3. **Variable Bit Length ($K$-bit integer)**: "What if the integer bit-width $K$ is configurable (e.g. 64-bit or 16-bit)?"
   - *Answer*: Parameterize loop iterations to $K$, or scale the divide-and-conquer mask hierarchy to $\log_2 K$ steps.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we use `uint32_t` instead of signed `int` for bit manipulation?**
  - *A*: Signed right-shift (`>>`) on negative signed integers performs an arithmetic right-shift (filling high bits with `1`s), whereas bit reversal requires logical right-shift (filling high bits with `0`s), which is guaranteed by unsigned integer types (`uint32_t`).
- **Q: What is the time complexity difference between Bit-by-Bit loop vs Divide-and-Conquer / LUT approach?**
  - *A*: Bit-by-bit loop takes 32 iterations ($\mathcal{O}(32)$ ops). Divide-and-conquer takes 5 mask-and-shift operations ($\mathcal{O}(5)$ ops). LUT lookup takes 4 array accesses ($\mathcal{O}(4)$ ops).
- **Q: How does modern compiler/hardware optimize bit reversal?**
  - *A*: Modern compilers and CPU architectures support native instructions (e.g. `rbit` in ARM or compiler intrinsic `__builtin_bitreverse32` in GCC/Clang) that execute bit reversal in a single clock cycle.

---

## Alternative Solutions & Trade-off Matrix

### Approach 1: Bit-by-Bit Loop (Standard Iterative)
```cpp
uint32_t reverseBitsIterative(uint32_t n) {
    uint32_t res = 0;
    for (int i = 0; i < 32; i++) {
        res = (res << 1) | (n & 1);
        n >>= 1;
    }
    return res;
}
```

### Approach 2: Divide & Conquer Bitwise Swapping ($\mathcal{O}(1)$ Masking)
```cpp
uint32_t reverseBitsParallel(uint32_t n) {
    n = ((n & 0xffff0000) >> 16) | ((n & 0x0000ffff) << 16);
    n = ((n & 0xff00ff00) >> 8)  | ((n & 0x00ff00ff) << 8);
    n = ((n & 0xf0f0f0f0) >> 4)  | ((n & 0x0f0f0f0f) << 4);
    n = ((n & 0xcccccccc) >> 2)  | ((n & 0x33333333) << 2);
    n = ((n & 0xaaaaaaaa) >> 1)  | ((n & 0x55555555) << 1);
    return n;
}
```

### Approach 3: Byte-Level Lookup Table (LUT Optimized for Multi-call)
```cpp
static uint8_t LUT[256];
static bool initialized = false;

void initLUT() {
    for (int i = 0; i < 256; i++) {
        uint8_t rev = 0, val = i;
        for (int b = 0; b < 8; b++) {
            rev = (rev << 1) | (val & 1);
            val >>= 1;
        }
        LUT[i] = rev;
    }
    initialized = true;
}

uint32_t reverseBitsLUT(uint32_t n) {
    if (!initialized) initLUT();
    return ((uint32_t)LUT[n & 0xff] << 24) |
           ((uint32_t)LUT[(n >> 8) & 0xff] << 16) |
           ((uint32_t)LUT[(n >> 16) & 0xff] << 8) |
           ((uint32_t)LUT[(n >> 24) & 0xff]);
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Precomputation | Best Use Case |
|---|---|---|---|---|
| **Bit-by-Bit Loop** | $\mathcal{O}(32) \approx \mathcal{O}(1)$ | $\mathcal{O}(1)$ | None | Standard single-call implementation |
| **Divide & Conquer Swapping** | $\mathcal{O}(1)$ (5 bitwise ops) | $\mathcal{O}(1)$ | None | Memory-constrained zero-table optimal |
| **Byte LUT (8-bit Table)** | $\mathcal{O}(1)$ (4 lookups) | $\mathcal{O}(256 \text{ bytes})$ | $\mathcal{O}(256)$ initial step | High-throughput streaming calls |
| **Hardware Intrinsic (`rbit`)** | $\mathcal{O}(1)$ (1 instruction) | $\mathcal{O}(1)$ | None | Production performance-critical |

---

## Pitfalls & Code Bugs to Avoid
1. **Signed Integer Shift Bug**: Shifting a signed `int` right when MSB is `1` fills high bits with `1`s (arithmetic right shift), introducing unexpected negative behavior or endless bit accumulation. Always cast/use `uint32_t`.
2. **Shifting Beyond Bit-Width**: Performing `n >> 32` or `res << 32` triggers Undefined Behavior (UB) in C/C++.
3. **Truncating Fixed Width**: Terminating loop early when `n == 0` misses trailing zero padding required for a full 32-bit reversal.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(1)$ fixed 32 iterations (or 5 operations in parallel swap / 4 lookups in LUT).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
