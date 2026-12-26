---
title: "Stars and Bars & Linear Diophantine Equations (PIE Constraints)"
aliases:
  - "Stars and Bars"
  - "Integer Solutions to Linear Equations"
  - "Combinatorics with Constraints"
  - "Principle of Inclusion-Exclusion Upper Bounds"
type: problem
topic: maths
patterns:
  - combinatorics
  - stars_and_bars
  - inclusion_exclusion
  - generating_functions
tags:
  - dsa/type/problem
  - dsa/topic/maths
  - dsa/pattern/stars_and_bars
  - dsa/pattern/inclusion_exclusion
note_read_min: 12
first_learn_min: 35
recall_min: 8
solve_min: 20
estimate_basis: "Stars & Bars divider partition, non-negative vs positive bounds, variable shift method, and bitmask PIE for upper bounds"
status: unassessed
last_reviewed:
next_review:
---

# Stars and Bars & Linear Equations (PIE Constraints) — Big Tech Interview Field Notes

> **Quick Pitch (Say this before you code)**:
> *"Distributing $N$ identical items across $K$ distinct bins is identical to arranging $N$ stars and $(K - 1)$ divider bars in $N + K - 1$ total positions, yielding $\binom{N + K - 1}{K - 1}$ non-negative integer solutions. Lower bounds ($x_i \ge L_i$) are eliminated by pre-allocating minimums upfront via variable shifts. When upper bounds ($x_i \le U_i$) are present, we invert the constraints to identify violations ($x_i \ge U_i + 1$) and apply the Principle of Inclusion-Exclusion (PIE) with alternating signs to compute the exact valid count in $\mathcal{O}(2^K)$ time."*

---

## 1. Problem Summary & The "Aha!" Moment

* **Problem in Plain English**:
  Given an equation with $K$ distinct variables summing to $N$:
  $$X_1 + X_2 + \dots + X_K = N$$
  How many integer solutions exist where each variable satisfies:
  1. **Standard Non-Negative**: $X_i \ge 0$
  2. **Strictly Positive**: $X_i \ge 1$
  3. **Custom Lower Bounds**: $X_i \ge L_i$
  4. **Upper Bound Ceilings**: $0 \le X_i \le U_i$ (e.g., $X + Y + Z + W = 100$ with $0 \le X, Y, Z, W \le 40$)

* **The Interviewer's Trap (The Naive Nested Loops Trap)**:
  * 🗣️ **Interviewer**: *"Can't we just write nested `for` loops iterating $X_1$ from 0 to 40, $X_2$ from 0 to 40, and check if the sum equals 100?"*
  * 🧑‍💻 **The Real-Talk Pro Answer**: *"That nested brute force takes $\mathcal{O}(U^{K-1})$ time. For $K = 4$ and $U = 40$, $40^3 = 64,000$ operations might pass, but if $N = 10^5$ and $K = 20$, nested loops require $10^{100}$ operations—an instant Time Limit Exceeded (TLE) and stack overflow!
    More importantly, interviewers test whether you can recognize that this is not a simulation problem at all: it is a pure combinatorial counting problem solvable in closed mathematical form in $\mathcal{O}(1)$ or $\mathcal{O}(2^K)$ time using Stars and Bars and PIE."*

* **The Core Mental Leap (The Divider Permutation Insight)**:
  * Imagine $N$ identical stars placed in a line: $\bigstar \;\; \bigstar \;\; \bigstar \;\; \dots \;\; \bigstar$.
  * To divide these $N$ stars into $K$ separate groups, we do not need to build walls or buckets: **we just need $(K - 1)$ divider bars ($|$)**!
  * Every unique sequence of $N$ stars and $(K - 1)$ bars corresponds to one and only one integer solution.
  * Total positions in the sequence = $N + (K - 1)$.
  * Choosing the $(K - 1)$ positions where the divider bars will stand gives the formula immediately:
    $$\binom{N + K - 1}{K - 1}$$

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

* 🚗 **Uber (Dynamic Fleet Surge Dispatch Across Geo-Clusters)**:
  > *"Uber's central dispatch system must assign 100 available driver-partners across 4 high-demand pickup clusters (Downtown, Airport, Tech Park, Suburbs). Due to local staging lot constraints, no single cluster can host more than 40 waiting drivers. In how many distinct ways can dispatch distribute drivers such that all 100 drivers are utilized without exceeding any lot's capacity?"*

* 🏢 **Meta (Microservice Query Quota Load Balancer)**:
  > *"Meta's internal GraphQL gateway receives a batch limit of 100 queries/sec to split across 4 replica service pods. To prevent replica memory saturation, pod auto-throttling enforces a hard ceiling of 40 queries/sec per pod. Count the total valid load distribution vectors $(q_1, q_2, q_3, q_4)$."*

* 🔍 **Google (Google Cloud TPU Cluster VM Core Slicing)**:
  > *"A distributed training job requests exactly 100 TPU v5e accelerator cores divided among 4 rack pods. Each rack pod can physically wire at most 40 cores. The orchestration scheduler needs the exact state-space count to initialize randomized tensor-parallel permutations."*

* 📦 **Amazon (Automated Multi-Truck Warehouse Pallet Allocation)**:
  > *"Amazon Fulfillment Center bots must load 100 identical heavy pallets across 4 delivery tractor-trailers. Axle weight regulations prohibit any single trailer from carrying more than 40 pallets. Find the exact combinatorial possibilities for freight manifests."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

* **Edge Case 1: Insufficient Items to Meet Minimum Requirements ($N < \sum L_i$)**:
  * If the total number of items $N$ is less than the sum of all mandatory minimums, no valid distribution exists.
  * *Verbal declaration*: *"First, I check if $N < \sum L_i$. If we don't have enough stars to satisfy the lower bounds, the answer is immediately 0."*

* **Edge Case 2: Strictly Positive with More Bins Than Stars ($K > N$ with $X_i \ge 1$)**:
  * You cannot give at least 1 star to 10 children if you only have 7 stars.
  * *Verbal declaration*: *"For strictly positive solutions ($X_i \ge 1$), we need at least $K$ stars. If $N < K$, $\binom{N - 1}{K - 1} = 0$."*

* **Edge Case 3: Single Bin ($K = 1$)**:
  * With $K = 1$, $(K - 1) = 0$ dividers. The equation is $X_1 = N$.
  * There is exactly 1 solution if $L_1 \le N \le U_1$, otherwise 0. $\binom{N + 1 - 1}{1 - 1} = \binom{N}{0} = 1$.

* **Edge Case 4: Total Supply Exceeds All Upper Bounds Combined ($N > \sum U_i$)**:
  * By the Pigeonhole Principle, if $N > \sum U_i$, at least one bucket must overflow. No valid assignment can possibly exist. Return 0 immediately.

* **Edge Case 5: 64-bit Integer Overflow During Combinations $\binom{n}{r}$**:
  * Factorials explode rapidly ($21! > 2^{64} - 1$). For exact integer math, compute $\binom{n}{r} = \prod_{i=1}^r \frac{n - i + 1}{i}$ with division at each step, or precompute modular factorials and Fermat's inverse if working modulo $10^9 + 7$.

---

## 4. Common Cross-Questions & Probing Q&A

* 🗣️ **Interviewer**: *"Why does the formula use $K - 1$ dividers instead of $K$?"*
  * 🧑‍💻 **Candidate**: *"Because $K - 1$ dividers cut a linear sequence into exactly $K$ contiguous segments! Think of cutting a loaf of bread: 1 cut produces 2 slices, 2 cuts produce 3 slices, and $K - 1$ cuts produce $K$ slices. A $K$-th divider would create an extra 5th bin that doesn't exist in our equation."*

* 🗣️ **Interviewer**: *"Why can't we solve upper bounds ($X_i \le 40$) the same way we solved lower bounds ($X_i \ge 2$), by simply subtracting from $N$ upfront?"*
  * 🧑‍💻 **Candidate**: *"Lower bounds are independent 'AND' conditions: we can reserve items upfront because every bin must simultaneously receive its minimum. But upper bounds are ceiling caps: saying $X_i \le 40$ means 'do NOT put 41 or more'.
    The negation is an 'OR' condition: a solution is invalid if $X \ge 41 \text{ OR } Y \ge 41 \text{ OR } Z \ge 41 \text{ OR } W \ge 41$.
    Because two or more variables can violate their ceilings simultaneously (e.g., $X = 45, Y = 45, Z = 10, W = 0$), subtracting each violator independently double-counts the overlaps! That's why we must use the alternating signs of the Principle of Inclusion-Exclusion."*

* 🗣️ **Interviewer**: *"What is the time complexity of the PIE approach when $K$ grows large?"*
  * 🧑‍💻 **Candidate**: *"For arbitrary independent upper bounds $(U_1, U_2, \dots, U_K)$, the bitmask PIE visits all $2^K$ subsets of variables, taking $\mathcal{O}(2^K)$ time.
    However, if all upper bounds are identical ($U_i = U$, as in $0 \le X,Y,Z,W \le 40$), all subsets of size $j$ have identical deductions! We can collapse the $2^K$ subsets into a single loop of size $K + 1$ using binomial coefficients $\binom{K}{j}$, reducing time complexity to $\mathcal{O}(K)$!"*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

* 🎯 **Curveball 1: Symmetric Upper Bounds in $\mathcal{O}(K)$**:
  * When all $U_i$ are identical ($U_i = U$), we don't need a bitmask!
  * If $j$ variables violate their bound, the number of ways to pick which $j$ variables violate is $\binom{K}{j}$.
  * Each such case pre-allocates $j \times (U + 1)$ stars.
  * Closed formula:
    $$\text{Valid} = \sum_{j=0}^{\lfloor N / (U + 1) \rfloor} (-1)^j \binom{K}{j} \binom{N - j(U + 1) + K - 1}{K - 1}$$
  * For $N = 100, K = 4, U = 40$: $\lfloor 100 / 41 \rfloor = 2$. We only need 3 terms ($j = 0, 1, 2$)!

* 🎯 **Curveball 2: Non-Unit Coefficients ($2X + 3Y + 5Z = 100$)**:
  * Stars and Bars assumes all variables have coefficient 1 (each star counts as 1).
  * If variables have different coefficients, divider positions no longer map 1-to-1 to sums.
  * *Solution*: Switch to 1D Dynamic Programming (Unbounded Knapsack / Coin Change) with transition `dp[s] += dp[s - coeff]` in $\mathcal{O}(K \cdot N)$ time, or Generating Functions: $[x^N] \frac{1}{(1 - x^2)(1 - x^3)(1 - x^5)}$.

* 🎯 **Curveball 3: Huge $N \le 10^{18}$ with Modulo $P$**:
  * When $N$ exceeds the prime modulo $P$ ($N \ge P$), standard factorial precomputation fails because $N! \equiv 0 \pmod P$.
  * *Solution*: Apply **Lucas' Theorem** to decompose $\binom{n}{r} \pmod P$ into base-$P$ digits: $\binom{n}{r} \equiv \prod \binom{n_i}{r_i} \pmod P$.

---

## 6. Alternative Solutions & Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Overhead | Best Use Case in Interviews |
| :--- | :--- | :--- | :--- | :--- |
| **Nested Brute Force Loops** | $\mathcal{O}(U^{K-1})$ | $\mathcal{O}(1)$ | Trivial | Small $K \le 3$, $U \le 50$. Used only to write quick local assertion test. |
| **Standard Stars & Bars** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Low | Only for $X_i \ge 0$, $X_i \ge 1$, or lower bounds $X_i \ge L_i$. Cannot handle upper bounds. |
| **Bitmask PIE Solver** | $\mathcal{O}(2^K)$ | $\mathcal{O}(1)$ | Medium | $K \le 20$ with arbitrary non-identical upper bounds $(U_1, \dots, U_K)$. |
| **Symmetric Math PIE** | $\mathcal{O}(K)$ | $\mathcal{O}(1)$ | Medium-High | All upper bounds equal ($U_i = U$). Solves $X+Y+Z+W=100, U=40$ in 3 iterations! |
| **Generating Functions / DP** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(N)$ | High | Arbitrary coefficients or very large $K$ where $2^K$ is too slow. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **The Violation Threshold Off-By-One ($U_i$ vs $U_i + 1$)**:
   * If the condition is $X_i \le 40$, the violation is **$X_i \ge 41$**, NOT $X_i \ge 40$!
   * Giving 40 stars to a variable is completely legal. To force an illegal violation, you must allocate at least $40 + 1 = 41$ stars upfront.

2. ⚠️ **Missing Bounds Guard on Remaining Sum**:
   * In PIE, when multiple variables violate, the required deduction can exceed $N$ (e.g., 3 variables needing $3 \times 41 = 123 > 100$).
   * Always check `if (remainingN < 0) continue;` before calling $\binom{n + k - 1}{k - 1}$. Passing negative $n$ into combinations results in garbage memory or crashes!

3. ⚠️ **Integer Truncation in Binomial Calculation**:
   * Never write `res = res * (n - i + 1) / i` using 32-bit `int`, because `res * (n - i + 1)` overflows before the division by `i`. Always use 64-bit `long long` or `__int128`.

---

## 8. Complexity in Plain English

* **Time Complexity**:
  * **Unconstrained / Lower Bounds**: $\mathcal{O}(K)$ arithmetic operations to compute $\binom{N+K-1}{K-1}$, running in under **$0.001$ milliseconds**.
  * **Symmetric PIE ($U_i = U$)**: Exactly $\lfloor N / (U + 1) \rfloor + 1$ iterations. For our 100/40 problem, this is exactly **3 iterations** ($\approx \mathbf{0.0001\text{ ms}}$).
  * **General Bitmask PIE**: Visits $2^K$ states. For $K = 4$, $2^4 = 16$ mask iterations. Each mask does $\mathcal{O}(K)$ bit checks. Total operations = $16 \times 4 = 64$ operations ($\approx \mathbf{0.0002\text{ ms}}$).

* **Space Complexity**:
  * **$\mathcal{O}(1)$ Auxiliary Space**: Only a few scalar registers (`long long validCount, remainingN`). No arrays, no DP tables, zero dynamic memory allocations. Fits in **32 bytes of CPU stack memory**.

---

## 9. C++ Implementation Snippet

```cpp
#include <iostream>
#include <vector>

using namespace std;

// Compute C(n, r) exactly using 64-bit arithmetic
long long nCr(long long n, long long r) {
    if (r < 0 || r > n || n < 0) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n - r) r = n - r;
    long long res = 1;
    for (long long i = 1; i <= r; ++i) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

// Theorem 1: Non-negative solutions to x_1 + ... + x_k = n
long long starsAndBars(long long n, long long k) {
    if (n < 0 || k <= 0) return 0;
    return nCr(n + k - 1, k - 1);
}

// Solve X + Y + Z + W = 100 with 0 <= X,Y,Z,W <= 40 via Symmetric PIE
long long solveFourVariablesSymmetric() {
    long long N = 100, K = 4, U = 40;
    long long total = 0;

    for (int j = 0; j <= K; ++j) {
        long long deduction = (long long)j * (U + 1);
        if (N - deduction < 0) break;

        long long ways = nCr(K, j) * starsAndBars(N - deduction, K);
        if (j % 2 == 0) {
            total += ways; // Add even intersections (+S0, +S2)
        } else {
            total -= ways; // Subtract odd intersections (-S1, -S3)
        }
    }
    return total; // Yields exactly 33,551
}

int main() {
    cout << "Valid solutions: " << solveFourVariablesSymmetric() << endl;
    return 0;
}
```
