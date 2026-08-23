# Integer Break (Maximum Product Cutting)

## Problem Summary & Core Pattern
- **Problem**: Given a positive integer $N \ge 2$, break it into the sum of $k \ge 2$ positive integers such that the product of those integers is maximized. Return the maximum product modulo $10^9 + 7$.
- **Core Pattern**: **Greedy Number Theory / Calculus Optimization**. Maximizing $\prod x_i$ subject to $\sum x_i = N$ leads to optimal factor size $x_i = e \approx 2.718$. The closest integer factor is $3$. Thus, greedily split $N$ into as many $3$s as possible, leaving $2$s for remainders ($4 = 2 \times 2$ instead of $3 \times 1$).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Dynamic Fleet Fare Multiplier Partitioning)**: "Uber dispatch system has a total surge multiplier pool of $N$ points. Partition $N$ into $k \ge 2$ integer multipliers across sub-routes to maximize the total composite fare yield $\prod M_i$."
- 🏢 **Meta (Ad Campaign Budget Splitting)**: "Meta's ad manager allocates a total budget of $N$ units among $k \ge 2$ micro-campaigns. If campaign reach scales exponentially with factor product ($\prod B_i$), find the optimal budget allocation strategy to maximize total ad impressions."
- 🔍 **Google (Distributed Memory Buffer Segmentation)**: "Google Cloud Engine partitions a total memory heap of size $N$ into $k \ge 2$ sub-buffers. To maximize concurrent query throughput (which scales with the product of sub-buffer capacities), determine the optimal partition size per sub-buffer."
- 📦 **Amazon (Warehouse Package Batch Partitioning)**: "Amazon fulfillment centers divide a batch of $N$ items into $k \ge 2$ sub-packages. If total sorting throughput depends on the product of package sizes, find the optimal size split."

---

## Key Edge Cases to Speak Out Loud
- **$N = 2$**: Must split into at least 2 parts: $1 + 1 \implies \text{Product} = 1$.
- **$N = 3$**: Must split into at least 2 parts: $1 + 2 \implies \text{Product} = 2$.
- **$N = 4$**: Splitting into $2 + 2 \implies 4$, whereas $3 + 1 \implies 3$. Always prefer $2 \times 2$ over $3 \times 1$.
- **Large $N$ ($N > 10^9$)**: Requires modular exponentiation (`bin_pow`) with modulo $10^9 + 7$ to avoid integer overflow.
- **32-Bit Overflow in Multiplication**: When multiplying `(bin_pow(3, N/3-1) * 4LL) % MOD`, use `4LL` cast to prevent signed 32-bit integer overflow before modulo reduction.

---

## Follow-up Questions (Round 2)
1. **How do you mathematically prove that $3$ is the optimal factor?**
   - *Answer*: Let $N = k \cdot x$. Maximize $f(x) = x^{N/x}$. Taking the derivative of $\ln(f(x)) = \frac{N}{x} \ln(x)$ yields $f'(x) = 0 \implies x = e \approx 2.718$. The integer closest to $e$ that maximizes $x^{1/x}$ is $x = 3$ ($3^{1/3} \approx 1.442 > 2^{1/2} \approx 1.414$).
2. **What if we are NOT forced to break $N$ into $k \ge 2$ parts (i.e., single part allowed)?**
   - *Answer*: For $N = 2, 3$, the answer becomes $N$ itself instead of $N - 1$. For $N \ge 4$, the optimal breakdown remains unchanged.
3. **What if we can use floating-point numbers instead of integers?**
   - *Answer*: Split $N$ into $N/e$ equal parts of size $e$, giving maximum product $e^{N/e}$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is $2 \times 2$ preferred over $3 \times 1$ when $N \pmod 3 == 1$?**
  - *A*: If $N \pmod 3 == 1$, taking all $3$s leaves a remainder of $1$. The product would include $3 \times 1 = 3$. Replacing one $3$ and the $1$ with two $2$s yields $2 \times 2 = 4 > 3$.
- **Q: Can we solve this using Dynamic Programming?**
  - *A*: Yes! `dp[i]` stores max product for number `i`. `dp[i] = max(j * (i - j), j * dp[i - j])` for $1 \le j < i$. Time complexity is $\mathcal{O}(N^2)$ or $\mathcal{O}(N)$, whereas the Greedy Mathematical approach with Binary Exponentiation runs in $\mathcal{O}(\log N)$ time.
- **Q: Why use Binary Exponentiation instead of `std::pow`?**
  - *A*: `std::pow` uses floating-point arithmetic causing precision loss for large numbers, and doesn't handle modulo arithmetic ($10^9 + 7$). Binary exponentiation (`bin_pow`) operates in exact integer arithmetic in $\mathcal{O}(\log N)$ time.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Mathematical Greedy with Binary Exponentiation ($\mathcal{O}(\log N)$ - Optimal)
```cpp
const int MOD = 1e9 + 7;

int bin_pow(long long num, long long pow) {
    long long res = 1;
    num %= MOD;
    while (pow > 0) {
        if (pow & 1) res = (res * num) % MOD;
        num = (num * num) % MOD;
        pow >>= 1;
    }
    return res;
}

int integerBreakMath(int N) {
    if (N == 2) return 1;
    if (N == 3) return 2;

    if (N % 3 == 0) return bin_pow(3, N / 3);
    if (N % 3 == 1) return (bin_pow(3, N / 3 - 1) * 4LL) % MOD;
    return (bin_pow(3, N / 3) * 2LL) % MOD;
}
```

### Approach 2: 1D Dynamic Programming ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
int integerBreakDP(int n) {
    if (n == 2) return 1;
    if (n == 3) return 2;
    vector<int> dp(n + 1, 0);
    dp[1] = 1; dp[2] = 2; dp[3] = 3;
    for (int i = 4; i <= n; i++) {
        dp[i] = max({3 * dp[i - 3], 2 * dp[i - 2]});
    }
    return dp[n];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Modulo $10^9+7$? | Best Use Case |
|---|---|---|---|---|
| **Greedy Math + Binary Pow** | $\mathcal{O}(\log N)$ | $\mathcal{O}(1)$ / $\mathcal{O}(\log N)$ stack | Yes (Handles $N \le 10^9$) | **Optimal / Production**: Large $N$ |
| **1D Dynamic Programming** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Difficult for large $N$ | Small $N \le 100$, intuitive DP interview solution |
| **Brute Force Recursion** | $\mathcal{O}(2^N)$ | $\mathcal{O}(N)$ call stack | No | $N \le 10$, verification baseline |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Base Cases for $N = 2, 3$**: Failing to return $1$ for $N=2$ and $2$ for $N=3$ because the $k \ge 2$ constraint forces splitting them into smaller numbers than themselves.
2. **Integer Overflow During Multiplication**: `bin_pow(3, N/3-1) * 4` can overflow signed 32-bit `int` before modulo arithmetic. Use `4LL` or `long long` casting.
3. **Using `pow()` from `<cmath>`**: Causes precision degradation and double overflow for large exponents. Always write custom modular exponentiation.
4. **Handling $N \pmod 3 == 1$ incorrectly**: Incorrectly leaving a factor of $1$ (yielding $3^{N/3} \times 1$) instead of converting a $3 + 1$ into $2 \times 2 = 4$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(\log N)$ due to logarithmic binary exponentiation (`bin_pow`).
- **Space Complexity**: $\mathcal{O}(\log N)$ recursion stack space for recursive `bin_pow` (or $\mathcal{O}(1)$ auxiliary space if written iteratively).
