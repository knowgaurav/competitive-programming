---
title: "Character Encoding — stars and bars with inclusion–exclusion"
aliases:
  - "Character Encoding — reserve, shift, and cancel"
  - "Character Encoding — stars and bars PIE visual guide"
type: approach
topic: maths
patterns:
  - stars_and_bars
  - inclusion_exclusion
  - modular_arithmetic
tags:
  - dsa/type/approach
  - dsa/topic/maths
  - dsa/pattern/stars_and_bars
  - dsa/pattern/inclusion_exclusion
  - dsa/pattern/modular_arithmetic
parent_problem: "[[Maths/character_encoding/problem]]"
approach: stars_and_bars_pie
note_read_min: 20
focus_recall_min: 5
estimate_basis: "Trace five concrete diagrams, explain overlap cancellation, and inspect the saved factorial-table implementation"
---

# Character Encoding — reserve, shift, and cancel

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Problem and interview Q&A](./problem.md) · [Stars and bars](../../Patterns/stars_and_bars.md) · [Inclusion–exclusion](../../Patterns/inclusion_exclusion.md) · [Modular arithmetic](../../Patterns/modular_arithmetic.md)

**Read and trace:** about 20 minutes. **Focused recall:** about 5 minutes. These are adjustable mentor estimates.

**Pattern:** counting ordered, bounded integer sums. **Difficulty:** intermediate combinatorics; the overlap proof is the main learning step. **Interview practice lenses:** Uber, Meta, Google, Amazon; the company examples below are hypothetical exercises.

**Saved approach:** `solve()` with `nCr()`, `precompute()`, and `power()` in the [source implementation](./solution.cpp). This is the only algorithm implemented in the file, so this problem has one approach guide. It uses two global factorial tables and changes only local scalar state during a query.

Let `J = min(n, floor(k/m))`. Query time is **Θ(J + 1)** and extra query space is **Θ(1)**. The saved program also performs **Θ(FMAX + log MOD)** preprocessing and stores **Θ(FMAX)** table entries, with `FMAX = 200005`. A rolling prefix-sum DP is a correct, unimplemented alternative with O(nk) time and O(k) space.

## 1. Let the dividers do the counting

![Two assignments represented by five unit dots and two divider bars, including empty positions](./assets/stars_and_bars_pie_diagram1_bars_and_empty_positions.svg)

Let's break this down together. A message has `n` distinct positions, and each position holds a value from `0` through `m−1`. We want their sum to be exactly `k`. The positions have identities: `(2,0,3)` and `(0,2,3)` are different messages.

First, temporarily lift the upper ceiling. Picture the sum as identical unit tokens. The drawing uses five blue dots and two purple dividers for three positions. Read from left to right; the number of dots between neighboring dividers becomes that position's value.

In the first row, the dividers occupy slots `2` and `3` among seven slots. Two dots come before the first divider, none lie between the adjacent dividers, and three follow the second. That is `(2,0,3)`.

In the second row, the divider slots are `0` and `5`. A divider at the beginning creates an empty first position. Four dots lie between the dividers and one follows them, giving `(0,4,1)`.

**Why this is the useful leap:** every unrestricted assignment has exactly one divider arrangement, and every arrangement gives exactly one assignment. Count the `n−1` divider slots among `k+n−1` total slots:

$$U(k,n)=\binom{k+n-1}{n-1}.$$

Zero values explain why adjacent dividers and end dividers are allowed. The picture counts arrangements, not permutations of distinguishable dots. These two rows are unrestricted examples; the second row would violate a ceiling of `m=3`.

This correspondence is the standard nonnegative stars-and-bars construction. [CP-Algorithms: stars and bars](https://cp-algorithms.com/combinatorics/stars_and_bars.html)

## 2. Reserve a block, then distribute what remains

![Selected positions give up three reserved units, converting violating tuples to unrestricted residual tuples](./assets/stars_and_bars_pie_diagram2_reserve_and_shift.svg)

Now restore the ceiling. We will use `n=3, m=3, k=6` for the rest of the counting trace, so each valid value must be `0`, `1`, or `2`. A value of **3 is already a violation**.

Instead of trying to generate only good assignments, count assignments that violate selected positions. Think of putting three units into each selected position in advance. Whatever remains can be distributed freely.

Follow the first row of the drawing:

1. Select `S={1}`, so `j=1`. The example assignment is `(4,1,1)`.
2. Reserve three units from `x₁`. The residual assignment becomes `(1,1,1)`.
3. The residual sum is `6−3=3`. It is distributed across **all three positions**, including the selected one.

The reverse move is just as important: add three to the first residual coordinate and recover `(4,1,1)`. This reversible shift proves that the counting transformation loses no assignments.

In the second row, select `S={1,2}`, so `j=2`. The example `(3,3,0)` becomes `(0,0,0)` after reserving three from each selected coordinate. The residual sum is zero, and there is exactly one residual assignment for this selected pair.

For a fixed subset `S` of size `j`, define `yᵢ=xᵢ−m` when `i` is selected, and `yᵢ=xᵢ` otherwise. Then every `yᵢ` is nonnegative and their sum is `k−jm`. Consequently:

$$\text{ways for one selected subset}=\binom{k-jm+n-1}{n-1}.$$

All subsets of the same size have the same count because the ceiling is uniform. There are `C(n,j)` such subsets. Their combined term is:

$$T_j=\binom{n}{j}\binom{k-jm+n-1}{n-1}.$$

**Pause here:** `j` is the size of the subset we select. It does **not** mean the tuple has exactly `j` bad coordinates. Unselected coordinates may also violate the ceiling. Those overlaps are intentional; they are what the next diagram cancels.

This uniform-bound shift is the inclusion–exclusion construction for bounded sums. [CP-Algorithms: upper-bound integer sums](https://cp-algorithms.com/combinatorics/inclusion-exclusion.html#number-of-upper-bound-integer-sums)

## 3. Why subtracting single violations is insufficient

![The same invalid tuple contributes once to the unrestricted count, twice negatively to singleton counts, and once positively to the pair count](./assets/stars_and_bars_pie_diagram3_overlap_cancellation.svg)

Look at `(3,3,0)`. Its first two positions violate the ceiling. The four branches in the picture are **four appearances of the same tuple**, not four distinct encodings.

The empty selected subset counts it once: `+1`. Selecting `{1}` subtracts it once. Selecting `{2}` subtracts it again. Selecting `{1,2}` adds it back once. Its final weight is `1−1−1+1=0`, exactly what an invalid tuple needs.

If we stopped after the singleton subtraction, the tuple would have weight `−1`. Adding the overlap does not make this tuple valid; it repairs the extra subtraction so that its final contribution is zero.

The bottom row is `(2,2,2)`. None of its positions violates the ceiling. Only the empty selected subset can count it, so its final weight stays `+1`.

**A company practice analogy:** imagine an Amazon-style allocation exercise with three labeled bins, two units of capacity per bin, and six identical units to assign. A placement overfilling two bins belongs to both single-bin error counts. Counting error memberships as if they were distinct placements subtracts it twice. The same overlap issue appears in hypothetical Uber bonus allocations, Meta quota allocations, and Google symbol checksums; these are interview analogies, not claims about those systems.

Two easy traps now become visible. Reserving `m−1` instead of `m` would wrongly mark the valid value `2` as bad. Removing selected positions from the residual distribution would lose assignments such as `(4,1,1)`, whose selected position still has one unit left after the shift.

## 4. Follow the exact loop and its invariant

![All 28 nonnegative tuples summing to six, with invalid tuples crossed out and the modular accumulator traced through three iterations](./assets/stars_and_bars_pie_diagram4_assignments_and_loop.svg)

The triangular arrangement lists every nonnegative triple summing to six exactly once. Within a row, `x₂` is fixed; `x₁` increases while `x₃` decreases. The rows contain `7,6,5,4,3,2,1` triples, totaling 28.

Red cells have one bad coordinate. Purple cells have two: `(0,3,3)`, `(3,0,3)`, and `(3,3,0)`. Every bad tuple has a physical cross beside it. The sole green cell is `(2,2,2)`.

The saved loop groups subsets by size rather than visiting these 28 tuples:

| `j` | Selected-subset choices | Residual sum | Ways per selected subset | Signed term | Mathematical partial sum | Actual `ans` modulo `MOD` |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | C(3,0) = 1 | 6 | C(8,2) = 28 | +28 | 28 | 28 |
| 1 | C(3,1) = 3 | 3 | C(5,2) = 10 | −30 | −2 | 1000000005 |
| 2 | C(3,2) = 3 | 0 | C(2,2) = 1 | +3 | 1 | 1 |

At `j=3`, reserving nine units would exceed the six available units. The loop's `j*m <= k` guard stops the query before that term. There are exactly `J+1` iterations, including `j=0` even when `k=0`.

Notice the register `1000000005` in the drawing. It represents the temporary mathematical value `−2` modulo `1000000007`. The source never stores `−2` here: its subtraction is `(ans - term + MOD) % MOD`. The final `+3` wraps that register to `1`.

**The loop invariant:** after iteration `j`, `ans` is congruent to the sum of all signed intersection counts through subset size `j`. A partial sum need not be a nonnegative count of a finished set. The final sum is the answer.

**The five-second proof:** a tuple with `r` bad coordinates appears once for every selected subset of those `r` coordinates. Its signed weight is

$$\sum_{j=0}^{r}(-1)^j\binom{r}{j}=(1-1)^r.$$

For `r>0`, that weight is zero. For `r=0`, only the empty subset exists, giving weight one. Every invalid tuple disappears and every valid tuple survives exactly once. Any tuple with `r` violations needs at least `rm` units, so the code's stopping bound includes every intersection that could contain that tuple.

**What it costs:** each iteration performs two constant-time `nCr()` calls and a few scalar operations. The query needs Θ(J+1) time and Θ(1) additional space. Preprocessing is Θ(FMAX + log MOD): two linear passes plus one binary exponentiation. The two global tables remain allocated for the whole program; preprocessing space must be included when describing total memory.

## 5. Make the combination query a set of lookups

![Forward factorial and backward inverse-factorial arrays feed three concrete lookups into nCr of eight choose two](./assets/stars_and_bars_pie_diagram5_factorial_lookups.svg)

Think of `precompute()` as stocking a shelf before answering a query. The blue row grows factorials left to right. The purple row shows inverse factorials; the backward arrow matches the source's reverse pass. All displayed inverse values are actual residues modulo `1000000007`.

For the first loop term, `nCr(8,2)` reads `fact[8]=40320`, `invFact[2]=500000004`, and `invFact[6]=301388891`. Multiplying these residues with the source's intermediate modulo reductions gives 28. No factorial is recomputed inside the query.

The drawing displays indices `0…8` as a small window into the real tables. The saved code first builds **all** `FMAX` factorial entries, seeds `invFact[FMAX−1]` using `power(fact[FMAX−1], MOD−2)`, and then fills inverse factorials backward. It does not seed the inverse pass at index 8.

Why does that seed have an inverse? Every factorial index in the saved table is less than the prime `MOD`, so none of its factors is divisible by `MOD`. Its factorial residue is nonzero. The factorial itself may be much larger than `MOD`; that is harmless. [CP-Algorithms: binomial coefficients modulo a large prime](https://cp-algorithms.com/combinatorics/binomial-coefficients.html#binomial-coefficient-modulo-large-prime)

### 30-second rapid revision flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| --- | --- | --- | --- |
| 1 | Adjacent purple dividers | Zero-valued positions are legal | “Unbounded nonnegative sums correspond to `n−1` bars among `k+n−1` slots.” |
| 2 | Three units leave each selected coordinate | A violation can be shifted to zero | “Choose `j` positions, reserve `jm`, and distribute the residual across all `n` positions.” |
| 3 | `(3,3,0)` appears in four branches | Intersections repair repeated subtraction | “An invalid tuple with `r` bad coordinates gets weight `(1−1)^r=0`.” |
| 4 | The green `(2,2,2)` and three registers | Group by subset size and alternate signs | “For `3,3,6`, the terms are `28−30+3=1`; the loop stops before a negative residual.” |
| 5 | Three highlighted array entries | Prepay the combination arithmetic | “After table setup, query time is Θ(J+1), extra query space is Θ(1), and total table space is Θ(FMAX).” |

## 6. Read the saved implementation with the right contract

The complete implementation is [solution.cpp](./solution.cpp). Read `power()`, `nCr()`, `precompute()`, `solve()`, and `main()` in that order. The unrelated competitive-programming template helpers do not participate in this counting algorithm.

The central loop below matches the saved source. The namespace declaration follows this repository's snippet convention; `MOD` and `nCr()` are supplied by the linked implementation.

```cpp
using namespace std;

int ans = 0;
for (int j = 0; j <= n && j * m <= k; j++) {
  int term = nCr(n, j) * nCr(k - j * m + n - 1, n - 1) % MOD;
  if (j % 2 == 0) ans = (ans + term) % MOD;
  else            ans = (ans - term + MOD) % MOD;
}
```

The saved file uses `#define int long long`, so the loop variables, table entries, and products are 64-bit. Each factor is reduced modulo `MOD` before the next multiplication; products of two residues fit in signed 64-bit arithmetic. Removing the macro in a different implementation requires deliberate 64-bit multiplication.

The query contract is `n>=1`, `m>=1`, `k>=0`, with every nonnegative combination top index below `FMAX`. Both `nCr(n,j)` and the residual combination access tables: a sufficient bound is `max(n, k+n−1) < FMAX`. The `nCr()` guard rejects negative arguments and `b>a`, but it does **not** check the upper table limit.

The source reads **one** `n m k` query: `t=1` and the test-count read is commented out. It does not have a separate `k > n*(m−1)` early return; inclusion–exclusion still cancels impossible assignments. A capacity check is a possible future optimization, not a branch implemented in this file.

With 8-byte table entries, the two arrays occupy `2 × 200005 × 8 = 3200080` bytes, about 3.05 MiB. Query stack use is constant and there is no recursion.

### Say these cases aloud

| Input `(n,m,k)` | Count | What the source does |
| --- | --- | --- |
| `(3,3,0)` | 1 | Only `j=0`; the all-zero tuple survives. |
| `(3,1,1)` | 0 | `+3−3`; only zero-valued characters are allowed. |
| `(3,7,6)` | 28 | The bound cannot be violated; only unrestricted stars and bars contributes. |
| `(1,3,2)` | 1 | The only coordinate must equal 2. |
| `(1,3,3)` | 0 | The two terms are `+1−1`. |
| `(3,3,7)` | 0 | Capacity is six; the terms cancel as `36−45+9`. |

For recall, hide the guide and explain why a subset of size `j` does not mean exactly `j` violations. Then trace `(3,3,0)` through its four appearances. If you can do those two things, the alternating formula has a reason you can reconstruct.

[Back to the interview notes](./problem.md) · [Unbounded stars and bars prerequisite](../Basics/stars_and_bars/problem.md) · [Modular exponentiation prerequisite](../Basics/modular_exponentiation/problem.md)
