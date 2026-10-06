---
title: "Ugly Number — concise factor loop"
aliases:
  - "Ugly Number — outer factor and inner division loops"
type: approach
topic: maths
patterns:
  - number_theory
  - prime_factorization
tags:
  - dsa/type/approach
  - dsa/topic/maths
  - dsa/pattern/prime_factorization
parent_problem: "[[Maths/ugly_number/problem]]"
approach: concise_loop
note_read_min: 8
estimate_basis: "Trace outer-versus-inner loop state, repeated-factor counterexample, and phase invariant"
---

# Ugly Number — one loop chooses, one loop removes

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Problem and interview Q&A](./problem.md) · [Factorization pattern](../../Patterns/prime_factorization.md)

**Read and trace:** about 8 minutes. Easy; prime factor stripping. Interview practice contexts: Uber, Meta, Google, and Amazon.

**Source:** `OptimalApproaches::ConciseLoop::isUgly` in [solution.cpp](./solution.cpp). **Cost:** O(log n) time for positive inputs, O(1) auxiliary space.

| Sibling guide | Time | Space | Trade-off |
| --- | --- | --- | --- |
| [Three explicit division loops](./iterative_factor_division.md) | O(log n) | O(1) | Same algorithm; three visible phases |
| [BFS queue](./bfs_queue.md) | O(P), loosely O(3ᵈ) | O(W), loosely O(3ᵈ) | Stores and explores repeated paths |

Here `P` is inspected queue occurrences, `W` is peak queue size, and `d` is the number of allowed prime factors with multiplicity. This guide covers a separately saved implementation, though it shares the best bounds and mathematics with the three-loop version.

## Let's separate the two jobs

Think of three tools laid out on a workbench: remove 2s, remove 3s, remove 5s. The **outer `for` loop** picks the next tool. The **inner `while` loop** keeps using that tool until it no longer fits.

That separation makes the code concise without changing the logic. `factor` stays fixed while `n` changes repeatedly. Only when divisibility fails does `factor` advance.

## 1. Trace 72 with the chosen tool held still

![Factor cells 2, 3, and 5 with repeated divisions of 72 to 9, then to 1, and a skipped factor 5 phase](./assets/concise_loop_diagram1_outer_inner_72.svg)

The top cells are the fixed three-element factor list. The pointer selects 2 for the first phase. Every lower number box is a snapshot of the same local `n`, not a separate runtime array.

1. With `factor = 2`, the inner loop follows `72 → 36 → 18 → 9`. Notice that the outer pointer does not move during those three divisions.
2. `9 % 2 != 0` ends the inner loop. The outer loop selects `factor = 3`, and the same `n` follows `9 → 3 → 1`.
3. `1 % 3 != 0` ends that phase. The outer loop selects 5, but `1 % 5 != 0`, so there are no divisions.
4. After all three factor visits, `n == 1` returns `true`.

The code has no early return when a phase first reaches 1. Subsequent phases simply skip. The guard `if (n <= 0) return false;` runs before the factor loop; it prevents zero from getting stuck inside `while`.

## 2. Why an inner if fails

![Incorrect single division of 8 leaving 4 and returning false, alongside repeated divisions correctly reaching 1](./assets/concise_loop_diagram2_if_vs_while.svg)

Use the same input, `8`, on both sides. One division by 2 leaves `4`. Neither 3 nor 5 can remove its remaining 2-blocks, so the incorrect one-shot version rejects an ugly number.

The lower row keeps `factor = 2` throughout `8 → 4 → 2 → 1`. That is exactly the saved `while` loop. A single factor visit can require many successful divisions.

Imagine a hypothetical Meta job-batching interview exercise: a batch can be split repeatedly into equal groups, and the validator must check all repetitions of a permitted group count. Finishing one split doesn't prove the rest of the batch is irreducible. This is a teaching analogy, not a description of Meta's systems; Uber, Google, and Amazon-themed batching exercises can illustrate the same issue.

## 3. The phase boundary is a promise

![Prime blocks of 150 with 2 removed before the 75 residual, 3 removed before 25, and both 5 blocks removed before 1](./assets/concise_loop_diagram3_phase_invariant.svg)

Start with `150 = 2 × 3 × 5 × 5`. The orange block marks the factor currently being exhausted. Strike-throughs show removals; downward arrows connect the residuals.

After the 2-phase, the residual is `75 = 3 × 5 × 5`, with **no factor 2 left**. After the 3-phase, it is `25 = 5 × 5`, with **no factor 2 or 3 left**. The 5-phase needs two divisions, `25 → 5 → 1`. Then no allowed factors remain.

That promise cannot be broken by a later phase: dividing by 3 or 5 cannot introduce a factor 2 into a positive integer that no longer contains one. The outer loop never needs to return to an earlier factor.

For a non-ugly input such as `14`, the 2-phase leaves `7`; the 3- and 5-phases skip and the final comparison returns `false`. For `1`, every phase skips and the result is `true`.

## Why it works and what it costs

Uniqueness of prime factorization lets each phase remove precisely the copies of its chosen prime. After the last phase, `n` is the original number with every 2, 3, and 5 removed. A residual of 1 proves there was no other prime factor; a larger residual proves there was.

There are exactly three outer iterations. Across all inner loops, every successful division reduces `n` by at least 2, so there are at most `floor(log₂ n)` divisions: **O(log n) time**. Each phase also performs one final failing divisibility check. The factor list always has three elements; it does not grow with input. Together with scalar `n` and `factor`, this gives **O(1) auxiliary space**.

For positive signed 32-bit inputs, the total successful-division count is at most 30. Unknown CPU timing is not needed to justify the bound. Since `n` is passed by value, the caller's original integer remains available.

## 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Pointer over factor 2 | Outer chooses, inner repeats | “The factor stays fixed until all its copies are removed.” |
| 2 | `72 → 36 → 18 → 9` | One visit can do several divisions | “There are three factor visits, not three total divisions.” |
| 3 | Red residual `4` | One-shot division is incomplete | “I use while rather than if for repeated prime factors.” |
| 4 | `150 → 75 → 25 → 1` | Earlier factors stay absent | “Later divisions cannot reintroduce an exhausted prime.” |
| 5 | Final `1` | The residual is the answer | “After the positivity guard, stripping all allowed factors gives O(log n) time and O(1) space.” |

## Complete implementation of this saved approach

```cpp
#include <initializer_list>
using namespace std;

class ConciseLoop {
public:
    bool isUgly(int n) {
        if (n <= 0) return false;
        for (int factor : {2, 3, 5}) {
            while (n % factor == 0) {
                n /= factor;
            }
        }
        return n == 1;
    }
};
```

The fixed initializer list implements the factor cells in the first picture. This matches `OptimalApproaches::ConciseLoop` in [solution.cpp](./solution.cpp).
