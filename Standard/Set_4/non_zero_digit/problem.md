# Last Non-Zero Digit of Array Product

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of $N$ integers, calculate the last non-zero digit of the product of all elements in `nums`. If any element in `nums` is 0, return -1.
- **Core Pattern**: **Prime Factorization & Modular Arithmetic (2-5 Factor Decoupling)**. Trailing zeros are created exclusively by pairs of $2 \times 5 = 10$. By extracting all factors of 2 and 5 from each element, subtracting common pairs $\min(\text{cnt}_2, \text{cnt}_5)$, and performing modular multiplication `% 10` on remaining coprime factors, we isolate the last non-zero digit without big integer multiplication.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Ride Token Multiplier Verification Hash)**: "Uber Security generates a composite cryptographic hash by taking the product of $N$ ride multipliers. To quickly display a single verification checksum digit on mobile displays without storing giant 1000-digit product strings, extract the last non-zero decimal digit of the product."
- 🏢 **Meta (Ad Impressions Composite Weight Checksum)**: "Meta's ad ranking engine computes composite user relevance scores by multiplying $N$ sub-weights. Filter out trailing zero padding and determine the last active non-zero significance digit."
- 🔍 **Google (Bigtable Row Key Checksum Optimization)**: "Google Cloud Spanner computes row partition hashes based on array product IDs. Calculate the last non-zero digit of the product to assign non-trivial partition buckets."
- 📦 **Amazon (Supply Chain Batch Volume Hash)**: "Amazon Logistics packs $N$ sub-boxes with volume dimensions. The system needs the last non-zero digit of the total volume product to classify storage bin slots."

---

## Key Edge Cases to Speak Out Loud
- **Zero in Array (`num == 0`)**: Any zero turns the total product into `0`, which has no non-zero digit. Return `-1` immediately.
- **No Factors of 2 or 5**: Product has no trailing zeros; standard modular multiplication `% 10` yields the last digit directly.
- **Excess 5s ($\text{cnt}_5 > \text{cnt}_2$)**: Occurs when array contains many multiples of 5 and few evens. Net remaining 5s multiplied with odd numbers ending in 1, 3, 7, 9 will always end in `5`.
- **Excess 2s ($\text{cnt}_2 > \text{cnt}_5$)**: Net remaining 2s exhibit a 4-cycle modulo 10: $2^1 \equiv 2, 2^2 \equiv 4, 2^3 \equiv 8, 2^4 \equiv 6 \pmod{10}$.
- **Array containing 1s**: 1s contribute zero 2s/5s and leave `mod_10` unchanged.

---

## Follow-up Questions (Round 2)
1. **How do you find the last non-zero digit of $N!$ (Factorial) instead of an arbitrary array?**
   - *Answer*: Compute number of 5s using Legendre's Formula $\sum \lfloor N / 5^k \rfloor$. Use recursive digit property: $L(N) = (2^{N \pmod 4} \cdot L(\lfloor N/5 \rfloor) \cdot L(N \pmod 10)) \pmod{10}$.
2. **How to optimize remaining 2s exponentiation loop when $\text{cnt}_2$ is up to $10^9$?**
   - *Answer*: Use 4-period cycle lookup `pow_2_mod_10(k)`: if $k == 0 \to 1$; else $2^{(k-1) \pmod 4 + 1} \pmod{10}$ (yielding cycle $2, 4, 8, 6$).
3. **What if we need the last $K$ non-zero digits instead of just 1?**
   - *Answer*: Track mod $10^K$, cancel $\min(\text{cnt}_2, \text{cnt}_5)$ factors of 10, and compute remaining product modulo $10^K$ using Euler's Totient Theorem / CRT.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why can't we just multiply numbers and take `% 10`?**
  - *A*: Trailing zeros cause `product % 10` to become `0` as soon as a single 10 ($2 \times 5$) is formed. Simple modulo arithmetic loses non-zero digits once a zero appears at the end.
- **Q: Why does $2^k \pmod{10}$ follow a cycle of 4?**
  - *A*: $2^1 = 2, 2^2 = 4, 2^3 = 8, 2^4 = 16 \equiv 6, 2^5 = 32 \equiv 2 \pmod{10}$. The pattern $\{2, 4, 8, 6\}$ repeats endlessly for powers of 2.
- **Q: What is the complexity difference between full prime factorization vs only extracting 2 and 5?**
  - *A*: Full prime factorization takes $\mathcal{O}(\sqrt{\text{num}})$, whereas extracting 2s and 5s takes $\mathcal{O}(\log_2(\text{num}) + \log_5(\text{num}))$, which requires at most $\sim 60$ divisions for 64-bit integers.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Factor 2 & 5 Decoupling ($\mathcal{O}(N \log(\text{VAL}))$ - Optimal)
```cpp
int lastNonZeroDigit(vector<int>& nums) {
    int count_2 = 0, count_5 = 0;
    int mod_10 = 1;
    for (int num : nums) {
        if (num == 0) return -1;
        while (num % 2 == 0) { count_2++; num /= 2; }
        while (num % 5 == 0) { count_5++; num /= 5; }
        mod_10 = (mod_10 * (num % 10)) % 10;
    }
    int net_2 = count_2 - min(count_2, count_5);
    int net_5 = count_5 - min(count_2, count_5);
    
    for (int i = 0; i < net_2; i++) mod_10 = (mod_10 * 2) % 10;
    for (int i = 0; i < net_5; i++) mod_10 = (mod_10 * 5) % 10;
    return mod_10;
}
```

### Approach 2: BigInt Multiplication & Strip Trailing Zeros ($\mathcal{O}(N^2)$ Time & Space)
```cpp
// BigInt approach multiplies all numbers into a giant string/bignum,
// strips all trailing '0' characters, and returns the last remaining character.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Arbitrary Array? | Best Use Case |
|---|---|---|---|---|
| **Factor 2 & 5 Decoupling** | $\mathcal{O}(N \log(\text{VAL}))$ | $\mathcal{O}(1)$ | Yes | **Production / Optimal**: Fast, zero overflow risk |
| **BigInt String Multiply** | $\mathcal{O}(N^2 \log^2(\text{VAL}))$ | $\mathcal{O}(N \log(\text{VAL}))$ | Yes | Small $N \le 50$, precision library available |
| **Naive Modular Multiply** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | No | **Buggy**: Fails as soon as $2 \times 5$ occurs |

---

## Pitfalls & Code Bugs to Avoid
1. **Forgetting 4-Cycle Offset for 2s**: $2^0 = 1 \pmod{10}$, but $2^4 \equiv 6 \pmod{10}$. Using $2^{k \pmod 4}$ directly for $k=4$ without handling offset gives $1$ instead of $6$.
2. **Not Handling Zero Inputs**: If `num == 0` is present in array, the product is 0. Output `-1` immediately.
3. **Modifying `num` directly without capturing original value**: When factoring out 2s and 5s, ensure the remaining odd non-5 part `num % 10` is accumulated into `mod_10`.
4. **Signed 32-Bit Overflow in Modulo Multiplication**: Multiplications like `mod_10 * num` can overflow standard `int`. Using `% 10` at each step or `long long` prevents overflow.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log_2(\text{MAX\_VAL}))$. For 64-bit integers, each element requires at most $\sim 60$ division steps. Overall time is linear in $N$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
