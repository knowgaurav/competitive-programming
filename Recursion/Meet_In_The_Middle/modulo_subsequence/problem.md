---
title: "Modulo Subsequence (Maximum Subsequence Sum Modulo M)"
aliases:
  - "Maximum Subsequence Sum Modulo M"
  - "Codeforces 888E"
  - "Subset Sum Modulo M"
type: problem
topic: recursion
patterns:
  - meet_in_the_middle
  - binary_search
tags:
  - dsa/type/problem
  - dsa/topic/recursion
  - dsa/pattern/meet_in_the_middle
  - dsa/pattern/binary_search
note_read_min: 10
first_learn_min: 50
recall_min: 12
solve_min: 30
estimate_basis: "Meet-in-the-middle subset generation, modulo arithmetic partition, and two-case binary search (sum < M vs sum >= M)"
status: unassessed
last_reviewed:
next_review:
---

# Modulo Subsequence — Big Tech Interview Field Notes

[Study home](../../../Study_Home.md) · [Recursion roadmap](../../../Topics/Recursion.md) · [Meet-in-the-middle pattern](../../../Patterns/meet_in_the_middle.md)

**Study budget (mentor estimate):** learn 50 min · recall 12 min · timed re-solve 30 min.
**This file:** about 10 min to read, included in the learning budget.

| Implemented approach | Study guide / reading budget | Source implementation | Time / auxiliary space | Key mechanism |
| :--- | :--- | :--- | :--- | :--- |
| Meet-in-the-Middle with Binary Search | Field Notes & Probing Q&A · 10 min | [`helper` & `solve` in solution.cpp](./solution.cpp) | $\mathcal{O}(N \cdot 2^{N/2})$ time / $\mathcal{O}(2^{N/2})$ auxiliary space | Halve array at $N/2$, precompute modulo sums, binary search partner |

Here $N$ is the number of array elements ($N \le 35$) and $M$ is the modulus ($1 \le M \le 10^9$). An exhaustive search over all $2^N$ subsequences is intractable ($\approx 3.4 \times 10^{10}$ operations). By splitting the array into two halves of size $\le 18$, we compute all possible subset sums modulo $M$ for each half ($2^{18} \approx 2.6 \times 10^5$) and match them using binary search.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this before you code)**:
> *"With $N \le 35$, a naive $2^N$ search times out, and $M \le 10^9$ makes Dynamic Programming impossible due to memory limits. But any subsequence sum $(x + y) \bmod M$ splits into a sum from the first half $x \in [0, M)$ and the second half $y \in [0, M)$. Because $x, y < M$, the sum $x + y$ lies strictly in $[0, 2M - 2]$. This gives only two regimes: either $x + y < M$ (where we maximize $x + y$ by finding the largest $y < M - x$), or $x + y \ge M$ (where $(x + y) \bmod M = x + y - M$, maximized by taking the largest elements from both halves). We precompute both halves in $\mathcal{O}(2^{N/2})$ and binary search in $\mathcal{O}(\log 2^{N/2})$."*

---

## 1. Problem Summary & The "Aha!" Moment

### Problem in Plain English
You are given an array of $N$ integers ($1 \le N \le 35$) and a positive integer $M$ ($1 \le M \le 10^9$). You need to choose a subsequence of elements such that the sum of the chosen elements modulo $M$ is as large as possible. Formally, maximize:
$$\left( \sum_{i \in \text{subsequence}} \text{arr}[i] \right) \bmod M$$
Output the maximum possible modulo sum.

### The Interviewer's Trap: Knapsack DP vs $2^N$ Recursion
Why do standard approaches fail?
1. **The Brute Force Trap ($2^N$)**:
   - For $N = 35$, the number of subsequences is $2^{35} \approx 34,359,738,368$.
   - Any recursion exploring all subsets takes several minutes to execute and crashes with Time Limit Exceeded (TLE).
2. **The Dynamic Programming Trap ($\mathcal{O}(N \times M)$)**:
   - Candidates often recognize "subset sum" and jump to 0/1 Knapsack DP: `dp[i][rem] = can we form remainder rem using first i elements?`.
   - But $M \le 10^9$! A DP table of size $35 \times 10^9$ would require **hundreds of gigabytes of RAM** and billions of operations. DP is fundamentally dead on arrival.

### The Core Mental Leap: The Modulo Boundary Split
When $N$ is small ($N \le 40$) and the capacity/modulus $M$ is astronomical ($10^9$), that is the textbook signature of **Meet in the Middle**:
1. **Halve the Search Space**:
   - Split the array into two halves: Left of size $\lfloor N/2 \rfloor \le 17$, Right of size $\lceil N/2 \rceil \le 18$.
   - The number of subsets in each half is at most $2^{18} = 262,144$, which easily fits in memory and computes in under $50$ milliseconds.
2. **Generate Normalized Sets**:
   - Generate all subset sums modulo $M$ for the left half into set $L_1$.
   - Generate all subset sums modulo $M$ for the right half into set $L_2$.
   - Every element in $L_1$ and $L_2$ satisfies $0 \le x < M$.
3. **The Two Regimes of Modulo Addition**:
   For any $x \in L_1$ and $y \in L_2$:
   $$0 \le x + y \le 2M - 2$$
   This bounded sum means $(x + y) \bmod M$ can only take two forms:
   - **Case 1: No Wrap-Around ($x + y < M$)**:
     $$(x + y) \bmod M = x + y$$
     To maximize this value for a fixed $x$, we need $y < M - x$ to be as large as possible. In a sorted $L_2$, this is immediately found by querying `lower_bound(M - x)` and stepping back one position (`prev`).
   - **Case 2: Wrap-Around ($x + y \ge M$)**:
     $$(x + y) \bmod M = x + y - M$$
     Since $x + y - M$ increases monotonically with both $x$ and $y$, the maximum possible value in this regime is achieved by simply taking the largest possible $x \in L_1$ and largest possible $y \in L_2$:
     $$(x_{\max} + y_{\max}) - M$$
   Taking the maximum over all choices across both cases yields the global optimum in $\mathcal{O}(N \cdot 2^{N/2})$ total time!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

| Company | Production Context & Engineering Scenario |
| :--- | :--- |
| 🚗 **Uber** | **Cyclical Shift & Surge-Window Scheduling**<br>Dispatch engineers compute driver shift blocks across a repeating 24-hour dispatch cycle ($M = 86,400$ seconds). Given up to 35 optional driver availability slots, dispatch optimization selects a combination of shifts whose combined duration modulo the cycle length maximizes coverage against late-night demand peaks without triggering overtime penalties. |
| 🏢 **Meta** | **Consistent Hash Ring Slot Alignment**<br>In a distributed cache cluster partitioned across a 32-bit hash ring ($M = 2^{32}$), data partitioners must pick a subset of candidate shard replication offsets to land as close as possible to a target boundary right before a ring rollover. With 35 replica configurations, Meet-in-the-Middle evaluates the optimal partition placement in sub-millisecond RPC budgets. |
| 🔍 **Google** | **Distributed Clock Synchronization & Phase-Locked Loop (PLL) Alignment**<br>In synchronized datacenter networking (TrueTime), hardware timestamps oscillate with period $M$. When calibrating clock delays across 35 physical fiber loop hops, network controllers calculate the maximum phase shift modulo $M$ achievable by routing through a subset of calibration buffers. |
| 📦 **Amazon** | **Automated Guided Vehicle (AGV) Dual-Battery Cyclic Charging**<br>Fulfillment center AGVs operate on cyclical battery discharge and regenerative braking cycles of modulus $M$. Given 35 available task legs with distinct power requirements, the battery management firmware calculates the maximum cumulative energy modulo $M$ to safely schedule task chains before returning to charging docks. |

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Input Elements Larger than $M$ (`arr[i] >= M`)**:
   - *Verbal Script*: *"The problem statement allows elements in `arr` to be larger than $M$. We must normalize every element by taking `arr[i] = arr[i] % M` immediately upon input. This prevents arithmetic overflow and ensures our subset sums never accumulate unreduced values."*

2. **The Empty Subsequence / 0 Modulo Result**:
   - *Verbal Script*: *"The empty subset has sum 0. Since $0 \bmod M = 0$, $0$ is always present in both $L_1$ and $L_2$. If all elements are multiples of $M$, the maximum possible modulo sum is 0, which is correctly captured by combining the empty subsets."*

3. **Binary Search Iterator Underflow (`lower_bound` at `begin()`)**:
   - *Verbal Script*: *"When searching for $y < M - x$, if `L2.lower_bound(M - x)` returns `L2.begin()`, calling `prev()` would dereference before the start of the container, triggering undefined behavior or a crash. Because $0 \in L_2$ and $x < M \implies M - x > 0$, the value $0$ is strictly less than $M - x$, guaranteeing that `lower_bound` points to an iterator past `begin()`. However, in production code, we must explicitly guard this with `if (it != L2.begin())`."*

4. **The Wrap-Around Case ($x + y \ge M$)**:
   - *Verbal Script*: *"Notice that $(x + y) \bmod M = x + y - M$ can exceed $x + y$ if $x$ and $y$ are both very close to $M - 1$. For example, if $M = 10$ and we have $x = 9, y = 9$, then $(9 + 9) \bmod 10 = 8$. If the best pair with $x + y < 10$ only yielded 5, the wrap-around sum $8$ is strictly superior. We must check $(x_{\max} + y_{\max} - M)$!"*

5. **Single-Element Array ($N = 1$)**:
   - *Verbal Script*: *"For $N = 1$, the first half has size 0 and the second half has size 1. $L_1 = \{0\}$ and $L_2 = \{0, arr[0] \bmod M\}$. The pairing logic seamlessly evaluates $0 + (arr[0] \bmod M) = arr[0] \bmod M$."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Question 1: *"Why can't we solve this with 0/1 Knapsack Dynamic Programming?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Because Dynamic Programming's state space scales with the modulus $M$.
> - A standard DP state is `dp[i][rem]`, meaning 'can we form remainder `rem` modulo $M$ using a subset of the first `i` items?'.
> - To compute this, we would need a table of size $N \times M$. With $N = 35$ and $M = 10^9$, this table would require $3.5 \times 10^{10}$ entries—over **140 Gigabytes of RAM**!
> - Dynamic Programming is pseudo-polynomial; it only works when $M$ is small ($M \le 10^5$). When $N$ is small ($\le 40$) but $M$ is huge ($10^9$), Meet in the Middle is the only approach that bypasses the modulus bound entirely."*

---

### 🗣️ Question 2: *"In the user's code, why does `y = prev(L2.lower_bound(M - it.first))->first` work? What makes `prev()` safe here?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Let $x = \text{it.first}$. We want to find the largest $y \in L_2$ such that $x + y < M \iff y < M - x$.
> - `L2.lower_bound(M - x)` returns an iterator to the first element in $L_2$ that is $\ge M - x$.
> - Therefore, stepping back one position using `prev(...)` points to the largest element in $L_2$ strictly less than $M - x$.
> - Why doesn't `prev()` crash? Because $x$ is a subset sum modulo $M$, so $0 \le x < M$. This means $M - x \ge 1$.
> - Furthermore, $L_2$ always contains $0$ (the empty subset sum).
> - Since $0 < M - x$, the element $0$ is always strictly less than the target $M - x$. Thus, `lower_bound(M - x)` can never return `L2.begin()`, ensuring that `prev()` is always safe!
> - Still, writing an explicit guard `if (it != L2.begin())` is best practice for production code."*

---

### 🗣️ Question 3: *"Look at the wrap-around case where $x + y \ge M$. Does the user's loop miss any answers?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Yes, that is a subtle flaw in the user's current implementation!
> - The user only queries $y < M - x$, assuming $(x + y) \bmod M = x + y$.
> - But when $x + y \ge M$, the result is $(x + y) - M$.
> - Could $x + y - M$ ever be greater than the best $x + y < M$? Absolutely!
>   - Counterexample: Let $M = 10$. Suppose $L_1 = \{0, 9\}$ and $L_2 = \{0, 9\}$.
>   - For $x + y < 10$, the best we can do is $x = 9, y = 0 \implies 9$, or $x = 0, y = 9 \implies 9$.
>   - But what if $L_1 = \{0, 8\}$ and $L_2 = \{0, 8\}$?
>     - For $x + y < 10$, best is $8 + 0 = 8$.
>     - But for $x + y \ge 10$, we can pick $x = 8, y = 8 \implies (8 + 8) \bmod 10 = 16 - 10 = 6$. Here $8 > 6$.
>   - However, if $L_1 = \{0, 9\}$ and $L_2 = \{0, 9\}$, and another choice had no match $< M$, the wrap-around could dominate!
>   - Specifically, to maximize $x + y - M$ in the wrap-around regime, both $x$ and $y$ must be as large as possible. That maximum is always achieved by the largest elements: $(x_{\max} + y_{\max} - M)$.
> - To be 100% correct across all inputs, we must compute `max(res, (L1.rbegin()->first + L2.rbegin()->first) % M)`."*

---

### 🗣️ Question 4: *"Why should we use `vector<int>` instead of `map<int, int>` in production?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"In the user's code, `map<int, int> L1, L2` is used. While functionally correct:
> 1. `std::map` is implemented as a red-black tree with dynamic heap allocations for every single node. For $2^{18} \approx 262,144$ nodes, this introduces heavy memory overhead (24-32 bytes per node for pointers and color bits) and severe CPU cache thrashing.
> 2. `map::lower_bound` traverses node pointers across RAM, which is much slower than binary searching a contiguous array.
> 3. By generating sums into `vector<int>`, sorting with `std::sort`, and deduplicating with `std::unique`, the entire dataset sits in contiguous memory. `std::lower_bound` runs at blazing speed with full CPU cache prefetching, typically running 5x to 10x faster."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🎯 Round 2 Escalation 1: What if $N = 45$?
- **Interviewer Prompt**: *"What if $N$ is increased to 45? Meet-in-the-Middle requires $2^{23} \approx 8.4 \times 10^6$ elements per half, which starts to stress time and memory limits."*
- **Candidate Strategy**:
  > *"For $N = 45$:
  > - $2^{22.5} \approx 6 \times 10^6$ elements. A `vector<int>` of 6 million 32-bit integers takes ~24 MB RAM, which is still well within 256 MB competitive programming limits!
  > - However, sorting 6 million integers takes $\approx 6 \times 10^6 \log_2(6 \times 10^6) \approx 1.3 \times 10^8$ operations, which pushes the 1.0s limit.
  > - To optimize:
  >   1. We can split into **3 parts** (size 15 each, $2^{15} = 32,768$ states), though pairing 3 sets requires more complex search.
  >   2. Or apply **Branch and Bound / Pruning**: if any subset sum ever hits $M - 1$, we can terminate the entire program immediately, as $M - 1$ is the theoretical maximum remainder."*

### 🎯 Round 2 Escalation 2: Reconstructing the Actual Subsequence
- **Interviewer Prompt**: *"Instead of just printing the maximum remainder, print the indices of the elements that form this optimal subsequence."*
- **Candidate Strategy**:
  > *"Instead of storing raw sums `int`, store pairs `pair<int, int>` where `.first` is the sum modulo $M$ and `.second` is a bitmask of the chosen indices:
  > - Left half bitmask uses bits $[0 \dots N/2 - 1]$.
  > - Right half bitmask uses bits $[0 \dots N - N/2 - 1]$, shifted by $N/2$.
  > - When the best pair $(x, y)$ is found, the combined bitmask is `mask_x | (mask_y << (N/2))`.
  > - Iterate through the bits of the mask to print all chosen elements in $\mathcal{O}(N)$ time."*

### 🎯 Round 2 Escalation 3: Exact Target Query (Subset Sum $\equiv K \pmod M$)
- **Interviewer Prompt**: *"What if the problem asked whether a subsequence exists whose sum modulo $M$ equals an exact target $K$?"*
- **Candidate Strategy**:
  > *"For an exact target $K$:
  > - For each $x \in L_1$, we need $y \in L_2$ such that $(x + y) \equiv K \pmod M$.
  > - This implies $y = (K - x + M) \bmod M$.
  > - Since $y$ is fixed to a single exact value for each $x$, we do not need `lower_bound`!
  > - We can insert $L_2$ into a hash table or use `binary_search(L2.begin(), L2.end(), (K - x + M) % M)` in $\mathcal{O}(1)$ or $\mathcal{O}(\log |L_2|)$ time."*

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Production Implementation (Contiguous Vectors & Dual-Case Check)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Generate all subset sums modulo M iteratively or recursively
void generate_sums(int idx, int end, int current_sum, int M, const vector<int>& arr, vector<int>& out) {
    if (idx == end) {
        out.push_back(current_sum);
        return;
    }
    // Option 1: Exclude arr[idx]
    generate_sums(idx + 1, end, current_sum, M, arr, out);
    // Option 2: Include arr[idx]
    generate_sums(idx + 1, end, (current_sum + arr[idx]) % M, M, arr, out);
}

int max_modulo_subsequence(int N, int M, vector<int>& arr) {
    // Sanity reduction
    for (int &x : arr) x %= M;

    int mid = N / 2;
    vector<int> L1, L2;

    // Step 1: Precompute left and right subset sums
    generate_sums(0, mid, 0, M, arr, L1);
    generate_sums(mid, N, 0, M, arr, L2);

    // Step 2: Sort and deduplicate right half for binary search
    sort(L2.begin(), L2.end());
    L2.erase(unique(L2.begin(), L2.end()), L2.end());

    int max_sum = 0;

    // Step 3: Match each x in L1 with optimal y in L2
    for (int x : L1) {
        // Case 1: x + y < M -> find largest y < M - x
        int target = M - x;
        auto it = lower_bound(L2.begin(), L2.end(), target);
        if (it != L2.begin()) {
            --it;
            max_sum = max(max_sum, x + *it);
        }

        // Case 2: x + y >= M -> maximized when y is as large as possible (last element of L2)
        max_sum = max(max_sum, (x + L2.back()) % M);
    }

    return max_sum;
}
```

### Trade-Off Matrix

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Meet-in-the-Middle with Vectors (Recommended)** | $\mathcal{O}(N \cdot 2^{N/2})$ | $\mathcal{O}(2^{N/2})$ contiguous | Medium | **Optimal choice**. Blazing fast cache locality, handles $N \le 35$ in $<0.1$s, completely bypasses $M \le 10^9$. |
| **Meet-in-the-Middle with `map` (User's Code)** | $\mathcal{O}(N \cdot 2^{N/2})$ | $\mathcal{O}(2^{N/2})$ node allocations | Medium | Easy to write during contest, but tree pointer overhead is 5-10x slower and uses more RAM. |
| **Naive $2^N$ Recursive Search** | $\mathcal{O}(2^N)$ | $\mathcal{O}(N)$ stack | Low | **Fails with TLE** ($3.4 \times 10^{10}$ ops for $N=35$). Mention to explain the exponential barrier. |
| **Knapsack Dynamic Programming** | $\mathcal{O}(N \cdot M)$ | $\mathcal{O}(M)$ | Low | **Fails with MLE/TLE**. Feasible only if $M \le 10^5$, but impossible when $M = 10^9$. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **Omitting the Wrap-Around ($x + y \ge M$) Case**:
   - *Bug*: Only executing `prev(lower_bound(M - x))` and forgetting that $(x + y) - M$ can produce a large remainder.
   - *Explanation*: The maximum remainder in the wrap-around regime is achieved by pairing $x$ with the largest element in $L_2$. Always evaluate `max(res, (x + L2.back()) % M)`.

2. ⚠️ **Unchecked `prev(lower_bound)` Iterator Dereference**:
   - *Bug*: Calling `*prev(it)` when `it == L2.begin()`.
   - *Explanation*: Dereferencing before `begin()` causes undefined behavior. Always check `if (it != L2.begin())` before calling `prev()`.

3. ⚠️ **Modulo Arithmetic Overflow During Intermediate Addition**:
   - *Bug*: Writing `(sum + arr[lvl])` without `% M` inside recursion, allowing `sum` to grow to $35 \times 10^9$, overflowing 32-bit signed integers.
   - *Explanation*: Always use 64-bit integers (`long long`) and apply `% M` at every step.

4. ⚠️ **Memory Bloat from Tree Nodes in `std::map`**:
   - *Bug*: Storing $2^{18}$ keys in `std::map<int, int>` when counts are not needed.
   - *Explanation*: Each node in a red-black tree carries 3 pointers and metadata (~32 bytes overhead per node). Use `vector<int>` with `sort()` and `unique()` to save 80% memory.

---

## 8. Complexity in Plain English

### Time Complexity: $\mathcal{O}(N \cdot 2^{N/2})$ Operations
- **Step 1: Generating Subsets**:
  - Left half of size $N_1 = \lfloor N / 2 \rfloor$: $2^{N_1}$ subset sums.
  - Right half of size $N_2 = \lceil N / 2 \rceil$: $2^{N_2}$ subset sums.
  - Generating all sums takes $\mathcal{O}(2^{N_1} + 2^{N_2}) = \mathcal{O}(2^{N/2})$ operations.
- **Step 2: Sorting the Second Half**:
  - Sorting $L_2$ takes $\mathcal{O}(2^{N/2} \log(2^{N/2})) = \mathcal{O}\left(\frac{N}{2} \cdot 2^{N/2}\right) = \mathcal{O}(N \cdot 2^{N/2})$ operations.
- **Step 3: Binary Search Matching**:
  - For each of the $2^{N/2}$ elements in $L_1$, we perform one binary search on $L_2$.
  - Each binary search takes $\log_2(2^{N/2}) = \frac{N}{2}$ comparisons.
  - Total matching time: $\mathcal{O}(N \cdot 2^{N/2})$.
- **Concrete Benchmark**:
  - For $N = 35$, $N/2 \le 18 \implies 2^{18} = 262,144$.
  - Total operations: $\approx 262,144 \times 18 \approx 4.7 \times 10^6$ operations, which executes in **less than 0.1 seconds** in C++!

### Space Complexity: $\mathcal{O}(2^{N/2})$ Auxiliary Memory
- **Subset Storage**:
  - Storing $L_1$ and $L_2$ requires at most $2 \times 2^{18} = 524,288$ integers.
  - With 64-bit integers (`long long`), $524,288 \times 8 \text{ bytes} \approx 4.2 \text{ MB RAM}$.
- **Call Stack**:
  - The maximum recursive depth is $N \le 35$. Stack frames consume $\mathcal{O}(N)$ space, which is negligible ($< 1 \text{ KB}$).
