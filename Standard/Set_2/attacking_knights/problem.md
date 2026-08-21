# Non-Attacking Knights on $N \times M$ Board

## 1. Problem Summary & Core Pattern

Given an $N \times M$ chessboard, find the number of ways to place 2 distinct (ordered) knights on the board such that they **do not attack each other**, modulo $10^9 + 7$. **Core pattern: Combinatorics / Complementary Counting (Total Placements - Attacking Placements)** — total ordered placements is $(NM)(NM - 1)$. Every pair of attacking knights forms the opposite corners of a $2 \times 3$ or $3 \times 2$ bounding rectangle, allowing closed-form $O(1)$ computation.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"In a city discretized into an $N \times M$ grid, two emergency response patrol units must be positioned at distinct stations such that neither is within an 'L-shaped' immediate interference zone (knight move distance) of the other. Compute the total valid station assignments modulo $10^9 + 7$."*
- 🏢 **Meta**: *"Two microservices are scheduled on a 2D cluster matrix of size $N \times M$. If placing services on an L-shaped coordinate offset causes cross-rack network congestion, find the number of collision-free placement pairs."*
- 🔍 **Google**: *"Compute the number of non-attacking two-knight placements on an $N \times M$ grid in $O(1)$ time where $N, M \le 10^9$. Ensure proper 64-bit arithmetic and modulo handling."*
- 📦 **Amazon**: *"Two automated warehouse robots navigate an $N \times M$ grid. To avoid collision bottlenecks, their starting dropoff stations cannot be an L-step apart. Find the number of valid ordered station pairs."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$N = 1$ or $M = 1$ (1D Strip)**: Knights cannot execute an L-shaped jump. Attacking placements $= 0$. Total valid ways $= (NM)(NM - 1) \pmod{\text{MOD}}$.
- **$2 \times 2$ Board**: No knight move fits inside a $2 \times 2$ square. Attacking placements $= 0$. Total valid ways $= 4 \times 3 = 12$.
- **$2 \times 3$ or $3 \times 2$ Board**: The minimal board size where attacks first appear (each $2 \times 3$ block contributes 2 unordered / 4 ordered attacking pairs).
- **Large Inputs ($N, M \le 10^9$)**: $N \times M$ overflows 32-bit signed integers ($> 2 \times 10^9$) and its square overflows 64-bit without intermediate modulo operations.
- **Negative Modulo Subtraction**: `(total - attacking) % MOD` can evaluate to a negative number in C++; must compute `(total - attacking + MOD) % MOD`.

---

## 4. Follow-up Questions (Round 2)

1. **Unordered vs Ordered Pairs**: *"How does the answer change if the two knights are identical/indistinguishable?"* (Divide both total combinations $\binom{NM}{2}$ and attacking pairs by 2; total attacking pairs becomes $2(N-1)(M-2) + 2(N-2)(M-1)$).
2. **$K$ Non-Attacking Knights ($K > 2$)**: *"How would you count non-attacking configurations for $K$ knights on an $N \times M$ board?"* (Requires Dynamic Programming with Profile/Bitmask representation of 2 previous rows, or finding the Maximum Independent Set on a bipartite knight graph).
3. **Toroidal Chessboard (Wraparound Boundaries)**: *"What if the board wraps around horizontally and vertically like a torus?"* (Every cell has exactly 8 valid knight attacks regardless of boundaries; each cell pair can be computed uniformly as $8NM$ attacking configurations).

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why does every $2 \times 3$ and $3 \times 2$ subgrid contain exactly 2 attacking knight pairs?**
> A $2 \times 3$ block has corners $(0, 0)$ to $(1, 2)$ (attack 1) and $(1, 0)$ to $(0, 2)$ (attack 2). Because a knight move requires $(\Delta r, \Delta c) \in \{(1, 2), (2, 1)\}$, every attacking pair is uniquely bounded by either a $2 \times 3$ or $3 \times 2$ rectangle.

**Q: Why is the multiplier 4 in `4 * (N-1) * (M-2)` instead of 2?**
> The problem asks for **ordered** placements of two distinct knights $(K_1, K_2)$. A $2 \times 3$ rectangle contains 2 unordered attacking pairs, each yielding 2 ordered permutations $(K_1 \text{ at } A, K_2 \text{ at } B)$ and $(K_1 \text{ at } B, K_2 \text{ at } A)$. Thus $2 \times 2 = 4$ ordered assignments per subgrid.

**Q: How many $2 \times 3$ subgrids fit on an $N \times M$ board?**
> The top-left corner of a $2 \times 3$ block can be placed at row indices $0 \le r \le N - 2$ ($N - 1$ choices) and column indices $0 \le c \le M - 3$ ($M - 2$ choices). By the multiplication rule, there are $(N - 1)(M - 2)$ such subgrids.

---

## 6. Alternative Solutions & Trade-off Table

### A. Closed-Form Complementary Counting ($O(1)$ — Optimal)

```cpp
long long countNonAttackingKnights(long long N, long long M, long long MOD) {
    long long total = ((N % MOD) * (M % MOD)) % MOD;
    long long total_pairs = (total * (total - 1 + MOD)) % MOD;

    long long attacking = 0;
    if (N >= 2 && M >= 3) {
        long long count_2x3 = ((N - 1) % MOD) * ((M - 2) % MOD) % MOD;
        attacking = (attacking + 4LL * count_2x3) % MOD;
    }
    if (N >= 3 && M >= 2) {
        long long count_3x2 = ((N - 2) % MOD) * ((M - 1) % MOD) % MOD;
        attacking = (attacking + 4LL * count_3x2) % MOD;
    }

    return (total_pairs - attacking + MOD) % MOD;
}
```

### B. Cell-by-Cell Attack Degree Summation ($O(1)$ Formula)

```cpp
// Sum the number of knight attack targets for all cells on board:
// Corner cells (deg 2), edge-adjacent (deg 3, 4, 6), interior cells (deg 8).
// Attacking pairs = sum of degrees = 4(N-1)(M-2) + 4(N-2)(M-1).
```

### Trade-off Table

| Approach | Time Complexity | Space Complexity | Risk of Arithmetic Overflow | Best Use Case |
|---|---|---|---|---|
| Complementary Subgrid Counting | $O(1)$ | $O(1)$ | Low with proper `% MOD` | Standard interview optimal solution |
| Degree Summation by Cell Classes | $O(1)$ | $O(1)$ | High (tedious algebra) | Alternative mathematical derivation |
| Brute Force Grid Simulation | $O((NM)^2)$ | $O(NM)$ | Minimal | Verification on small boards ($N, M \le 50$) |

---

## 7. Bugs & Pitfalls to Avoid

- **Negative modulo arithmetic in C++**: `(total - attacking) % MOD` yields a negative number if `total < attacking`. Always add `+ MOD` before taking `% MOD`: `(total - attacking + MOD) % MOD`.
- **Integer overflow before modulo**: Computing `N * M` using 32-bit signed `int` causes integer overflow when $N, M \approx 10^5$. Always cast to `long long` (`1LL * N * M`).
- **Ignoring board dimension bounds**: If $N = 1$ and $M = 5$, computing $(N - 1)(M - 2)$ is $0$, but if $N < 1$ or $M < 2$, formulas without guards can produce negative factors. Always check `N >= 2 && M >= 3` before adding.

---

## 8. Time & Space Complexity

- **Time Complexity**: $O(1)$ — Exact constant number of elementary algebraic operations and modulo reductions.
- **Auxiliary Space**: $O(1)$ — No data structures or recursion frames allocated.
