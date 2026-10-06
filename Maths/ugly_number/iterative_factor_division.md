---
title: "Ugly Number — iterative factor division"
aliases:
  - "Ugly Number — three division loops"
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
approach: iterative_factor_division
note_read_min: 10
estimate_basis: "Trace three factor phases, prove the residual test, and review zero/repeated-factor traps"
---

# Ugly Number — strip the prime blocks

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Problem and interview Q&A](./problem.md) · [Factorization pattern](../../Patterns/prime_factorization.md)

**Read and trace:** about 10 minutes. Easy; prime factor stripping. Interview practice contexts: Uber, Meta, Google, and Amazon.

**Source:** `OptimalApproaches::IterativeFactorDivision::isUgly` in [solution.cpp](./solution.cpp). **Cost:** O(log n) time for positive inputs, O(1) auxiliary space. Invalid inputs take O(1) time.

| Sibling guide | Time | Space | Trade-off |
| --- | --- | --- | --- |
| [BFS queue](./bfs_queue.md) | O(P), loosely O(3ᵈ) | O(W), loosely O(3ᵈ) | Explores repeated removal orders |
| [Concise factor loop](./concise_loop.md) | O(log n) | O(1) | Same mathematics with an outer loop |

Here `P` counts inspected queue entries, `W` is peak queue size, and `d` counts allowed prime factors with multiplicity.

## The mental leap: remove blocks in any order

Let's break this down together. Suppose the number is built from 2-blocks, 3-blocks, 5-blocks, and perhaps some other prime blocks. Removing a 2-block never turns a 3-block into something else. You can empty all the 2s first, then the 3s, then the 5s.

That is why this implementation needs no choices, queue, or visited set. It carries a single shrinking integer through three loops. The input parameter is passed by value, so changing local `n` does not modify the caller's integer.

## 1. Follow the same register through 180

![Three repeated-division phases taking 180 through 90, 45, 15, 5, and 1](./assets/iterative_factor_division_diagram1_strip_180.svg)

The boxes are snapshots of **one local integer**, not an allocated array. The arrows between rows carry that same value into the next loop.

1. The 2-loop turns `180 → 90 → 45`. It stops because `45 % 2 != 0`.
2. The 3-loop starts with that `45`, then turns `45 → 15 → 5`. It stops because `5 % 3 != 0`.
3. The 5-loop turns `5 → 1`. It stops because `1 % 5 != 0`.
4. The final comparison sees `n == 1`, so the answer is `true`.

Five successful divisions remove the five allowed prime factors: `180 = 2 × 2 × 3 × 3 × 5`. The guards also do a final unsuccessful check for each completed loop; that is constant overhead.

## 2. See the forbidden block survive

![Prime blocks of 420 with 2, 2, 3, and 5 crossed out while 7 remains, compared with 180 reducing to 1](./assets/iterative_factor_division_diagram2_residual_7.svg)

For `420 = 2 × 2 × 3 × 5 × 7`, the red strike-throughs remove exactly the allowed blocks. Numerically, the saved code follows `420 → 210 → 105 → 35 → 7`. The remaining `7` is untouched by every later test, and the function returns `false`.

The lower trace contrasts `180`, whose allowed blocks all disappear and leave the multiplicative identity `1`. “Nothing left” means `1` for multiplication, not `0`.

Imagine a hypothetical warehouse exercise where a batch may be repeatedly split into 2, 3, or 5 equal groups. A remaining 7-group batch cannot be decomposed using those allowed group counts. This is an Amazon-themed teaching story, not a claim about a production system. The same validation idea can frame hypothetical Uber fare-batch, Meta work-batch, or Google task-batch interview questions.

## 3. Guard zero, and keep dividing

![Zero repeatedly dividing back to zero without a guard, and 8 correctly reducing through 4 and 2 to 1](./assets/iterative_factor_division_diagram3_guard_and_repetition.svg)

The top-left cycle shows why the first line matters: `0 % 2 == 0`, but `0 / 2` is still `0`. Without the guard, the first loop never makes progress. The right side shows the actual `n <= 0` rejection.

The lower chain is the other common trap. `8` needs **three** divisions by 2. Replacing `while` with `if` removes just one factor and leaves `4`, which would be rejected incorrectly after testing 3 and 5.

For `n = 1`, the guard allows it, all three loops skip, and the final comparison succeeds. Negative inputs, including the minimum signed integer, are rejected before arithmetic.

## The five-second proof

Write `n = 2ᵃ × 3ᵇ × 5ᶜ × k`, where `k` has none of those three prime factors. The first loop removes exactly `a` copies of 2; the next removes exactly `b` copies of 3; the last removes exactly `c` copies of 5. Each loop preserves all other prime factors. What remains is exactly `k`.

Therefore the answer is `true` precisely when `k = 1`. Removing allowed primes in another order would leave the same `k`, by uniqueness of prime factorization. The pictured `7` is the invariant made visible.

## What the cost really means

There are `a + b + c` successful divisions, each shrinking a positive integer by at least 2. Thus `a + b + c <= floor(log₂ n)`, giving **O(log n) time** under the usual fixed-word arithmetic model. For the problem's signed 32-bit range, there are at most **30 successful divisions in total**; the three separate maxima cannot all occur in one input. Three terminating loop checks and the final comparison add constant overhead.

Only local scalar state is carried from one snapshot to the next, giving **O(1) auxiliary space**. That does not mean a literal zero bytes of state. The factor pictures and snapshot boxes are explanations, not runtime containers.

## 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | `180 → 90 → 45` | Fully exhaust one prime | “I divide by 2 repeatedly before moving on.” |
| 2 | The surviving `7` | Forbidden factors never disappear | “The final residual detects any prime outside 2, 3, and 5.” |
| 3 | Zero's cycle | Progress requires positive input | “I reject n <= 0 before all loops.” |
| 4 | `8 → 4 → 2 → 1` | Multiplicity matters | “While handles repeated factors; one if would fail.” |
| 5 | One shrinking register | No branching or growing memory | “At most log₂ n successful divisions, with constant auxiliary space.” |

## Complete implementation of this saved approach

```cpp
#include <iostream>
using namespace std;

class IterativeFactorDivision {
public:
    bool isUgly(int n) {
        if (n <= 0) return false;

        while (n % 2 == 0) n /= 2;
        while (n % 3 == 0) n /= 3;
        while (n % 5 == 0) n /= 5;

        return n == 1;
    }
};
```

This is the saved companion algorithm with formatting shortened for reading. The full source remains in [solution.cpp](./solution.cpp).
