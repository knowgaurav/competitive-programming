---
title: "K-th Permutation Hard — frozen prefix and recursive suffix decoding"
aliases:
  - "Kth Permutation Large N — suffix factoradic"
  - "K-th Permutation Hard — visual walkthrough"
type: approach
topic: recursion
patterns:
  - factoradic
  - divide_and_conquer
tags:
  - dsa/type/approach
  - dsa/topic/recursion
  - dsa/pattern/factoradic
approach: suffix_factoradic
parent_problem: "[[Recursion/kth_permutation_hard/problem]]"
note_read_min: 16
focus_recall_min: 4
estimate_basis: "Five concrete diagrams: smallest suffix, recursive decoding, exact-rank boundary, vector shifts and call stack, then a fresh recall trace"
---

# K-th Permutation Hard — freeze the prefix, decode the suffix

[Study home](../../Study_Home.md) · [Recursion roadmap](../../Topics/Recursion.md) · [Problem and interview Q&A](./problem.md) · [Factoradic pattern](../../Patterns/factoradic.md)

**Read and trace:** about 16 minutes. **Optional focused recall:** 4 minutes. These are mentor estimates; the full learning and review budgets live on the parent problem.

**Difficulty:** Hard / large-N variant. **Pattern:** factorial blocks with a fixed prefix and recursive suffix selection. **Interview practice:** Uber, Meta, Google, Amazon; the company scenarios below are analogies.

**Saved implementation:** [`solve` and `build_kth_permutation` in solution.cpp](./solution.cpp). This is the only implemented approach. Time is **O(n + S²)**; memory is **O(n)** for the saved answer and **O(S)** for factorials, candidates, and recursion. Here `S` is the smallest suffix length whose factorial covers `k`, and `S ≤ 13` under the saved `k ≤ 10⁹` assumption.

The comparison with repeated `next_permutation`, full-vector decoding, and order-statistic trees is in [the interview guide](./problem.md#6-alternative-solutions--trade-off-matrix). Those alternatives do not have separate implementations in this directory.

## 1. The mental leap: most positions can stay put

![Factorial stopping walk for n=8 and k=17, the fixed first four numbers, and four suffix blocks with rank 16 in the third block](./assets/suffix_factoradic_diagram1_frozen_prefix.svg)

Let's break this down together. Imagine an alphabetically ordered catalog of every permutation of `[1,2,3,4,5,6,7,8]`. The question asks for entry 17. Walking through all earlier entries works, but we can jump straight to the right shelf.

First, look at how many entries fit while keeping the beginning unchanged. With the first five numbers fixed, only `[6,7,8]` can move: that gives six entries. Entry 17 is outside that group. With the first four fixed, `[5,6,7,8]` has 24 arrangements. Entry 17 fits inside this larger group.

Follow the purple factorial cells: `0! = 1`, `1! = 1`, `2! = 2`, `3! = 6`, `4! = 24`. The loop stops at **S = 4**, not at 13. Thirteen is the worst-case limit for the supported rank range; the code finds the smallest sufficient suffix for this particular `k`.

The green cells go straight into `answer`. The blue suffix becomes `numbers`. Both contain actual integer values, so a value such as 12 occupies one vector element; we are not building a string of digits.

Now inspect the four small groups at the bottom. The first suffix element may be 5, 6, 7, or 8. Each choice leaves three numbers, giving six possible completions. The groups therefore occupy zero-based ranks `0..5`, `6..11`, `12..17`, and `18..23`.

Convert `k = 17` into **rank 16**. It sits in the third group. The first suffix number is 7, and its local position inside that group is `16 % 6 = 4`.

**Why the prefix is safe:** all permutations beginning with `[1,2,3,4]` appear before any permutation that changes this prefix. They form the first `4!` entries of the catalog. Since `k ≤ 4!`, none of those first four positions needs decoding.

## 2. Walk the actual recursive state

![Four recursive choices showing sorted candidate indices, quotient selection, answer growth, rank remainders, and the final empty pool](./assets/suffix_factoradic_diagram2_recursive_trace.svg)

Think of the quotient as a shelf number and the remainder as your position on that shelf. The shelf numbers always refer to the **current sorted pool**, not to the original values.

| Step | `numbers` before selection | Rank | Block size | Index | Appended value | Next rank |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `[5,6,7,8]` | 16 | `3! = 6` | 2 | 7 | 4 |
| 2 | `[5,6,8]` | 4 | `2! = 2` | 2 | 8 | 0 |
| 3 | `[5,6]` | 0 | `1! = 1` | 0 | 5 | 0 |
| 4 | `[6]` | 0 | `0! = 1` | 0 | 6 | 0 |

At step 1, append `numbers[2]`, which is 7, then erase it. The remaining vector is `[5,6,8]`. The next recursive call receives rank 4.

At step 2, index 2 now means 8. Notice how erasure changed the relationship between index and value. Append 8 and keep `[5,6]` with rank 0.

At step 3, rank 0 selects the smallest available value, 5. At step 4, `factorial[0] = 1` lets the last selection use exactly the same division and remainder rule. There is no special final-element branch.

The next call receives an empty `numbers` vector and returns immediately. The result is **`[1,2,3,4,7,8,5,6]`**.

### What the function shares and what it changes

`factorial` is a constant reference. `numbers` and `answer` are mutable references shared by all recursive calls. Each call appends one answer value and permanently removes one candidate. No branch restores that candidate: this function follows one chosen path rather than exploring a search tree.

`zero_based_rank` is passed by value. The child receives the remainder; an older stack frame retains its own local state until it returns. No child copies the candidate vector or answer vector.

### The empty-suffix case

For `k = 1`, the initial factorial value already covers the rank. `suffix_count` stays zero, every value goes into the prefix, and the decoder is called once with an empty pool. The output is the identity permutation. This shortcut works even when `n` is huge.

## 3. The exact boundary that exposes a bug

![For n=5 and k=6, correct rank 5 selects index 2 and suffix 543, while using rank 6 attempts the nonexistent index 3](./assets/suffix_factoradic_diagram3_rank_boundary.svg)

The smallest examples make the indexing trap visible. Here `n = 5`, `k = 6`, and the active suffix is `[3,4,5]`. The prefix is `[1,2]`. Each first-number group contains two suffix permutations.

The six suffixes in order are `345`, `354`, `435`, `453`, `534`, `543`. These compact labels in the picture denote three integer values; they are convenient here because each value has one digit.

The sixth entry has **zero-based rank 5**. Dividing by 2 gives index 2, which selects 5. The remainder is 1; in the remaining pool `[3,4]`, that picks 4 before 3. The final permutation is `[1,2,5,4,3]`.

If we divide the original `k = 6` instead, the index becomes 3. The candidate pool has only indices 0, 1, and 2. The red empty cell shows an out-of-range read immediately.

**Say it out loud:** “I subtract one before decoding, so the last entry in a block stays in that block.”

### The stopping boundary matters too

`3! = 6` already covers `k = 6`. The loop uses `factorial.back() < k`, so it stops at three candidates. An equality boundary does not require a larger suffix. Small `n` also does not automatically mean an empty prefix: this example has `n = 5` and a two-element fixed prefix.

### The saved function assumes a valid rank

The source does not validate `k ≥ 1`, `k ≤ n!`, or `k ≤ 10⁹`. For example, `n = 3, k = 7` reaches all three candidates but still requests index 3. For an unsupported rank above the factorial cap, the suffix loop can also keep growing and the multiply-before-clamp operation is no longer covered by the saved bound. These are input-contract limitations to explain during an interview; this documentation task preserves the source.

### Company practice analogies

For an Uber dispatch simulation, a numbered experiment could choose one reproducible ordering of driver IDs. For Meta ranking experiments, the same rank could reproduce a candidate ordering. Google shard-layout exercises and Amazon warehouse picking-order exercises provide similar practice stories. The common lesson is deterministic selection without enumerating all earlier arrangements; this does not establish how those companies implement these systems.

## 4. Why erasing a vector is reasonable here

![Selected 7 is erased and 8 shifts left, followed by five recursive calls and decreasing candidate-vector sizes with two total shifts](./assets/suffix_factoradic_diagram4_erase_and_cost.svg)

Notice what happens to the blue cells. Removing 7 from `[5,6,7,8]` leaves a hole; 8 moves left into it. `erase` preserves the relative order of the survivors. That is exactly what the next quotient selection needs.

In the main trace, the four erasures shift **1, 0, 1, and 0** elements. Erasing 8 from the end shifts nothing. Erasing 5 from `[5,6]` shifts 6 once. Removing the final element shifts nothing.

The purple staircase shows calls for pools of size 4, 3, 2, 1, and 0. The blue bars are successive sizes of the **same vector** at each call, not copies stored in the stack frames. There are four selection calls plus the empty-pool base-case call, so maximum simultaneous depth is **S + 1**.

### The five-second correctness proof

Before every selection, `numbers` contains exactly the unused suffix values in sorted order, and the rank identifies the required completion among their permutations. Choosing a first value divides the completions into equal groups of `(m − 1)!` entries. Quotient picks the correct group; remainder picks the right entry within that group. Erasure preserves the sorted unused pool. Repeating this rule reaches one complete permutation with no duplicate or missing value.

The prefix argument puts the original rank inside the correct suffix group before recursion begins. Together, these two facts prove the whole algorithm.

### The cap is safe under the actual bound

The table stores `min(i!, 1,000,000,001)`. Under valid input with `k ≤ 10⁹`, construction reaches at most `13!`. Its largest multiplication is `12! × 13 = 6,227,020,800`, which fits in `long long` before being capped.

The decoder uses `(S − 1)!`, then smaller factorials. Since `S ≤ 13`, every block size it reads is an **exact** factorial through `12!`; it never uses the capped `13!` as a block size. The cap therefore preserves the stopping decision without distorting quotient selection.

Clamping a product after multiplication is not a general overflow guard. If the rank bound changes, recheck the largest product and the supported factorial range rather than assuming the clamp alone handles it.

### Count the work and memory honestly

Factorial construction costs O(S). Prefix generation, candidate initialization, and printing together visit O(n) values. There are S selections, and erasing from the current vector costs at most its length. The total shift bound is `S(S − 1)/2`, at most **78 element shifts** for S = 13. Divisions, appends, allocations, and printing also take work; element shifts are not a count of CPU instructions.

Thus total time is **O(n + S²)**, which becomes O(n) for the saved fixed rank bound. Writing n output values already requires Ω(n) work.

The saved `answer` vector stores n values, so total memory is **O(n + S)**. Excluding the answer, the factorial table, candidate vector, and stack use O(S). The source's `#define int long long` makes `vector<int>` hold `long long` values; on a typical 8-byte implementation, n = 100,000 means about 800,000 bytes of answer element storage, plus container overhead. Actual stack bytes and runtime depend on the build and environment.

## 5. Thirty-second rapid revision

![A fresh n=8, k=3 example freezes five values, selects 7 from indices 0,1,2, then takes 6 and 8 to finish](./assets/suffix_factoradic_diagram5_interview_flashcard.svg)

Try this one before looking back. With `k = 3`, two candidates give only two arrangements, so the smallest sufficient suffix has three candidates. Freeze `[1,2,3,4,5]`; start with `[6,7,8]` and rank 2. Divide by `2! = 2`, select index 1 → value 7, then carry rank 0. The remaining sorted values 6 and 8 finish the answer: **`[1,2,3,4,5,7,6,8]`**.

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| --- | --- | --- | --- |
| 1 | Green prefix, three blue candidates | Find the smallest group that contains k | “I find the least S with S! ≥ k and append 1 through n−S directly.” |
| 2 | Orange 7 at index 1 | Convert the catalog position to an index | “I use k−1; quotient by (m−1)! chooses an index in the current sorted pool.” |
| 3 | Remaining `[6,8]` | Keep only unused values | “I append the selected value, erase it, and recurse with the remainder.” |
| 4 | Purple staircase ending at ∅ | One shrinking path | “The vectors are shared references; there are S selections and one empty-pool call.” |
| 5 | Complete eight-cell result | Account for output and shifts | “Time is O(n+S²), total memory O(n), with O(S) work storage beyond the answer; S≤13.” |

**Recall checks:** Why does `k = 1` produce S = 0? Why is `k = 6` covered by S = 3? Why does erasure need to keep the pool sorted? Which factorial values does the decoder actually read? Answer those from the drawings, then check the source.

## Source implementation and reading order

The [complete saved implementation](./solution.cpp) is the canonical code for this guide. Read `solve` from factorial initialization through the prefix and suffix loops, then read `build_kth_permutation` in this order: empty-pool guard → block size → quotient → append and erase → remainder → recursive call.

The implementation is preserved unchanged. Its output is a space-separated sequence of integer values, it runs one input case, and it assumes a valid rank within the documented bound. Return to [the interview Q&A](./problem.md) to practise explaining alternatives and larger-rank follow-ups.
