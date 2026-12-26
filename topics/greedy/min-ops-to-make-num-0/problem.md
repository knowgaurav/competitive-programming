---
title: Minimum Operations to Reduce an Integer to 0
aliases:
- Min Operations to Reduce an Integer to 0
- Minimum Operations to Make Number 0
- LeetCode 2571
- Non-Adjacent Form
type: problem
topic: greedy
patterns:
- bit_manipulation_greedy
tags:
- dsa/type/problem
- dsa/topic/greedy
- dsa/pattern/bit_manipulation_greedy
note_read_min: 3
first_learn_min: 25
recall_min: 6
solve_min: 15
estimate_basis: Greedy bitwise elimination with consecutive set bit carry propagation
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: fdff03cb-1dd0-5a16-857b-58a694997868
---

# Minimum Operations to Reduce an Integer to 0

[Home](../../../Study_Home.md) · [Greedy](../README.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 25 min · timed re-solve 15 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Bitwise Greedy NAF — main](bitwise-greedy-naf.md) | $\mathcal{O}(\log n)$ / $\mathcal{O}(1)$ | 4 min |

**Problem in plain English:** Given a positive integer $n$, you can add or subtract any power of 2 ($2^i$ where $i \ge 0$) at each step. Return the minimum number of operations to reduce $n$ to 0.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “This is the signed binary representation problem known as canonical Non-Adjacent Form (NAF). In binary, a contiguous block of $k$ ones ($k \ge 2$) can be collapsed via a single addition at the lowest set bit: adding $2^i$ triggers a ripple carry that replaces $k$ ones with a single 1 at position $i+k$. If the lowest set bit is isolated, subtracting $2^i$ clears it in one step. Scanning from right to left greedily makes the optimal choice in $\mathcal{O}(\log n)$ time and $\mathcal{O}(1)$ auxiliary space.”

### 1. Concept — what knowledge applies?

**Canonical Non-Adjacent Form (NAF) & Greedy Bit Collapsing:** Any integer can be uniquely represented in signed binary digits $\{-1, 0, 1\}$ such that no two non-zero digits are adjacent. This representation strictly minimizes the Hamming weight (number of operations).

### 2. Framework — how do I recognize it?

- Both addition and subtraction of powers of 2 allowed $\to$ signed binary representation / Booth's multiplication principle.
- Run of $\ge 2$ consecutive set bits (`...11`) $\to$ addition carries across the cluster ($2^{k+1} - 2^0$), transforming $k$ subtractions into 1 add + 1 subtract.
- Isolated set bit (`...01`) $\to$ direct subtraction clears the bit without polluting higher positions.

**Real-World Analogies:**
- 🚗 **Uber / Cashier Change:** Paying an amount using powers-of-two denominations; choosing between exact payment and paying a larger bill to receive change.
- ⚡ **Google / Hardware ALU:** Booth's multiplier encoding to skip long chains of 1s and save clock cycles.
- 📦 **Amazon Package Bin Packing:** Minimizing binary weight containers for order fulfillment.

### 3. Form — which reusable solution shape?

Greedy right-to-left bit inspection using lowest set bit and single-bit lookahead.

**Key Invariant:** At each step, $n > 0$. We eliminate or collapse the lowest set bit such that the total remaining non-zero signed bits strictly decreases towards minimal NAF.

**Steps:**
1. Find lowest set bit position: `right_set_bit` such that `(1 << right_set_bit) & n != 0`.
2. Look at immediate neighbor: `next_left = right_set_bit + 1`.
3. If `(1 << next_left) & n` is set (run of $\ge 2$ ones):
   - $n \leftarrow n + (1 \ll \text{right\_set\_bit})$ (collapses cluster via carry).
4. Else (isolated 1):
   - $n \leftarrow n - (1 \ll \text{right\_set\_bit})$ (clears isolated bit).
5. Increment `res += 1` and repeat until $n = 0$.

### 4. Tactics — what should I reuse elsewhere?

- **Lowest Set Bit Isolation:** In C++, `n & -n` or `__builtin_ctz(n)` finds the lowest set bit in $\mathcal{O}(1)$ time.
- **Two-Bit Lookahead:** Testing `(n >> right_set_bit) & 3 == 3` immediately flags a run of $\ge 2$ set bits.
- **Bit-Parallel Popcount Formula:** In competitive programming, `__builtin_popcount(n ^ (3 * n))` computes the answer in $\mathcal{O}(1)$ operations because $3n = 2n + n$ induces carries precisely at the start and end of blocks of consecutive 1s.

### 5. Mistakes & distinctions — what could go wrong?

- **Subtract-Only Blindness:** Greedily subtracting the lowest set bit reduces to `popcount(n)` operations. For $n = 7$ (`0b111`), subtract-only takes 3 ops ($7 - 4 - 2 - 1 = 0$), whereas $+1$ then $-8$ takes only 2 ops ($7 + 1 = 8, 8 - 8 = 0$).
- **Adding to Isolated Bits:** For $n = 4$ (`0b100`), adding 4 gives 8, requiring a second operation. Isolated bits must always be subtracted.
- **Run of Exactly Two 1s:** For $n = 6$ (`0b110`), adding gives $6 + 2 = 8$ (2 ops) and subtracting gives $6 - 2 = 4$ (2 ops). Both yield 2 ops, but adding is optimal because the carry might merge with higher set bits.
- **Integer Overflow:** $n \le 10^5 < 2^{17}$. Adding never exceeds $2^{18}$, so 32-bit signed integers never overflow.

**Complexity:**
- **Time Complexity:** $\mathcal{O}(\log n)$ — at most $\approx 18$ iterations, each loop takes $\mathcal{O}(\log n)$ bit shifts.
- **Auxiliary Space:** $\mathcal{O}(1)$ — constant memory.

**Round 2 / alternative trade-offs:**
- **BFS Shortest Path:** Graph BFS from $n$ to 0 over states $n \pm 2^i$ guarantees minimum operations, but costs $\mathcal{O}(n)$ time and $\mathcal{O}(n)$ memory — impractical for large $n$.
- **Bitwise Trick `popcount(n ^ (3 * n))`:** Runs in $\mathcal{O}(1)$ time and requires 0 loop cycles, but harder to intuitively justify to an interviewer without Booth's algorithm background.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — greedy choice on two consecutive 1s, NAF equivalence, and popcount proof</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why is adding always optimal when there are exactly two consecutive 1s?**
   For $k=2$ (e.g. $6 = 0b110$), adding gives $6+2=8$ (1 add + 1 sub = 2 ops). Subtracting gives $6-2-4=0$ (2 ops). The cost is identical, but adding carries a 1 upward, which can merge with another existing higher 1 (e.g., in $14 = 0b1110$, adding 2 ripples through all 1s), strictly reducing future operations.

2. **Why does `__builtin_popcount(n ^ (3 * n))` work?**
   $3n = 2n + n$. In binary addition of $n$ and $2n$, carries occur at contiguous runs of ones. The XOR `n ^ (3 * n)` flags the exact bit positions where transitions and carries start and end, precisely matching the non-zero digits in canonical Non-Adjacent Form.

3. **Can adding ever cause an infinite loop?**
   No. Adding $(1 \ll \text{right\_set\_bit})$ to a cluster of $\ge 2$ ones zeroes out at least two lower bit positions and sets at most one higher bit. The lowest set bit strictly shifts to higher positions, guaranteeing termination in at most $\log_2(n) + 2$ steps.
</details>
