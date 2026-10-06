---
title: "Maths — DSA roadmap"
aliases:
  - "Maths study roadmap"
type: topic
topic: maths
patterns:
  - number_theory
  - prime_factorization
  - stars_and_bars
  - inclusion_exclusion
  - modular_arithmetic
tags:
  - dsa/type/topic
  - dsa/topic/maths
note_read_min: 3
intro_min: 5
estimate_basis: "Refresh factorization, labeled integer allocations, and modular counting before the indexed problems"
---

# Maths — factorization and counting

[Study home](../Study_Home.md) · [Number theory](../Patterns/number_theory.md) · [Prime factorization](../Patterns/prime_factorization.md)

[Stars and bars](../Patterns/stars_and_bars.md) · [Inclusion–exclusion](../Patterns/inclusion_exclusion.md) · [Modular arithmetic](../Patterns/modular_arithmetic.md)

**Prerequisites:** integer division and remainder, primes versus composites, the multiplicative identity 1, and repeated factors such as `8 = 2 × 2 × 2`. Allow about 5 minutes for this refresher.

For the counting branch, refresh combinations, nonnegative allocations to labeled positions, and modular multiplication. [Stars and Bars](../Maths/Basics/stars_and_bars/problem.md) and [Modular Exponentiation](../Maths/Basics/modular_exponentiation/problem.md) are useful prerequisite references; their full study budgets are not included in this partial roadmap.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| --- | --- | --- | --- | --- | --- |
| 1 | [Ugly Number](../Maths/ugly_number/problem.md) | Strip permitted prime factors | 30 min | 8 min | 15 min |
| 2 | [Character Encoding](../Maths/character_encoding/problem.md) | Stars and bars + inclusion–exclusion | 40 min | 10 min | 25 min |

**Partial roadmap totals:** first pass 75 min = 5 min topic introduction + 30 + 40 min for the two unique canonical problems. Review-only recall totals 18 min; timed re-solving totals 40 min. These totals cover the indexed problems only, not the entire repository's Maths folder.

Start with [iterative factor division](../Maths/ugly_number/iterative_factor_division.md). Read the [concise loop](../Maths/ugly_number/concise_loop.md) to compare equivalent control flow, then optionally trace the [BFS queue](../Maths/ugly_number/bfs_queue.md) to understand repeated states. Optional guides are not extra canonical problems and do not duplicate the roadmap budget.

For Character Encoding, use [reserve, shift, and cancel](../Maths/character_encoding/stars_and_bars_pie.md). Follow one invalid tuple through the overlap counts before reading the general formula.
