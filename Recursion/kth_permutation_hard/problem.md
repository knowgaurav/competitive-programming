---
title: "K-th Permutation Sequence (Hard / Large N)"
aliases:
  - "Permutation Sequence Hard"
  - "Kth Permutation Large N"
  - "Factoradic Permutation"
  - "CSES Permutation Rank"
type: problem
topic: recursion
patterns:
  - factoradic
  - divide_and_conquer
tags:
  - dsa/type/problem
  - dsa/topic/recursion
  - dsa/pattern/factoradic
  - dsa/pattern/divide_and_conquer
note_read_min: 10
first_learn_min: 45
recall_min: 12
solve_min: 25
estimate_basis: "Factorial block division (Factoradic) with prefix invariance optimization for large N (N up to 10^5, K up to 10^9)"
status: unassessed
last_reviewed:
next_review:
---

# K-th Permutation Sequence (Hard / Large N) — Big Tech Interview Field Notes

[Study home](../../Study_Home.md) · [Recursion roadmap](../../Topics/Recursion.md) · [Factoradic pattern](../../Patterns/factoradic.md)

**Study budget (mentor estimate):** learn 45 min · recall 12 min · timed re-solve 25 min.
**This file:** about 10 min to read, included in the learning budget.

| Implemented approach | Visual guide | Source implementation | Time / space | Guide reading budget |
| :--- | :--- | :--- | :--- | :--- |
| Suffix Factoradic with Prefix Invariance | [Frozen prefix and recursive decoding](./suffix_factoradic.md) | [`build_kth_permutation` in solution.cpp](./solution.cpp) | $\mathcal{O}(N + S^2)$ with $S \le 13$ / $\mathcal{O}(N)$ answer + $\mathcal{O}(S)$ working storage | 16 min |

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this before you code)**:
> *"Instead of generating permutations up to $K$, observe that $13! = 6.22 \times 10^9 > 10^9 \ge K$. For any $N > 13$, the leading $N - 13$ numbers never change from their natural sorted order across the first $K$ permutations. We freeze that prefix in $\mathcal{O}(N)$ time and decode the active 13-element suffix using the Factorial Number System (Factoradic) via recursive division and remainder in $\mathcal{O}(S^2)$ time."*

---

## 1. Problem Summary & The "Aha!" Moment

### Problem in Plain English
You are given two integers: $N$ (the number of elements $\{1, 2, \dots, N\}$) and $K$ (a 1-based index). You need to return the $K$-th lexicographically smallest permutation of these $N$ integers.

In standard introductory problems (like LeetCode 60), $N \le 9$. In Big Tech production interviews and competitive benchmarks, **$N$ is large (up to $10^5$ or $10^6$)**, while $K$ is bounded by a 32-bit or 64-bit integer (e.g., $K \le 10^9$).

```
Input: N = 100000, K = 3
The saved loop chooses S = 3 because 2! < 3 <= 3!
Prefix of 99997 elements is static: [1, 2, 3, ..., 99997]
Active suffix: [99998, 99999, 100000]
Result: [1, 2, 3, ..., 99997, 99999, 99998, 100000]
```

### The Interviewer's Trap: The Combinatorial Wall
Why do common textbook ideas instantly fail?

1. **`next_permutation` $K - 1$ times**:
   - Advancing one permutation takes $\mathcal{O}(N)$ operations.
   - The general worst-case bound is $\mathcal{O}(KN)$. Under this problem's bounded rank, the changing suffix is small, so many calls touch far fewer than $N$ elements. Even so, making nearly a billion calls is unnecessary; direct decoding takes only $S$ selections. No wall-clock benchmark is asserted here.
2. **Computing Full $N!$ and Decoding all $N$ positions**:
   - $20! \approx 2.43 \times 10^{18}$ fits in signed 64-bit arithmetic; $21!$ exceeds even the unsigned 64-bit range.
   - Huge factorials require arbitrary-precision arithmetic, which is unnecessary when the requested rank is bounded.
   - Even if you tried maintaining all $10^5$ elements in a dynamic structure (like an ordered set or array), repeatedly removing elements would take $\mathcal{O}(N^2)$ or $\mathcal{O}(N \log N)$ overhead when only a tiny fraction of elements actually change.

### The Core Mental Leap: Two Structural Insights

![A concrete n=8, k=17 prefix freeze and suffix-block selection](./assets/suffix_factoradic_diagram1_frozen_prefix.svg)

The green prefix goes directly into the answer; only the blue suffix needs factorial-block decoding. Follow the [visual walkthrough](./suffix_factoradic.md) for the full state trace.

#### Insight 1: Suffix Isolation via the "Frozen Prefix" Principle
How many permutations can be formed using only the last $S$ elements? Exactly $S!$.
- $10! = 3,628,800$
- $12! = 479,001,600$
- $13! = 6,227,020,800 > 10^9 \ge K$

For $N > 13$, the first $N - 13$ values remain fixed across the first $10^9$ permutations. The saved implementation does better for smaller ranks: it chooses the smallest $S \le N$ with $S! \ge K$, assuming a valid rank.
- Numbers $1, 2, \dots, N - S$ will strictly occupy positions $1, 2, \dots, N - S$ in natural ascending order.
- We directly write this static prefix into our result array in $\mathcal{O}(N)$ time without any division, sorting, or tree lookups.

#### Insight 2: The Factoradic / Factorial Number System
For the active suffix of size $S \le 13$, the permutation space is partitioned into $S$ equal blocks, each of size $(S - 1)!$.
If we convert $K$ to a 0-based rank $R = K - 1$:
1. **Quotient selects the digit**:
   $$\text{selected\_index} = \left\lfloor \frac{R}{(S - 1)!} \right\rfloor$$
   We take `numbers[selected_index]` and append it to our answer.
2. **Remove selected candidate**:
   Remove `numbers[selected_index]` from our active pool.
3. **Remainder yields the next rank**:
   $$R' = R \pmod{(S - 1)!}$$
4. **Recurse / Loop**:
   Repeat for the remaining $S - 1$ elements with $(S - 2)!$.

Because $S \le 13$, vector erasure shifts at most $S(S-1)/2 \le 78$ elements across the whole decoder. There are also $S$ selections and arithmetic operations. These are structural counts, not CPU instruction counts or measured timings.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

These are hypothetical interview practice scenarios, not claims about company production systems or measured performance.

| Company | Interview practice scenario |
| :--- | :--- |
| 🚗 **Uber** | **Deterministic Driver Dispatch Queue Rebalancing**<br>Imagine a simulation with 100,000 driver IDs and a reproducible experiment rank K ≤ 10⁹. Generate that ordering directly by keeping the fixed prefix and decoding the small suffix. |
| 🏢 **Meta** | **A/B Testing Cohort Ranking on Sharded Feed Items**<br>When testing candidate ranking variations across 50,000 posts, each experimental variant $K$ maps to an exact deterministic permutation of candidate posts. Because $K$ is bounded, top post ranks never invert, avoiding full feed re-ranking across millions of concurrent requests. |
| 🔍 **Google** | **Distributed Shard Layout & Chunk Replica Permutations**<br>A cluster storage manager indexes $10^5$ chunk replicas across disk arrays. For disaster recovery simulations, chunk placement uses a deterministic permutation index $K$. Isolating the invariant prefix enables immediate generation of shard topologies without big-integer math. |
| 📦 **Amazon** | **Automated Warehouse Kiva Robot Routing Sequence**<br>An automated fulfillment center organizes $100,000$ storage bins. Pickers traverse items according to route rank $K$. Rather than storing billions of routing tables in cache, workers stream the exact traversal on demand in pure linear time. |

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

- **$K = 1$ (Identity Permutation)**:
  - If $K = 1$, the zero-based rank is $R = 0$. The suffix count is $0$.
  - The prefix fills all $N$ elements in sorted order $1, 2, \dots, N$. The suffix recursion exits immediately without modifying anything.
  - *Say to interviewer:* *"When $K = 1$, zero-based rank is 0, so no suffix elements permute; the algorithm emits the natural identity sequence $1 \dots N$ in $\mathcal{O}(N)$."*
- **Small $N$ ($N \le 13$)**:
  - The loop may stop before $S = N$ if a smaller factorial already covers $K$.
  - For $N = 5, K = 6$, $S = 3$ and the prefix is `[1,2]`. For $N = 3, K = 6$, all three elements enter the decoder.
  - *Say to interviewer:* *"Small N does not force an empty prefix; I stop at the smallest sufficient suffix, or at N."*
- **Factorial 64-bit Multiplication Overflow**:
  - Calculating factorials dynamically via `next_factorial = factorial.back() * suffix_count` can overflow 64-bit integers if $S$ exceeds 20.
  - *Say to interviewer:* *"Under K ≤ 10⁹, the largest product is 12! × 13, which fits in long long. The cap preserves the stopping comparison. Clamping after multiplication alone would not protect arbitrary larger inputs from overflow."*
- **1-based vs 0-based Rank Off-by-One**:
  - In 1-based indexing, if $K = (S - 1)!$, division $K / (S - 1)!$ yields $1$ instead of $0$, selecting the second element prematurely and leaving a remainder of $0$.
  - *Say to interviewer:* *"I will convert $K$ to a 0-based rank `k - 1` right at the start. This ensures integer division and modulo match 0-indexed vector positions perfectly."*
- **Boundary Modulo with Block Size $= 1$**:
  - When reaching the final element, remaining elements count is 0, and $0! = 1$.
  - Division by $1$ yields index 0, and modulo by $1$ yields 0. `factorial[0]` must be pre-populated with `1` to prevent divide-by-zero crashes.

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Dialogue 1: Why Cap Factorials?
- **Interviewer Asks**: *"Why do you clamp your factorials at `min(next_factorial, max_k_value + 1)` instead of letting them compute naturally?"*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"For the stopping test, every count above 10⁹ is already large enough. The supported bound keeps the largest multiplication within long long. The decoder only reads exact block sizes through 12!, so the capped 13! does not alter its divisions."*

### 🗣️ Dialogue 2: Is Vector Erase Acceptable Here?
- **Interviewer Asks**: *"In `build_kth_permutation`, you do `numbers.erase(numbers.begin() + selected_index)`. Removing from an arbitrary vector is $\mathcal{O}(M)$ because elements must shift. Isn't that an efficiency concern?"*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"An arbitrary large candidate vector could cost O(N²) in shifts. Here numbers contains at most 13 values, so all erasures together shift at most 78 elements. A tree adds complexity without improving our O(N) total bound, which already includes writing the answer."*

### 🗣️ Dialogue 3: Why Recursion over Iteration?
- **Interviewer Asks**: *"Could you implement the suffix decoder iteratively? Why did you pick recursion?"*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"Recursion follows one choice, then solves the smaller remaining pool. There are S selections plus the empty-pool call, so depth is at most 14 calls under this bound. The vectors are shared references. Iteration would remove the stack while keeping the same time bound; actual stack bytes depend on the compiler."*

### 🗣️ Dialogue 4: What if $K$ Exceeds $N!$?
- **Interviewer Asks**: *"What happens if the user inputs $N = 3, K = 10$? There are only $3! = 6$ permutations."*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"The saved code assumes 1 ≤ K ≤ N! and K ≤ 10⁹; it has no validation guard. N = 3, K = 10 attempts an out-of-range candidate index. If invalid inputs are allowed, I would validate those bounds before decoding, without computing a huge exact N!."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: $K \le 10^{18}$ (64-Bit Integer Range)
- **Escalation**: What if $K$ can be up to $10^{18}$?
- **Pro Solution**:
  - Since $20! \approx 2.43 \times 10^{18} > 10^{18}$, the suffix length increases from $13$ to at most $20$.
  - The static prefix now freezes $N - 20$ elements.
  - The vector erase operates on at most 20 elements ($20^2 / 2 \approx 200$ operations).
  - The exact same code works simply by setting `max_k_value = 2000000000000000000LL`!

### Curveball 2: $N \le 10^5$ and $K$ is Large (Arbitrary Full Permutation Unranking)
- **Escalation**: What if $S = N = 10^5$ (i.e. all elements can permute)?
- **Pro Solution**:
  - Here, $\mathcal{O}(N^2)$ vector erase is too slow.
  - We use a **Binary Indexed Tree (Fenwick Tree)** or GNU C++ PBDS `ordered_set`:
    1. Initialize a Fenwick tree with $1$ at every index from $1$ to $N$.
    2. To find the $i$-th remaining element, use binary lifting over the Fenwick tree in $\mathcal{O}(\log N)$ time.
    3. Update the tree at that index by $-1$ in $\mathcal{O}(\log N)$ time.
  - Candidate selection and removal drop from $\mathcal{O}(N^2)$ to $\mathcal{O}(N \log N)$. An arbitrary rank for this many elements also requires big-integer arithmetic; its cost is additional, and the saved code does not implement this variant.

### Curveball 3: The Inverse Problem (Permutation to Lexicographic Rank)
- **Escalation**: Given an arbitrary permutation of $1 \dots N$, find its 1-based rank $K$.
- **Pro Solution**:
  - This is computing the **Lehmer code** of the permutation.
  - For each position $i$ from $1$ to $N$, determine how many numbers to the right are strictly smaller than $P[i]$. Let this count be $c_i$.
  - The exact 0-based rank is $\sum_{i=1}^{N} c_i \cdot (N - i)!$. Add 1 for a 1-based rank. Use modulo M only when the requested output is a rank modulo M; it cannot preserve the exact rank in general.
  - Counting smaller elements to the right is solved in $\mathcal{O}(N \log N)$ using a Fenwick tree or merge sort.

---

## 6. Alternative Solutions & Trade-off Matrix

### Core Algorithm Implementation Pattern
```cpp
using namespace std;

// 1. Suffix length determination (S <= 13 because 13! > 10^9)
while(suffix_count < n && factorial.back() < k) {
    suffix_count++;
    factorial.push_back(min(factorial.back() * suffix_count, max_k_value + 1));
}

// 2. Direct emission of the frozen prefix: O(N)
int prefix_count = n - suffix_count;
for(int i = 1; i <= prefix_count; i++) answer.push_back(i);

// 3. Suffix candidate pool: O(S)
vector<int> numbers;
for(int i = prefix_count + 1; i <= n; i++) numbers.push_back(i);

// 4. Recursive factoradic decomposition: O(S^2); at most 78 element shifts
build_kth_permutation(k - 1, factorial, numbers, answer);
```

### Approach Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **`next_permutation` Brute Force** | $\mathcal{O}(K \cdot N)$ general worst-case upper bound | $\mathcal{O}(1)$ beyond the permutation | Trivial | Small ranks; repeated calls are unnecessary for large K. |
| **Naive Full Factoradic on Array** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N)$ | Low | Fine for LeetCode 60 ($N \le 9$), but TLE when $N = 10^5$. |
| **Prefix Invariance + Suffix Factoradic (Our Solution)** | $\mathcal{O}(N + S^2) \approx \mathcal{O}(N)$ | $\mathcal{O}(N)$ output, $\mathcal{O}(S)$ stack | Medium | **Optimal choice for Big Tech interviews** when $N$ is large and $K \le 10^9$. |
| **Fenwick Tree / PBDS Unranking** | $\mathcal{O}(N \log N)$ selection/removal work, plus rank arithmetic | $\mathcal{O}(N)$, plus rank storage | High | Useful when the whole candidate pool is large; arbitrary-precision rank arithmetic has additional cost. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

- ⚠️ **Zero-based vs One-based Rank**:
  If you forget `k - 1`, input $K = 6$ on a 3-element block of size $2! = 2$ gives $6 / 2 = 3$, which is an out-of-bounds index for a 3-element array $\{0, 1, 2\}$! Always subtract 1 immediately.
- ⚠️ **Neglecting $0! = 1$**:
  When one element remains, `remaining_count = 0`. If `factorial[0]` is not set to `1`, division by `factorial[0]` causes a fatal Division by Zero runtime crash.
- ⚠️ **Over-allocating Prefix Elements**:
  Remember that prefix numbers are $1 \dots (N - S)$, and suffix numbers are $(N - S + 1) \dots N$. Double-check boundary bounds so that no number is duplicated or omitted.
- ⚠️ **Modifying the Factorial Vector in Recursion**:
  Pass `const vector<long long>& factorial` by reference. Never recompute or copy the factorial array on every recursive frame.

---

## 8. Complexity in Plain English

### Time Complexity: $\mathcal{O}(N + S^2) = \mathcal{O}(N)$
- **Factorial Precomputation**: $\mathcal{O}(S)$ where $S \le 13$. Takes at most 13 multiplication steps.
- **Prefix Generation**: Exactly $N - S$ iterations of pushing a single integer. Takes $\mathcal{O}(N)$ operations.
- **Active Suffix Allocation**: $S$ push operations $\to \mathcal{O}(S)$ operations.
- **Recursive Factoradic Solver**: $S$ selection calls plus one empty-pool call. Each selection performs division, remainder, append, and erase. At most $S(S-1)/2 \le 78$ candidate elements shift across all erasures.
- **Output**: Printing visits all $N$ values. Total time is $\mathcal{O}(N + S^2)$; no runtime benchmark is supplied.

### Space Complexity: $\mathcal{O}(N)$ Output + $\mathcal{O}(S)$ Auxiliary RAM
- **Output Storage**: `answer` vector takes $\mathcal{O}(N)$ memory ($100,000 \times 8\text{ bytes} \approx 800\text{ KB}$).
- **Auxiliary Call Stack**: At most $S+1 \le 14$ simultaneous calls including the base case, using $\mathcal{O}(S)$ space. Stack bytes depend on the build.
- **Working Memory**: `numbers` has at most 13 elements; `factorial` has at most 14 entries. Both are shared by reference in recursion.
- **Total Memory**: $\mathcal{O}(N)$ including `answer`; $\mathcal{O}(S)$ excluding it. Element storage estimates omit vector capacity overhead and allocator metadata.
