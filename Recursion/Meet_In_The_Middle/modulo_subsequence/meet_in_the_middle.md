---
title: "Modulo Subsequence — meet-in-the-middle visual walkthrough"
aliases:
  - "Modulo Subsequence — split, summarize, and pair"
  - "Maximum Subsequence Modulo M — visual revision"
type: approach
topic: recursion
patterns:
  - meet_in_the_middle
  - binary_search
tags:
  - dsa/type/approach
  - dsa/topic/recursion
  - dsa/pattern/meet_in_the_middle
  - dsa/pattern/binary_search
parent_problem: "[[Recursion/Meet_In_The_Middle/modulo_subsequence/problem]]"
approach: meet_in_the_middle
note_read_min: 18
focus_recall_min: 5
estimate_basis: "Five worked diagrams, include-first subset recursion, strict predecessor lookup, wrapped-pair domination, and ordered-map costs"
---

# Modulo Subsequence — split, summarize, and pair

[Study home](../../../Study_Home.md) · [Recursion roadmap](../../../Topics/Recursion.md) · [Meet-in-the-middle pattern](../../../Patterns/meet_in_the_middle.md) · [Problem and interview Q&A](./problem.md)

**Read and trace:** about 18 minutes, included in the problem's learning budget. **Optional focused recall:** 5 minutes.

**Pattern:** meet in the middle + ordered predecessor lookup. **Practice difficulty:** medium to challenging, as a mentor estimate. **Interview practice lens:** Uber, Meta, Google, Amazon; company scenarios below are teaching analogies.

**Implemented approach:** [`helper(int lvl, int end, int sum)` and `solve()` in solution.cpp](./solution.cpp). The maps contain ordered remainder keys with frequency counters. This is the only solution file; the vector implementation in `problem.md` is a documented alternative.

**Loose bounds:** `O(N · 2^(ceil(N/2)))` time and `O(N + 2^(ceil(N/2)))` auxiliary space. The detailed bound below distinguishes generated leaves from distinct map keys.

The [official Maximum Subsequence statement](https://codeforces.com/problemset/problem/888/E) allows an empty chosen sequence and specifies `1 ≤ N ≤ 35`, `1 ≤ M ≤ 10⁹`, and positive array values at most `10⁹`. Those assumptions make the source's remainder range and predecessor lookup valid.

> [!TIP] The preserved matching loop is correct
> You do not need a separate wrap-around check for this unconstrained maximum. Any wrapped pair scores less than either half alone, and an empty subset in the other half makes those standalone choices available. The fourth diagram gives the proof. Your solution is unchanged.

## 1. Split the choices, not the answer

Let's break this down together. Each index asks a yes-or-no question: keep this value or skip it? Thirty-five choices create `2³⁵ = 34,359,738,368` complete subsets. The array is short, but that decision tree is enormous.

Instead, let two friends handle different halves. Each friend reports every remainder their half can make. We then choose one report from each side. Every full subset has exactly one left part and one right part, so this loses no choices.

Our running example is `arr = [3,8,2,6]`, with `M = 10`. The digit above each input cell is its original zero-based index. The map rows show keys in sorted order for teaching; they are not the internal tree layout of a C++ map.

![Array 3 8 2 6 splits into two halves whose ordered remainder keys supply the winning pair 3 and 6](./assets/meet_in_the_middle_diagram1_split_and_pair.svg)

The split is at `N/2 = 2`:

- Left indices `[0,2)` contain `3,8`. Their subsets produce remainders `0`, `3`, `8`, and `(3+8)%10 = 1`. Sorted keys: **`L1 = {0,1,3,8}`**.
- Right indices `[2,4)` contain `2,6`. Their subsets produce `0`, `2`, `6`, and `8`. Sorted keys: **`L2 = {0,2,6,8}`**.
- Choose `x = 3` from the left and `y = 6` from the right. The combined remainder is **9**, the highest possible remainder for modulus 10.

The witness uses original indices `[0,3]`, giving the subsequence `[3,6]`. A subsequence preserves the order of chosen indices; it does not need adjacent elements.

Why are remainders enough? Replacing a partial sum by its remainder does not change any later final remainder: `(left_sum + right_sum)%M` equals `(x+y)%M` when `x` and `y` are the respective remainders.

## 2. Follow the helper in its actual order

The source explores the **include** branch first, then the **exclude** branch. Its `sum` argument is passed by value. Each call gets its own running number; there is no mutable-string restoration or explicit undo step here.

![The include-first tree for values 3 and 8 produces leaf remainders 1 3 8 0 with excluded cells crossed out](./assets/meet_in_the_middle_diagram2_include_exclude.svg)

Read the left half's leaf visits from left to right:

1. Keep `3`, then keep `8`: running sums `0 → 3 → 1`. The last step computes `(3+8)%10`, so the leaf records **1**.
2. Keep `3`, then skip `8`: record **3**.
3. Skip `3`, then keep `8`: record **8**.
4. Skip both: record **0**.

Orange cells show included values. A red diagonal across a cell means that index was excluded. The leaf number is the remainder, not the raw selected sum.

At `lvl == end`, the source routes the leaf using `end == N`:

- `helper(0, N/2, 0)` finishes with `end = N/2 < N`, so it increments `L1[sum]`.
- `helper(N/2, N, 0)` finishes with `end = N`, so it increments `L2[sum]`.

For `N = 1`, the first half is empty. Its helper immediately inserts `L1[0]`; the right helper explores the single element. That empty first half is intentional.

The map counter records how many subsets yield a remainder. The matching loop uses only `it.first`, the key. Counts are unnecessary for maximization, but repeated keys do not hurt correctness. They also do not prune recursion: two different subsets with the same remainder are still generated before they share a map entry.

## 3. Find the partner just before the boundary

For a fixed left remainder `x`, first consider sums that stay below `M`. We need `y < M-x`. Inside that valid region, a larger `y` gives a larger answer.

The source asks for `prev(L2.lower_bound(M - it.first))->first`, then compares `it.first + y` with the running best `res`. Here `it.first` is the current left key, and the existing integer macro widens the arithmetic to `long long`.

`L2.lower_bound(target)` returns the first key **at least** `target`. Its predecessor is the largest key **strictly below** the target.

![For x eight and modulus ten lower_bound at two points to key two while prev selects zero; equality would wrap to zero](./assets/meet_in_the_middle_diagram3_strict_boundary.svg)

In the picture, `x = 8`, so the boundary is `M-x = 2`:

1. `lower_bound(2)` lands on key **2**.
2. `prev(...)` steps left to key **0**.
3. The candidate is `8+0 = 8`.

Equality belongs on the other side of the boundary. Pairing `8` with `2` produces `(8+2)%10 = 0`. Replacing the search with `upper_bound(2)` would select `2` as the predecessor and could report the invalid unreduced score 10 if the rest of this loop were kept unchanged.

### Why `prev` is safe in this source

Every stored remainder satisfies `0 ≤ x < M`, so `M-x ≥ 1`. The exclude-all branch ensures `0` is in `L2`. Thus a key strictly below the target always exists: `lower_bound(M-x)` cannot equal `begin()`.

It can equal `end()`. That is fine: `prev(end())` selects the largest key of a nonempty map. With `M = 1`, both maps contain only zero; the target is one, and the same argument applies.

This is an invariant-backed dereference, rather than a missing correctness guard. If you change the problem to forbid empty half subsets, or allow negative unnormalized remainders, revisit the proof before reusing it.

For a company-style interview analogy, imagine an Amazon or Uber toy scheduling puzzle on a ten-slot cycle: landing exactly at the next cycle's zero is different from landing just before it. The predecessor search captures that distinction without scanning every partner.

## 4. The clock explains why wrap-around cannot win

Let's check the tempting alternative: choose the largest remainder from each side. In this example that means `8+8 = 16`, which becomes 6 after wrapping once around the ten-slot clock.

![A ten-slot remainder clock turns eight plus eight into six, while either eight paired with zero scores eight](./assets/meet_in_the_middle_diagram4_wrap_is_dominated.svg)

Start at clock slot 8 and advance eight ticks: `9,0,1,2,3,4,5,6`. The clock ends at **6**. But we can keep just the left choice, giving `8+0 = 8`, or just the right choice, giving `0+8 = 8`. Both beat the wrapped result.

That comparison works for every wrapped pair, not merely this example. Since `x,y < M`, a pair with `x+y ≥ M` has score `x+y-M`. Because `y < M`, that score is strictly less than `x`. Similarly, it is strictly less than `y`.

Both standalone choices are available because the other half can choose its empty subset. Therefore, **no wrapped pair can be globally optimal**. Searching non-wrapping partners for every `x` is sufficient.

### A short correctness argument

1. Include/exclude recursion generates each half subset and its exact remainder.
2. Every full subset decomposes into one generated subset from each half.
3. A wrapped pair is dominated by a valid standalone choice, so some optimal pair does not wrap.
4. For each fixed `x`, the predecessor search finds its best non-wrapping partner.
5. Taking the maximum of those candidates gives the global maximum.

This depends on the absence of cross-half selection constraints. An exact-cardinality problem may forbid the dominating standalone choice. Such a follow-up needs more state and a new matching argument.

For Meta or Google interview practice, use this as a proof exercise: when discarding a class of candidates, name the feasible candidate that beats every discarded one. “We can skip wrapping” is incomplete until the empty-subset choice makes the replacement valid.

### Count leaves, map keys, and lookup work separately

Let `a = floor(N/2)`, `b = ceil(N/2)`, `H1 = 2ᵃ`, `H2 = 2ᵇ`, and let `U1`, `U2` be the distinct key counts.

| Part of the source | Time | Storage / important detail |
| --- | --- | --- |
| Input array | `O(N)` | `O(N)` array elements |
| Generate left subsets | `O(H1 log(U1+1))` | `H1` leaves; only `U1` map entries |
| Generate right subsets | `O(H2 log(U2+1))` | `H2` leaves; only `U2` map entries |
| Match ordered left keys | `O(U1 log(U2+1))` | One member `lower_bound` per distinct left key |
| Active helper frames | Included in generation | `O(b+1)` frames; halves are generated sequentially |

Total time is `O(N + H1 log(U1+1) + H2 log(U2+1) + U1 log(U2+1))`. Total auxiliary space is `O(N + U1 + U2)` including the recursion stack. Using `Ui ≤ Hi` gives the loose bounds at the top of this guide.

For `N = 35`, the split is 17 and 18: **131,072 + 262,144 = 393,216 leaf visits**, compared with `2³⁵` full-array subsets. Those are counts, not a measured runtime. Map nodes store keys, counters, and tree bookkeeping; a vector's integer payload is not an estimate of this map's actual memory.

## 5. Trace every matching step, then revise in thirty seconds

The source iterates `L1` in sorted key order, not in recursive leaf order. Each orange cell below is the partner selected by `prev`; the small target arrow marks the `lower_bound` position. The repeated map rows are snapshots of the same `L2`, not copied containers.

![Four matching snapshots for left keys zero one three eight show predecessor partners eight eight six zero and running best scores eight nine nine nine](./assets/meet_in_the_middle_diagram5_matching_trace.svg)

| Step | `x` | Target `M-x` | `lower_bound` | Selected `y` | Candidate | Running `res` |
| --- | --- | --- | --- | --- | --- | --- |
| ① | 0 | 10 | `end()` | 8 | 8 | 8 |
| ② | 1 | 9 | `end()` | 8 | 9 | 9 |
| ③ | 3 | 7 | key 8 | 6 | 9 | 9 |
| ④ | 8 | 2 | key 2 | 0 | 8 | 9 |

Step ② uses all four original elements: total sum 19, remainder 9. Step ③ uses `[3,6]`, also scoring 9. Multiple optimal subsequences are fine; the source outputs only the score. Once it reaches `M-1`, the answer cannot improve, although this implementation continues the remaining lookups.

### 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Two map rows from one split array | Divide the choices | “Generate remainders independently for both halves.” |
| 2 | Four leaves `1,3,8,0` | Keep or skip every index | “Include first, exclude second; terminal calls insert remainders.” |
| 3 | Arrow from key 2 back to key 0 | Stay strictly below the boundary | “For `x`, choose the largest `y < M-x` using the predecessor of `lower_bound`.” |
| 4 | Clock ends at 6; standalone choices score 8 | Replace a bad pair by a feasible better choice | “A wrapped pair loses to either half alone, so wrapping cannot be optimal.” |
| 5 | `res` moves `8 → 9 → 9 → 9` | Keep the best candidate | “One ordered lookup per left key gives the maximum.” |

## 6. Source behavior and useful follow-ups

The complete preserved implementation is [solution.cpp](./solution.cpp). Its entry path is `main → solve → helper`, with two generation calls followed by the predecessor loop. The [interviewer Q&A](./problem.md) discusses the same proof and alternatives.

- **Input normalization:** the source does not run `arr[i] %= M` on input. It reduces every included running sum instead. That is sufficient under the stated bounds; its existing integer macro widens sums and map keys to `long long`.
- **Single input instance:** `cin >> t` is commented out and `t = 1`. The maps start empty. If you later enable repeated calls to `solve()`, clear both maps for each input; the current code does not do that.
- **Duplicates:** counts accumulate, but only keys are used. This differs from [4 Reversals](../4_reversals/problem.md), where a raw count was wrongly used to infer two different starting origins. Here a remainder's existence is all the matching loop needs.
- **Witness reconstruction:** retain one half-mask for each remainder and combine the selected masks. Use a 64-bit combined mask for 35 original indices; print selected indices in increasing order.
- **Exact target instead of maximum:** query whether `y = (K-x+M)%M` exists. It is an exact-key lookup, rather than a predecessor query.
- **Exactly `k` chosen elements:** group remainders by chosen count and pair complementary counts. The standalone-choice domination proof may no longer apply.
- **Negative values:** outside the original statement. If introduced, normalize C++ remainders into `[0,M)` before relying on these invariants.

For focused recall, cover the prose and explain three things from the pictures: why the left tree records 1 first, why equality at `M-x` is excluded, and which valid subset beats a wrapped pair. Those are the small details that make this implementation correct.
