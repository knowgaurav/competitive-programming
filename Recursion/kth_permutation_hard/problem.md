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

| Implemented approach | Source implementation | Time / auxiliary space | Key pruning / indexing mechanism |
| :--- | :--- | :--- | :--- |
| Suffix Factoradic with Prefix Invariance | [`build_kth_permutation` in solution.cpp](./solution.cpp) | $\mathcal{O}(N + S^2)$ with $S \le 13$ ($\approx \mathcal{O}(N)$ linear time) / $\mathcal{O}(N)$ output + $\mathcal{O}(S)$ recursion stack | Factorial block division + static prefix freeze ($13! > 10^9$) |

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
Prefix of 99987 elements is static: [1, 2, 3, ..., 99987]
Only the last 13 elements ever permute: [99988, 99989, ..., 100000]
Result generated in < 5 milliseconds!
```

### The Interviewer's Trap: The Combinatorial Wall
Why do common textbook ideas instantly fail?

1. **`std::next_permutation` $K - 1$ times**:
   - Advancing one permutation takes $\mathcal{O}(N)$ operations.
   - For $K = 10^9$ and $N = 10^5$, this requires $(10^9 - 1) \times 10^5 = 10^{14}$ operations. It would run for **over 27 hours** and immediately trigger a Time Limit Exceeded (TLE).
2. **Computing Full $N!$ and Decoding all $N$ positions**:
   - $20! \approx 2.43 \times 10^{18}$, which already saturates a 64-bit integer (`unsigned long long`).
   - For $N = 10^5$, $N!$ has over $450,000$ digits! Computing or storing arbitrary-precision numbers in an interview is an immediate dead end.
   - Even if you tried maintaining all $10^5$ elements in a dynamic structure (like an ordered set or array), repeatedly removing elements would take $\mathcal{O}(N^2)$ or $\mathcal{O}(N \log N)$ overhead when only a tiny fraction of elements actually change.

### The Core Mental Leap: Two Structural Insights

```
Elements:  1   2   3  ...  (N - S)  │  (N - S + 1)  ...  N
           └─────────────────────┘  │  └──────────────────┘
            FROZEN STATIC PREFIX    │    ACTIVE SUFFIX
          (Never changes order!)    │  (Decoded via Factoradic)
                 O(N - S)           │          O(S^2)
```

#### Insight 1: Suffix Isolation via the "Frozen Prefix" Principle
How many permutations can be formed using only the last $S$ elements? Exactly $S!$.
- $10! = 3,628,800$
- $12! = 479,001,600$
- $13! = 6,227,020,800 > 10^9 \ge K$

Because $13!$ exceeds our maximum possible rank $K$, the elements before the final 13 positions **never change their positions**!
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

Because $S \le 13$, erasing from a vector takes at most 13 operations per step, requiring $\sum_{i=1}^{13} i \approx 91$ operations in total. The entire suffix is solved in microseconds.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

| Company | Production Context & Engineering Scenario |
| :--- | :--- |
| 🚗 **Uber** | **Deterministic Driver Dispatch Queue Rebalancing**<br>In autonomous matching simulations, 100,000 driver IDs $1 \dots N$ are ordered into candidate dispatch permutations. For reproducibility across audit batches, a dispatcher requests the $K$-th lexicographical permutation ($K \le 10^9$). Computing all permutations is impossible in real time; recognizing that high-ranking driver slots remain static isolates changes to the tail queue in sub-millisecond time. |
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
  - The suffix count $S$ reaches $N$ before $S! \ge K$.
  - The prefix count is $N - S = 0$. The prefix loop executes zero times, and all $N$ elements enter the factoradic recursive solver.
  - *Say to interviewer:* *"If $N \le 13$, the prefix is empty; the factoradic solver operates directly on all $N$ elements without branch divergence."*
- **Factorial 64-bit Multiplication Overflow**:
  - Calculating factorials dynamically via `next_factorial = factorial.back() * suffix_count` can overflow 64-bit integers if $S$ exceeds 20.
  - *Say to interviewer:* *"To guarantee no 64-bit integer overflow, I cap computed factorials at `max_k_value + 1` ($10^9 + 1$). Since $K \le 10^9$, any value greater than $K$ behaves identically to infinity for our division logic."*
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
- 🧑‍💻 **The Real-Talk Pro Answer**: *"Because $20! \approx 2.43 \times 10^{18}$, and $21!$ overflows a signed 64-bit `long long`. Since our problem statement caps $K$ at $10^9$, we never need to distinguish between $10^9 + 1$ and $10^{18}$. Clamping prevents arithmetic overflow bugs while preserving the exact stopping condition `factorial.back() < k`."*

### 🗣️ Dialogue 2: Is Vector Erase Acceptable Here?
- **Interviewer Asks**: *"In `build_kth_permutation`, you do `numbers.erase(numbers.begin() + selected_index)`. Removing from an arbitrary vector is $\mathcal{O}(M)$ because elements must shift. Isn't that an efficiency concern?"*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"If `numbers` contained all $100,000$ elements, shifting would indeed cause an $\mathcal{O}(N^2)$ catastrophe. But because of our prefix isolation, `numbers` only ever contains the active suffix—which has at most $13$ elements! Erasing from a 13-element vector takes at most 13 machine instructions in contiguous L1 cache. The total erase operations across the entire execution is less than 91 instructions—far faster and lighter than the cache misses of a Fenwick Tree or balanced BST."*

### 🗣️ Dialogue 3: Why Recursion over Iteration?
- **Interviewer Asks**: *"Could you implement the suffix decoder iteratively? Why did you pick recursion?"*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"Iterative and recursive formulations are computationally identical here. I picked recursion because it mirrors the mathematical definition of radix reduction: peel off the most significant digit, reduce the rank, and solve the remaining subproblem of size $S - 1$. With maximum recursion depth bounded at 13 frames, the stack overhead is under 500 bytes—completely eliminating any risk of stack overflow."*

### 🗣️ Dialogue 4: What if $K$ Exceeds $N!$?
- **Interviewer Asks**: *"What happens if the user inputs $N = 3, K = 10$? There are only $3! = 6$ permutations."*
- 🧑‍💻 **The Real-Talk Pro Answer**: *"In competitive programming benchmarks, $K$ is guaranteed to be within $[1, N!]$. In production, we'd add an explicit input validation guard: if $N \le 13$ and $K > \text{factorial}[N]$, throw an `invalid_argument` exception or return an empty vector."*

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
  - Total time drops from $\mathcal{O}(N^2)$ to $\mathcal{O}(N \log N)$.

### Curveball 3: The Inverse Problem (Permutation to Lexicographic Rank)
- **Escalation**: Given an arbitrary permutation of $1 \dots N$, find its 1-based rank $K$.
- **Pro Solution**:
  - This is computing the **Lehmer code** of the permutation.
  - For each position $i$ from $1$ to $N$, determine how many numbers to the right are strictly smaller than $P[i]$. Let this count be $c_i$.
  - The 0-based rank is $\sum_{i=1}^{N} c_i \cdot (N - i)! \pmod M$.
  - Counting smaller elements to the right is solved in $\mathcal{O}(N \log N)$ using a Fenwick tree or merge sort.

---

## 6. Alternative Solutions & Trade-off Matrix

### Core Algorithm Implementation Pattern
```cpp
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

// 4. Recursive factoradic decomposition: O(S^2) <= 169 ops
build_kth_permutation(k - 1, factorial, numbers, answer);
```

### Approach Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **`std::next_permutation` Brute Force** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(1)$ | Trivial | Only when $K \le 10^4$ and $N \le 10$. TLE on $K = 10^9$. |
| **Naive Full Factoradic on Array** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N)$ | Low | Fine for LeetCode 60 ($N \le 9$), but TLE when $N = 10^5$. |
| **Prefix Invariance + Suffix Factoradic (Our Solution)** | $\mathcal{O}(N + S^2) \approx \mathcal{O}(N)$ | $\mathcal{O}(N)$ output, $\mathcal{O}(S)$ stack | Medium | **Optimal choice for Big Tech interviews** when $N$ is large and $K \le 10^9$. |
| **Fenwick Tree / PBDS Unranking** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | High | Required only when $K$ is arbitrary and all $N = 10^5$ elements permute. |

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
- **Recursive Factoradic Solver**: Exactly $S$ frames. Frame $i$ performs 1 division, 1 modulo, 1 vector push, and 1 vector erase of length $\le S - i$. Total operations: $\sum_{i=1}^{S} i \le \frac{13 \times 14}{2} = 91$ operations.
- **Total Time**: For $N = 100,000$, total machine operations $\approx 100,100$. Runs in **$\approx 2$ to $5$ milliseconds** in C++.

### Space Complexity: $\mathcal{O}(N)$ Output + $\mathcal{O}(S)$ Auxiliary RAM
- **Output Storage**: `answer` vector takes $\mathcal{O}(N)$ memory ($100,000 \times 8\text{ bytes} \approx 800\text{ KB}$).
- **Auxiliary Call Stack**: Recursion depth is strictly $S \le 13$ frames. Stack usage is under **$1\text{ KB}$**.
- **Working Memory**: `numbers` vector takes $13 \times 8\text{ bytes} \approx 104\text{ bytes}$.
- **Total Auxiliary Memory**: Negligible ($< 2\text{ KB}$)$, easily fitting within the strictest embedded or competitive limits.
