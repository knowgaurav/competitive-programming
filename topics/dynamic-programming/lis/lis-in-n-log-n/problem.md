---
title: Longest Increasing Subsequence in O(N log N) (Patience Sorting & Reconstruction)
aliases:
- LIS in O(N log N)
- Longest Increasing Subsequence with Reconstruction
- Patience Sorting LIS
type: problem
topic: dynamic_programming
patterns:
- patience_sorting
- binary_search
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/patience_sorting
- dsa/pattern/binary_search
note_read_min: 4
first_learn_min: 35
recall_min: 6
solve_min: 20
estimate_basis: Monotonic tails vector maintained via lower_bound with parent and back pointers for complete sequence backtracking in O(N log N)
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 6ac59447-13cc-53ea-ac95-8c7726e8d409
---

# Longest Increasing Subsequence in O(N log N) — Revision Sheet

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [Patience sorting](../../../../patterns/patience-sorting.md) · [Source](solution.cpp)

**Budgets:** read 3 min · complete review 6 min · first learning 35 min · timed re-solve 20 min.

**Core review:** pitch, Concept, Form, and Mistakes (3 min), recall check (3 min). Total 6 minutes.

**Problem in plain English:** Given an array $x$ of $n$ integers, compute the maximum length of a strictly increasing subsequence and print the actual elements forming one such optimal subsequence.

**Quick pitch:** “Maintain a strictly increasing tails vector using `lower_bound` to greedily record the smallest tail for each length; track predecessors via `parent` and `back` pointers to reconstruct the exact sequence in $O(N \log N)$.”

### 1. Concept — what knowledge applies?

- **Patience sorting (Monotonic tails):** Reformulate DP state from $dp[i]$ (LIS ending at index $i$, $O(N^2)$) to $lis[k]$ (minimum ending value of all increasing subsequences of length $k + 1$).
- **Predecessor DAG tracking:** Decouple length optimization from sequence reconstruction using dual index pointers (`parent` and `back`).

### 2. Framework — how do I recognize it?

- Relative order must be preserved without rearranging original positions $\to$ Subsequence problem.
- $N \ge 10^4$ $\to$ $O(N^2)$ quadratic DP times out $\to$ Monotonic tails with binary search in $O(N \log N)$.
- Full sequence requested $\to$ Tails vector gets overwritten with values from different chronological branches; snapshotting predecessor indices is mandatory.

**Hypothetical company stories:** Uber GPS speed progression filtering, Meta timeline causal log alignment, Google token monotonicity in search indexing, Amazon conveyor package sortation scheduling.

### 3. Form — which reusable solution shape?

**Invariant:** `lis[k]` is the smallest tail among all increasing subsequences of length $k + 1$. Because smaller tails are strictly easier to extend, `lis` is strictly monotonic: `lis[0] < lis[1] < ... < lis[L-1]`, enabling `lower_bound`.

1. Allocate `parent[n]`, `back[n]`, and set `back[0] = -1`. Initialize empty `lis`.
2. For each element $x[i]$, query `it = lower_bound(lis.begin(), lis.end(), x[i])`.
3. If `it == lis.end()` (greater than all tails):
   - `len = lis.size()`, set `parent[i] = back[len]`.
   - `lis.push_back(x[i])`, update `back[len + 1] = i`.
4. Else (`pos = it - lis.begin()`, replaces a larger tail):
   - Set `parent[i] = (pos == 0 ? -1 : back[pos])`.
   - `*it = x[i]`, update `back[pos + 1] = i`.
5. Output `lis.size()`. Start at `index = back[lis.size()]`, traverse `index = parent[index]` until `-1`, reverse collected values, and print.

### 4. Tactics — what should I reuse elsewhere?

- **Greedy replacement:** Replacing a larger tail with a smaller element never invalidates previously formed lengths and strictly broadens opportunities for future elements.
- **Snapshotting predecessors:** Linking `parent[i] = back[pos]` records the exact state of length `pos` at insertion time, protecting against future tail overwrites.
- **Strict vs non-decreasing:** Use `lower_bound` for strictly increasing LIS; switch to `upper_bound` for non-decreasing (weakly increasing) LIS.

### 5. Mistakes & distinctions — what could go wrong?

- **Printing `lis` as the subsequence:** `lis` holds minimal tails across mixed historical branches. In $x = [10, 9, 2, 5, 3, 7, 101, 18]$, `lis` ends as $[2, 3, 7, 18]$, but in $x = [3, 4, 1, 2]$, `lis` ends as $[1, 2]$ while optimal sequences are $[3, 4]$ or $[1, 2]$. Always reconstruct via `parent`.
- **All decreasing array ($[5, 4, 3, 2, 1]$):** Repeatedly overwrites `lis[0]`. Final length is 1; `parent` points to `-1`. Correct output: `1` and `[1]`.
- **Zero-index predecessor guard:** When `pos == 0`, the element starts a subsequence of length 1; set `parent[i] = -1`, not `back[0]`.

**Complexity:** $O(N \log N)$ time ($N$ binary searches of size $\le N$). $O(N)$ auxiliary space for `lis`, `parent`, and `back`.

**Round 2 / alternative trade-offs:** Russian Doll Envelopes ($[w, h]$) $\to$ sort $w$ ascending, $h$ descending, then run standard LIS on $h$ in $O(N \log N)$. Counting total number of distinct LIS requires Fenwick/Segment tree DP.

**Recall check:**
<details>
<summary>🗣️ Interviewer Asks — why binary search works, why lis is not the sequence, and strict vs non-decreasing?</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. `lis[k]` is strictly increasing because an increasing subsequence of length $k+1$ contains a prefix of length $k$ with an even smaller ending value. Monotonicity guarantees binary search correctness.
2. `lis` holds the best current tails, which may come from mutually incompatible branches (e.g., later smaller numbers overwriting earlier larger ones). Predecessor pointers preserve the true genealogical tree.
3. For strictly increasing, equal elements must replace the existing tail (`lower_bound`). For non-decreasing, equal elements are allowed to extend length (`upper_bound`).
</details>

## Earlier attempts

- [Tails and length trace](approaches/tails-trace.cpp) · 2024-06-23 12:35 IST
- [Revisited · Reconstruct the sequence](approaches/reconstruct-lis.cpp) · 2024-06-23 12:59 IST
