# Factorials of Large Numbers (Big Integer $N!$)

## Problem Summary & Core Pattern
- **Problem**: Given a positive integer $N$, compute and print the exact full decimal value of $N!$ ($N$ factorial) without integer overflow.
- **Core Pattern**: **Arbitrary-Precision Big Integer Arithmetic (Digit Array Simulation)**. Standard 64-bit integers overflow at $N \ge 21$. We represent numbers as arrays of decimal digits stored in little-endian order (index 0 is LSD) and simulate schoolbook multiplication with multi-digit carry propagation.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Pool Dispatch Drop-off Permutations)**: "Uber Pool route optimizer calculates the number of distinct driver-rider drop-off sequence permutations ($N!$) for a pooled route of $N$ stops. Output the exact permutation count string for display on the admin audit portal."
- 🏢 **Meta (Social Graph Anonymization Key Combinations)**: "Meta Security generates cryptographic token permutation spaces based on $N!$ possible user interaction graphs. Compute the exact large integer representation of $N!$."
- 🔍 **Google (Cluster Job Scheduling Permutations)**: "Google Borg scheduler computes exact scheduling order possibilities across $N$ microservices to analyze worst-case latency permutations. Print the exact large integer factorial."
- 📦 **Amazon (Warehouse Packing Order Combinations)**: "Amazon Robotics calculates the exact number of packing arrangements ($N!$) for an automated bin holding $N$ distinct items."

---

## Key Edge Cases to Speak Out Loud
- **$N = 0$ and $N = 1$**: Both $0! = 1$ and $1! = 1$. The array should initially contain `{1}` and produce `1`.
- **$N = 20$**: Last value where factorial fits inside standard unsigned 64-bit integer (`unsigned long long`).
- **$N \ge 21$**: Exceeds standard 64-bit storage ($20! \approx 2.43 \times 10^{18}$, $21! > 2^{63}-1$), triggering BigInt simulation.
- **Multi-Digit Carry Propagation**: Carry after the last digit can be $\ge 10$ (e.g., carry = 145); carry must be extracted digit-by-digit using `while (carry > 0) { digits.push_back(carry % 10); carry /= 10; }`.
- **Digit Order (Little-Endian)**: Array stores digits in reverse order (LSD at index 0) for $\mathcal{O}(1)$ `push_back()`, requiring reverse traversal when printing.

---

## Follow-up Questions (Round 2)
1. **How can we optimize base from Base-10 to Base-$10^9$?**
   - *Answer*: Store 9 digits per vector element (`base = 10^9`). Since each element fits in a 32-bit integer and `element * N < 10^9 \times 1000 = 10^{12} < 2^{63}-1`, 64-bit integers easily hold intermediate multiplications without overflow. This reduces array size and operation count by a factor of 9!
2. **How to count only the number of trailing zeros in $N!$ in $\mathcal{O}(\log_5 N)$ time?**
   - *Answer*: Use Legendre's formula: $\sum_{k=1}^{\lfloor \log_5 N \rfloor} \lfloor \frac{N}{5^k} \rfloor$.
3. **How to compute $N!$ for $N = 10^6$ in sub-quadratic time?**
   - *Answer*: Divide-and-conquer product tree combined with Karatsuba / FFT (Schönhage–Strassen) integer multiplication running in $\mathcal{O}(M(L) \log N)$ where $L = N \log N$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we store digits in reverse order (LSD at index 0)?**
  - *A*: Storing LSD at index 0 allows appending new most significant digits to the back of `std::vector` in amortized $\mathcal{O}(1)$ time (`push_back`), avoiding expensive $\mathcal{O}(D)$ front insertions.
- **Q: How many decimal digits are in $N!$?**
  - *A*: Number of digits $= \lfloor \log_{10}(N!) \rfloor + 1 \approx \sum_{k=1}^N \log_{10}(k) \approx \mathcal{O}(N \log N)$ via Kamenetsky's or Stirling's formula ($N \ln N - N + \frac{1}{2}\ln(2\pi N)$).
- **Q: What is the difference between multiplying single-int $i$ directly vs digit-by-digit multiplication?**
  - *A*: Multiplying `digits[j] * i + carry` directly in one pass takes $\mathcal{O}(D)$ per number $i$. Decomposing $i$ digit-by-digit takes $\mathcal{O}(D \cdot \log_{10} i)$ with 2D column alignment. Single-int multiply is $\sim 3\times$ faster and simpler.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Base-10 Digit Array Simulation ($\mathcal{O}(N^2 \log N)$ - Standard)
```cpp
void multiply(vector<int>& digits, int num) {
    int carry = 0;
    for (int i = 0; i < digits.size(); i++) {
        int prod = digits[i] * num + carry;
        digits[i] = prod % 10;
        carry = prod / 10;
    }
    while (carry > 0) {
        digits.push_back(carry % 10);
        carry /= 10;
    }
}
```

### Approach 2: Base-$10^9$ BigInt ($9\times$ Faster & Space Efficient)
```cpp
const int BASE = 1e9;

void multiplyBase10e9(vector<long long>& chunks, int num) {
    long long carry = 0;
    for (int i = 0; i < chunks.size(); i++) {
        long long prod = chunks[i] * num + carry;
        chunks[i] = prod % BASE;
        carry = prod / BASE;
    }
    while (carry > 0) {
        chunks.push_back(carry % BASE);
        carry /= BASE;
    }
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Base | Best Use Case |
|---|---|---|---|---|
| **Base-10 Array Simulation** | $\mathcal{O}(N^2 \log N)$ | $\mathcal{O}(N \log N)$ | $10$ | **Standard Interview**: Simple, easy to explain |
| **Base-$10^9$ Array Simulation** | $\mathcal{O}(N^2 \log N / 9)$ | $\mathcal{O}(N \log N / 9)$ | $10^9$ | **Competitive / Production**: $9\times$ faster & $9\times$ less memory |
| **FFT Binary Splitting** | $\mathcal{O}(N \log^3 N)$ | $\mathcal{O}(N \log N)$ | Arbitrary | Massive inputs ($N \ge 10^5$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Multi-Digit Carry Truncation**: Doing `digits.push_back(carry)` instead of a loop `while(carry > 0) { digits.push_back(carry % 10); carry /= 10; }`. If carry is $\ge 10$, pushing it directly puts an invalid multi-digit integer into a single digit slot.
2. **Missing Base-case $0!$**: Forgetting that $0! = 1$.
3. **Formatting Output in Base-$10^9$**: Forgetting to pad printed chunks with leading zeros (`setw(9)`, `setfill('0')`) except for the most significant chunk.
4. **Printing in Forward Order**: Printing `vector<int>` from index `0` instead of `fact.size() - 1` down to `0`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2 \log N)$, since at step $i$, multiplying by $i$ traverses $\mathcal{O}(i \log i)$ digits, and $\sum_{i=1}^N i \log i = \mathcal{O}(N^2 \log N)$.
- **Space Complexity**: $\mathcal{O}(N \log N)$ auxiliary space to store the $\approx N \log_{10}(N/e)$ digits of the result.
