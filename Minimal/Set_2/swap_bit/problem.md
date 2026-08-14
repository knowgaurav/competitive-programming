# Swap All Odd and Even Bits

## Problem Summary & Core Pattern
- **Problem**: Given an unsigned 32-bit integer $N$, swap all even-indexed bits with odd-indexed bits (i.e. bit 0 swaps with bit 1, bit 2 swaps with bit 3, etc.).
- **Core Pattern**: **Bit Manipulation (Bitwise Masking & Bit Shifting)** using constant hexadecimal masks `0x55555555` and `0xAAAAAAAA`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Pairwise Driver-Rider State Interchanging)**: "In Uber's real-time dispatch state register, odd bit positions represent driver availability flags and even bit positions represent rider matching signals. Transpose all driver and rider flag pairs in $\mathcal{O}(1)$ time before passing state vectors into dispatch algorithms."
- 🏢 **Meta (Packed Bitmask Experiment Transposition)**: "A telemetry service packs 32 A/B testing flags into a 32-bit unsigned integer, where each pair $(2i, 2i+1)$ holds variant control and treatment bits. Swap all control/treatment bit pairs in a single CPU instruction without loop iteration."
- 🔍 **Google (Hardware Register Permutation / Crypto P-Box)**: "In a low-level network protocol layer, data frames undergo pairwise bit permutation (P-box step) to scramble adjacent bit streams. Perform pairwise adjacent bit swapping using constant bitwise ops."
- 📦 **Amazon (Barcode Parity Fluctuation Correction)**: "Hardware barcode scanners emit 32-bit integer streams where adjacent bit pairs suffer from parity inversion. Correct the bit layout by swapping every even bit with its adjacent odd bit."

---

## Key Edge Cases to Speak Out Loud
- **Zero Input (`N = 0` / `0x00000000`)**: Bitwise masks yield 0, output remains `0`.
- **All Bits Set (`N = 4294967295` / `0xFFFFFFFF`)**: Swapping all 1s produces `0xFFFFFFFF` (`4294967295`).
- **Alternating Bits (`0x55555555` vs `0xAAAAAAAA`)**: `0x55555555` (even bits 1, odd bits 0) transforms directly into `0xAAAAAAAA` (odd bits 1, even bits 0) and vice versa.
- **Single Bit Set (`N = 1` or `N = 2`)**: `1` (bit 0) becomes `2` (bit 1), and `2` (bit 1) becomes `1` (bit 0).
- **Unsigned Shift Requirement**: Ensure unsigned integer types (`uint32_t` or `unsigned int`) are used so right-shifting odd bits pads with `0`s (logical right shift) rather than sign-extending `1`s (arithmetic right shift).

---

## Follow-up Questions (Round 2)
1. **Swap 4-Bit Blocks (Nibble Swapping)**: "How would you swap adjacent 4-bit nibbles instead of single bits?"
   - *Answer*: Use masks `0x0F0F0F0F` (lower 4 bits of each byte) and `0xF0F0F0F0` (upper 4 bits): `((n & 0x0F0F0F0F) << 4) | ((n & 0xF0F0F0F0) >> 4)`.
2. **Swap 8-Bit Blocks (Byte Swapping / Endianness Conversion)**: "How would you reverse byte order (Big-Endian $\leftrightarrow$ Little-Endian)?"
   - *Answer*: Use built-in intrinsic `__builtin_bswap32(n)` or 4-way mask shifting: `((n & 0x000000FF) << 24) | ((n & 0x0000FF00) << 8) | ((n & 0x00FF0000) >> 8) | ((n & 0xFF000000) >> 24)`.
3. **64-Bit Integers (`uint64_t`)**: "How does the solution scale for 64-bit unsigned integers?"
   - *Answer*: Extend hex masks to 64-bit width: `0x5555555555555555ULL` for even bits and `0xAAAAAAAAAAAAAAAAULL` for odd bits.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: What do the hex masks `0x55555555` and `0xAAAAAAAA` represent?**
  - *A*: `0x5` in hexadecimal is `0101` in binary. Repeating `0x5` eight times creates a 32-bit mask with `1`s at all even indices $(0, 2, 4, \dots, 30)$. `0xA` in hexadecimal is `1010` in binary. Repeating `0xA` eight times creates a 32-bit mask with `1`s at all odd indices $(1, 3, 5, \dots, 31)$.
- **Q: Why is bitwise mask shifting ($\mathcal{O}(1)$) preferred over loop-based bit inspection?**
  - *A*: The bitwise masking approach runs in a single CPU cycle ($3$ bitwise operations total) with $\mathcal{O}(1)$ space and zero branching. Loop-based string building requires string allocations, dynamic array resizing, and 32 iterations.
- **Q: Why must bitwise operations use explicit parentheses before shifting?**
  - *A*: In C++, bitwise shift operators (`<<`, `>>`) have higher precedence than bitwise AND (`&`). Writing `n & 0x55555555 << 1` evaluates as `n & (0x55555555 << 1)` instead of `(n & 0x55555555) << 1`.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Bitwise Masking & Bit Shifting ($\mathcal{O}(1)$ Optimal)
```cpp
unsigned int swapBits(unsigned int n) {
    unsigned int even_bits = (n & 0x55555555);
    unsigned int odd_bits  = (n & 0xAAAAAAAA);
    return (even_bits << 1) | (odd_bits >> 1);
}
```

### Approach 2: Bit-by-Bit Pair Swapping Loop
```cpp
unsigned int swapBitsLoop(unsigned int n) {
    for (int i = 0; i < 32; i += 2) {
        unsigned int b1 = (n >> i) & 1;
        unsigned int b2 = (n >> (i + 1)) & 1;
        n &= ~(1U << i);
        n &= ~(1U << (i + 1));
        n |= (b1 << (i + 1));
        n |= (b2 << i);
    }
    return n;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | CPU Cycles / Operations | Branching | Best Use Case |
|---|---|---|---|---|---|
| **Bitwise Mask & Shift** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | ~3 Bitwise Ops | Zero branches | Production FAANG systems / Low-latency |
| **Bit-by-Bit Loop** | $\mathcal{O}(1)$ (32 steps) | $\mathcal{O}(1)$ | ~160 Ops | 16 Loop Iterations | Educational / Intuitive step-by-step |
| **String Pairwise Swap** | $\mathcal{O}(B)$ ($B \le 32$) | $\mathcal{O}(B)$ | Heavy (Allocations) | Branching & String loops | Naïve baseline approach |

---

## Pitfalls & Code Bugs to Avoid
1. **Operator Precedence Errors**: Writing `n & 0x55555555 << 1` without parentheses around `(n & 0x55555555)`.
2. **Arithmetic Right Shift on Signed Types**: Right-shifting signed negative integers preserves the sign bit (padding `1`s on MSB). Always use `unsigned int` or `uint32_t`.
3. **Mask Length Mismatch**: Using `0x5555` (16-bit mask) on a 32-bit or 64-bit integer, zeroing out higher bits.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(1)$ constant time (executes 3 bitwise operations).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space (zero dynamic memory allocations).
