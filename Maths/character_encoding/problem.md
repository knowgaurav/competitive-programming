---
title: "Character Encoding"
aliases:
  - "Character Encoding"
  - "HDU 6397"
  - "Bounded Integer Compositions"
  - "Stars and Bars with Upper Bounds"
type: problem
topic: maths
patterns:
  - stars_and_bars
  - inclusion_exclusion
  - modular_arithmetic
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/stars_and_bars
  - dsa/pattern/inclusion_exclusion
note_read_min: 10
first_learn_min: 40
recall_min: 10
solve_min: 25
estimate_basis: "Stars & Bars partition with upper-bound violations solved via Principle of Inclusion-Exclusion and O(1) modular inverse factorials"
status: unassessed
last_reviewed:
next_review:
---

# Character Encoding — Big Tech Interview Field Notes

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Stars and bars](../../Patterns/stars_and_bars.md) · [Inclusion–exclusion](../../Patterns/inclusion_exclusion.md) · [Modular arithmetic](../../Patterns/modular_arithmetic.md)

**Study budget (mentor estimate):** learn 40 min · recall 10 min · timed re-solve 25 min. **This file:** about 10 min to read; selected reading is included in the learning budget. Existing review properties remain unassessed until actual study is reported.

| Implemented approach | Query time | Space | Read and trace |
| --- | --- | --- | --- |
| [Stars and bars + inclusion–exclusion visual guide](./stars_and_bars_pie.md) | Θ(min(n, floor(k/m)) + 1) | Θ(1) extra per query; Θ(FMAX) tables | 20 min |

The [saved implementation](./solution.cpp) has one approach, reads a single `n m k` query, and precomputes fixed-size factorial tables. The illustrative implementation below adds a capacity check; the saved source relies on inclusion–exclusion cancellation. Its combination table requires `max(n, k+n−1) < FMAX`.

> **Quick Pitch (Say this before you code)**:
> *"I count unrestricted nonnegative sums with Stars and Bars, then cancel upper-bound violations using inclusion–exclusion. For a selected subset of $j$ positions, I reserve $jm$ units and count the residual sum across all $n$ positions. Grouping equal-sized subsets gives $\Theta(\min(n,\lfloor k/m\rfloor)+1)$ query time after factorial preprocessing."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  You are generating a message of length $n$ using an alphabet of size $m$. Each character is assigned an integer encoding between $0$ and $m - 1$ inclusive ($0 \le x_i < m$). 
  How many distinct message sequences $(x_1, x_2, \dots, x_n)$ have an encoding sum equal to exactly $k$?
  $$\sum_{i=1}^{n} x_i = k \quad \text{subject to} \quad 0 \le x_i \le m - 1 \quad \forall i \in [1, n]$$
  Since the count can be massive, return the answer modulo $10^9 + 7$.

* **The Interviewer's Trap (The 2D DP Table Trap)**:
  * 🗣️ **Interviewer**: *"Could you frame this as a bounded knapsack / coin-change DP? Define $dp[i][s]$ as the number of ways to pick the first $i$ characters summing to $s$. Using prefix sums, each state transition is $\mathcal{O}(1)$."*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"While that dynamic programming formulation is mathematically sound, it is an algorithmic death trap in an interview! 
    A full table has $(n+1)(k+1)$ states. For example, at $n=k=10^5$, that is roughly $10^{10}$ states. Rolling rows reduce storage to $\mathcal{O}(k)$, but prefix-sum DP still takes $\mathcal{O}(n\cdot k)$ time.
    Uniform bounds let Stars and Bars plus the Principle of Inclusion-Exclusion replace that table with $\min(n,\lfloor k/m\rfloor)+1$ constant-work iterations after factorial preprocessing. Whether either method meets a time limit depends on the constraints and environment; no wall-clock benchmark is asserted here."*

* **The Core Mental Leap (Inverting Upper Bounds with Stars & Bars)**:
  1. **Unconstrained Stars & Bars**:
     If there were no upper bound ($x_i \ge 0$ with no ceiling), distributing $k$ identical units across $n$ distinct variables is identical to arranging $k$ stars and $n - 1$ divider bars:
     $$\text{Total Unconstrained Solutions} = \binom{k + n - 1}{n - 1}$$
  2. **Defining the Violations**:
     A variable violates the condition if $x_i \ge m$.
     If we pick a specific subset of $j$ variables that must violate the ceiling, we force each of those $j$ variables to take at least $m$.
     We deduct $j \cdot m$ from the available sum $k$ upfront.
     The remaining sum $k - j \cdot m$ is distributed freely among all $n$ non-negative variables in:
     $$\binom{(k - j \cdot m) + n - 1}{n - 1} \text{ ways}$$
  3. **Choosing the Violating Subset**:
     There are $\binom{n}{j}$ ways to choose which $j$ variables exceed the ceiling.
  4. **Principle of Inclusion-Exclusion (PIE)**:
     To count the valid configurations where *no* variable violates the bound, we alternate signs:
     $$\text{Valid Solutions} = \sum_{j = 0}^{\min(n, \lfloor k/m \rfloor)} (-1)^j \binom{n}{j} \binom{k - j \cdot m + n - 1}{n - 1} \pmod{10^9 + 7}$$

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

These are hypothetical interview framings, not verified descriptions of company production systems.

* 🚗 **Uber (Ride Token & Driver Incentive Budget Allocation)**:
  > *"In Uber's driver incentive allocation engine, a total promotional budget of $k$ currency units must be distributed across an $n$-segment multi-leg driver quest. Fraud-prevention policies mandate that no individual trip leg may receive $m$ or more promotional units ($0 \le x_i < m$) to avoid driver collusion and gaming. How many distinct compliant bonus distribution schedules can be generated for an upcoming weekend surge campaign?"*

* 🏢 **Meta (Distributed Shard Query Token Allocation & Rate Limiting)**:
  > *"When Instagram's feed graph orchestrator fans out a composite query across $n$ backend database shards, it distributes $k$ total execution credits. To prevent individual shard CPU saturation, each shard's rate limiter rejects any request batch consuming $m$ or more credits ($x_i \ge m$). Calculate the exact number of valid token allocation profiles that fully consume the batch quota $k$ without tripping shard circuit-breakers."*

* 🔍 **Google (Lossless Compression & Entropy Block Parity)**:
  > *"In Google's Brotli/Snappy compression engine, a data chunk of $n$ symbol positions is constrained such that each encoded symbol takes a value from an $m$-ary alphabet $\{0, 1, \dots, m - 1\}$. A fast hash check validates blocks whose symbol sum equals a specific checksum $k$. Compute the theoretical entropy space size (the number of valid strings) to calculate compression efficiency bounds."*

* 📦 **Amazon (Warehouse Robotics Multi-Pod Item Allocation)**:
  > *"Amazon Robotics fulfillment centers coordinate Kiva robotic drive units carrying multi-tier storage pods. An automated item stower must distribute $k$ identical SKU units into $n$ designated pod bins. Due to physical bin volume limits, no single bin can hold $m$ or more items ($0 \le x_i < m$). How many unique bin packing distributions can the robotic arm execute?"*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Target Sum Exceeds Maximum Capacity ($k > n(m - 1)$)**:
   - *Verbal Script*: *"The maximum possible sum using $n$ variables bounded by $m - 1$ is $n \times (m - 1)$. If $k > n(m - 1)$, the pigeonhole principle guarantees at least one variable must exceed $m - 1$, so zero solutions exist. In our code, the PIE alternating terms naturally cancel out to 0, but mentioning this upfront demonstrates physical bounds checking."*

2. **Target Sum Equals Zero ($k = 0$)**:
   - *Verbal Script*: *"When $k = 0$, every variable must be non-negative and sum to 0, which uniquely forces $x_1 = x_2 = \dots = x_n = 0$. The only solution is $(0, \dots, 0)$. When $k = 0$, the loop runs only for $j = 0$, computing $\binom{n}{0} \binom{0 + n - 1}{n - 1} = 1 \times 1 = 1$, which is perfectly correct."*

3. **Alphabet Size Equals One ($m = 1$)**:
   - *Verbal Script*: *"If $m = 1$, each variable is constrained to $0 \le x_i < 1$, meaning $x_i = 0$ for all variables. Thus, the only possible sum is $k = 0$ (yielding 1 solution). For any $k \ge 1$, there are 0 solutions. Our loop handles this because $j \cdot m = j \le k$, and the alternating binomial series evaluates to 0."*

4. **Alphabet Size Larger than Target Sum ($m > k$)**:
   - *Verbal Script*: *"If $m > k$, no single variable can ever exceed or equal $m$ because the total available sum is strictly less than $m$. In this scenario, the upper bound is completely inactive! The loop condition $j \cdot m \le k$ terminates after $j = 0$, executing in $\mathcal{O}(1)$ time and returning pure unconstrained Stars and Bars: $\binom{k + n - 1}{n - 1}$."*

5. **Single Variable ($n = 1$)**:
   - *Verbal Script*: *"For $n = 1$, we have a single equation $x_1 = k$ where $0 \le x_1 < m$. If $k < m$, there is exactly 1 valid assignment; if $k \ge m$, there are 0. For $k \ge m$, $j = 0$ gives $+1$ and $j = 1$ gives $-\binom{1}{1}\binom{k - m + 0}{0} = -1$, yielding $1 - 1 = 0$."*

6. **Modular Arithmetic Subtraction Underflow**:
   - *Verbal Script*: *"In C++, the modulo operator `%` on a negative difference preserves the negative sign (e.g. `(-5) % 7 == -5`). Whenever subtracting an odd term in PIE, we must always add `MOD` before taking `% MOD`: `ans = (ans - term + MOD) % MOD`."*

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why can't we just do Dynamic Programming: $dp[i][s] = \sum_{v=0}^{m-1} dp[i-1][s-v]$?"*
  * 🧑‍💻 **Candidate Answer**: *"Prefix-sum DP has $\mathcal{O}(n\cdot k)$ time and can use $\mathcal{O}(k)$ rolling storage. When that state count is too large, uniform bounds let PIE use only $\min(n,\lfloor k/m\rfloor)+1$ iterations. Each query needs $\mathcal{O}(1)$ additional memory, while the saved program retains $\Theta(FMAX)$ factorial-table storage."*

* 🗣️ **Interviewer**: *"What is the generating function algebraic derivation of this formula?"*
  * 🧑‍💻 **Candidate Answer**: *"Each variable $x_i \in [0, m-1]$ is represented by the polynomial $P(x) = 1 + x + x^2 + \dots + x^{m-1} = \frac{1 - x^m}{1 - x}$.
    For $n$ independent variables, the total generating function is:
    $$G(x) = [P(x)]^n = (1 - x^m)^n (1 - x)^{-n}$$
    Using the Binomial Theorem:
    $$(1 - x^m)^n = \sum_{j=0}^{n} (-1)^j \binom{n}{j} x^{j \cdot m}$$
    Using the negative binomial expansion:
    $$(1 - x)^{-n} = \sum_{r=0}^{\infty} \binom{r + n - 1}{n - 1} x^r$$
    The coefficient of $x^k$ in the product $G(x)$ is obtained by convolving these two series: setting $r = k - j \cdot m$ yields exactly:
    $$[x^k] G(x) = \sum_{j=0}^{\lfloor k/m \rfloor} (-1)^j \binom{n}{j} \binom{k - j \cdot m + n - 1}{n - 1}$$
    This proves that the algebraic expansion of the generating function and combinatorial Inclusion-Exclusion are two perspectives of the exact same truth!"*

* 🗣️ **Interviewer**: *"How do we compute $\binom{a}{b} \pmod{10^9+7}$ in $\mathcal{O}(1)$ time? Why does Fermat's Little Theorem apply?"*
  * 🧑‍💻 **Candidate Answer**: *"By definition:
    $$\binom{a}{b} = \frac{a!}{b! (a - b)!} \equiv a! \times (b!)^{-1} \times ((a - b)!)^{-1} \pmod{MOD}$$
    Because $MOD = 10^9 + 7$ is prime and every factorial index satisfies $x < MOD$, none of the factors in $x!$ is divisible by $MOD$. The factorial residue is therefore nonzero and invertible; the factorial itself need not be smaller than $MOD$. Fermat's Little Theorem guarantees that:
    $$x^{-1} \equiv x^{MOD - 2} \pmod{MOD}$$
    We precompute `fact[i]` in $\mathcal{O}(\text{MAX})$ linearly, compute `invFact[MAX - 1] = power(fact[MAX - 1], MOD - 2)`, and backward propagate `invFact[i - 1] = invFact[i] * i % MOD` in linear time. Then any subsequent query $\binom{a}{b}$ executes in strictly $\mathcal{O}(1)$ time."*

* 🗣️ **Interviewer**: *"What is the upper limit for the factorial table `FMAX`? Why is `200005` sufficient?"*
  * 🧑‍💻 **Candidate Answer**: *"In our formula, the largest combination evaluated occurs at $j = 0$, which is $\binom{k + n - 1}{n - 1}$. 
    If $n, k \le 100,000$, the top argument reaches $k + n - 1 \le 199,999$. Sizing `FMAX = 200005` safely accommodates the maximum possible index without buffer overflow."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Round 2 Escalation 1: Heterogeneous Variable Bounds ($0 \le x_i \le U_i$ where each variable has a different ceiling)**:
  - *Interviewer Prompt*: *"What if the upper bounds are not uniform? That is, $x_1 \le U_1, x_2 \le U_2, \dots, x_n \le U_n$."*
  - *Candidate Strategy*: *"When ceilings $U_i$ differ, symmetry across variables is lost:
    - **Small $n$ ($n \le 20$)**: We use **Bitmask Inclusion-Exclusion**. For each of the $2^n$ subsets $S \subseteq \{1, \dots, n\}$, we force the variables in $S$ to violate their ceiling ($x_i \ge U_i + 1$). The residual sum is $k - \sum_{i \in S} (U_i + 1)$. We apply Stars and Bars $\binom{\text{residual} + n - 1}{n - 1}$ with sign $(-1)^{|S|}$ in $\mathcal{O}(2^n)$ time.
    - **Large $n$, Small $k$**: We revert to **Generating Functions via FFT / NTT Polynomial Multiplication** or prefix-sum DP in $\mathcal{O}(n \cdot k)$."*

* 🎯 **Round 2 Escalation 2: Lower Bounds and Upper Bounds Combined ($L_i \le x_i \le U_i$)**:
  - *Interviewer Prompt*: *"What if each variable also has a mandatory minimum $L_i$?"*
  - *Candidate Strategy*: *"We perform a change of variables to re-anchor the domain to zero:
    Let $y_i = x_i - L_i$. Then $0 \le y_i \le U_i - L_i$.
    The new equation becomes:
    $$\sum_{i=1}^{n} y_i = k' \quad \text{where} \quad k' = k - \sum_{i=1}^{n} L_i$$
    If $k' < 0$, no assignment satisfies the minimums. The shifted bounds are uniform only if every width $U_i-L_i$ is the same. In that case, use $m'=U-L+1$ and the new target. Otherwise, the heterogeneous upper-bound follow-up still applies."*

* 🎯 **Round 2 Escalation 3: Composite Modulo (MOD is not a Prime Number)**:
  - *Interviewer Prompt*: *"What if $MOD$ is not prime (e.g., $MOD = 10^6$ or an arbitrary composite)? Fermat's Little Theorem no longer holds because modular inverses may not exist."*
  - *Candidate Strategy*: *"We cannot divide by $(b!)^{-1}$ directly under composite modulo. Instead, we:
    1. Precompute the prime factorization of all numbers up to $\text{MAX}$ using a linear sieve.
    2. Maintain the exponent of each prime factor in $a!$, $b!$, and $(a - b)!$ using Legendre's Formula:
       $$v_p(n!) = \sum_{t=1}^{\infty} \lfloor \frac{n}{p^t} \rfloor$$
    3. The exponent of prime $p$ in $\binom{a}{b}$ is $v_p(a!) - v_p(b!) - v_p((a - b)!)$, which is guaranteed to be non-negative.
    4. Compute $\prod p^{v_p} \pmod{MOD}$ via modular exponentiation without any modular division."*

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Production Implementation (Stars and Bars + PIE)

```cpp
#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1'000'000'007;
const int FMAX = 200005; // Maximum top argument is k + n - 1 <= 199999

int fact[FMAX], invFact[FMAX];

// Fast modular exponentiation in O(log exp)
int power(int base, int exp) {
    int res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = (1LL * res * base) % MOD;
        base = (1LL * base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

// Precomputes factorials and inverse factorials via Fermat's Little Theorem in O(FMAX)
void precomputeFactorials() {
    fact[0] = 1;
    for (int i = 1; i < FMAX; i++) {
        fact[i] = (1LL * fact[i - 1] * i) % MOD;
    }
    invFact[FMAX - 1] = power(fact[FMAX - 1], MOD - 2);
    for (int i = FMAX - 1; i >= 1; i--) {
        invFact[i - 1] = (1LL * invFact[i] * i) % MOD;
    }
}

// Computes C(n, r) % MOD in O(1)
int nCr(int n, int r) {
    if (n < 0 || r < 0 || r > n) return 0;
    return 1LL * fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

// Computes number of solutions to x_1 + ... + x_n = k with 0 <= x_i < m
int countCharacterEncodings(int n, int m, int k) {
    // Quick physical capacity prune: max sum is n * (m - 1)
    if (k < 0 || k > 1LL * n * (m - 1)) return 0;

    int ans = 0;
    // Iterate over j = number of variables that violate the upper bound (x_i >= m)
    for (int j = 0; j <= n && 1LL * j * m <= k; j++) {
        int term = 1LL * nCr(n, j) * nCr(k - j * m + n - 1, n - 1) % MOD;
        if (j % 2 == 0) {
            ans = (ans + term) % MOD;
        } else {
            ans = (ans - term + MOD) % MOD;
        }
    }
    return ans;
}
```

### Trade-Off Matrix

| Approach | Precomputation | Per-Query Time | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Stars & Bars + PIE (Saved)** | $\Theta(FMAX+\log MOD)$ | $\Theta(\min(n,\lfloor k/m\rfloor)+1)$ | $\Theta(FMAX)$ tables; $\Theta(1)$ extra per query | Low-Medium | Uniform bounds and combination indices fitting the table. |
| **Prefix-Sum Dynamic Programming** | $\mathcal{O}(1)$ | $\mathcal{O}(n \cdot k)$ | $\mathcal{O}(k)$ | Low | When the product $n\cdot k$ fits the time budget; not implemented here. |
| **Polynomial / Generating Functions** | Depends on multiplication and modulus strategy | Depends on degree truncation and exponentiation strategy | Depends on strategy | High | Useful alternative viewpoint; no polynomial algorithm is implemented here. |
| **Bitmask PIE** | $\mathcal{O}(1)$ | $\mathcal{O}(2^n)$ | $\mathcal{O}(1)$ | Medium | Only when $n \le 20$ and bounds $U_i$ are non-identical. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **Modulo Subtraction Underflow in C++**:
   ```cpp
   using namespace std;

   // BUG: (ans - term) can be negative, producing a negative result in C++!
   ans = (ans - term) % MOD; 

   // FIX: Always add MOD before applying modulo!
   ans = (ans - term + MOD) % MOD;
   ```

2. ⚠️ **Sizing the Factorial Table Insufficiently**:
   Candidates often size `FMAX` to $\max(n, k) = 100,005$.
   However, the top argument in the combination at $j = 0$ is $k + n - 1$.
   When $n = 10^5$ and $k = 10^5$, $k + n - 1 = 199,999$. Sizing `FMAX = 100005` causes an out-of-bounds array access and Segmentation Fault!
   Always size `FMAX = 200005`.

3. ⚠️ **32-Bit Integer Multiplication Overflow**:
   Computing `term = nCr(...) * nCr(...) % MOD` without 64-bit casting overflows 32-bit `int` because $(10^9) \times (10^9) = 10^{18} > 2^{31} - 1$.
   Ensure either `#define int long long` or explicit `1LL * a * b % MOD` is used.

4. ⚠️ **Omitting `j * m <= k` in the Loop Condition**:
   Iterating $j$ up to $n$ without checking $j \cdot m \le k$ causes $k - j \cdot m < 0$, passing negative numbers into `nCr`. While a defensive `nCr` guard returns 0, terminating the loop early at $j \cdot m > k$ is faster, cleaner, and prevents arithmetic bugs.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  - **Precomputation**: $\Theta(FMAX + \log MOD)$ for two linear table passes and one modular exponentiation. The saved code always uses `FMAX = 200005`, independently of the current query.
  - **Per-Query Solver**: 
    The loop runs for $j = 0, 1, \dots, \min(n, \lfloor k / m \rfloor)$.
    Total iterations: $\min\left(n, \lfloor \frac{k}{m} \rfloor\right) + 1$.
    Inside the loop, computing two combinations takes $\mathcal{O}(1)$ lookups and arithmetic operations.
    Total per-query runtime is $\Theta\left(\min\left(n,\lfloor k/m\rfloor\right)+1\right)$. The `+1` includes the unrestricted term when $k=0$ or $m>k$.

* **Space Complexity**:
  - **Auxiliary Tables**: 
    Two arrays `fact` and `invFact`, each holding 200005 64-bit entries because of the saved macro: 3200080 bytes in total, about 3.05 MiB. Total table space is $\Theta(FMAX)$.
  - **Query Execution Space**: 
    $\mathcal{O}(1)$ additional memory. Zero recursion call stack, zero heap allocation.
