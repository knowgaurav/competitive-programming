---
title: Maths — DSA roadmap
aliases:
- Maths study roadmap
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
estimate_basis: Refresh factorization, labeled integer allocations, and modular counting before the indexed problems
---

# Maths — factorization and counting

[Study home](../../Study_Home.md) · [Number theory](../../patterns/number-theory.md) · [Prime factorization](../../patterns/prime-factorization.md)

[Stars and bars](../../patterns/stars-and-bars.md) · [Inclusion–exclusion](../../patterns/inclusion-exclusion.md) · [Modular arithmetic](../../patterns/modular-arithmetic.md)

**Prerequisites:** integer division and remainder, primes versus composites, the multiplicative identity 1, and repeated factors such as `8 = 2 × 2 × 2`. Allow about 5 minutes for this refresher.

For the counting branch, refresh combinations, nonnegative allocations to labeled positions, and modular multiplication. [Stars and Bars](basics/stars-and-bars/problem.md) and [Modular Exponentiation](basics/modular-exponentiation/problem.md) are useful prerequisite references; their full study budgets are not included in this partial roadmap.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| --- | --- | --- | --- | --- | --- |
| 1 | [Ugly Number](ugly-number/problem.md) | Strip permitted prime factors | 30 min | 8 min | 15 min |
| 2 | [Character Encoding](character-encoding/problem.md) | Stars and bars + inclusion–exclusion | 40 min | 10 min | 25 min |

**Partial roadmap totals:** first pass 75 min = 5 min topic introduction + 30 + 40 min for the two unique canonical problems. Review-only recall totals 18 min; timed re-solving totals 40 min. These totals cover the indexed problems only, not the entire repository's Maths folder.

Start with [iterative factor division](ugly-number/iterative-factor-division.md). Read the [concise loop](ugly-number/concise-loop.md) to compare equivalent control flow, then optionally trace the [BFS queue](ugly-number/bfs-queue.md) to understand repeated states. Optional guides are not extra canonical problems and do not duplicate the roadmap budget.

For Character Encoding, use [reserve, shift, and cancel](character-encoding/stars-and-bars-pie.md). Follow one invalid tuple through the overlap counts before reading the general formula.

## Problem directory

Check the formula on small inputs by enumeration. Before dividing under a modulus, establish whether the denominator has an inverse.

[Study plan](../../docs/study-plan.md) · [All topics](../../Study_Home.md#topics)

| Order | Exercise | Group |
| ---: | --- | --- |
| 1 | [Square](../../practice-sets/minimal/set-02/square/problem.md) | Minimal · Set 02 |
| 2 | [Exponentiation](exponentiation/problem.md) | Mathematics |
| 3 | [Bit Strings](combinatorics/bit-strings/problem.md) | Combinatorics |
| 4 | [Exponentiation CSES](number-theory/exponentiation-cses/problem.md) | Number Theory |
| 5 | [Multiples of 3 and 5](combinatorics/multiples-of-3-and-5/problem.md) | Combinatorics |
| 6 | [T Primes](number-theory/t-primes/problem.md) | Number Theory |
| 7 | [Segmented Sieve](number-theory/segmented-sieve/problem.md) | Number Theory |
| 8 | [Euler’s Phi Function](number-theory/eulers-phi-function/problem.md) | Number Theory |
| 9 | [Paired Cubes](number-theory/paired-cubes/problem.md) | Number Theory |
| 10 | [Not Divisible](number-theory/not-divisible/problem.md) | Number Theory |
| 11 | [nCr Table](ncr-table/problem.md) | Mathematics |
| 12 | [Binomial Coefficients](binomial-coefficients/problem.md) | Mathematics |
| 13 | [Derangement](derangement/problem.md) | Mathematics |
| 14 | [Kolya and Tanya](combinatorics/kolya-and-tanya/problem.md) | Combinatorics |
| 15 | [Lucky Number (draft)](combinatorics/lucky-number/problem.md) | Combinatorics · draft |
| 16 | [Pashmak and Flowers](combinatorics/pashmak-and-flowers/problem.md) | Combinatorics |
| 17 | [Pasha and Stick](combinatorics/pasha-and-stick/problem.md) | Combinatorics |
| 18 | [Ski Resort](combinatorics/ski-resort/problem.md) | Combinatorics |
| 19 | [Yet Another Broken Keyboard](combinatorics/yet-another-broken-keyboard/problem.md) | Combinatorics |
| 20 | [Solve the Equation](solve-the-equation/problem.md) | Mathematics |
| 21 | [Kth Beautiful String](combinatorics/kth-beautiful-string/problem.md) | Combinatorics |
| 22 | [Random Teams](combinatorics/random-teams/problem.md) | Combinatorics |
| 23 | [Cream Puff](number-theory/cream-puff/problem.md) | Number Theory |
| 24 | [Inefficient Program](miscellaneous/inefficient-program/problem.md) | Miscellaneous |
| 25 | [Hard Floor](miscellaneous/hard-floor/problem.md) | Miscellaneous |
| 26 | [How Many Solutions](miscellaneous/how-many-solutions/problem.md) | Miscellaneous |
| 27 | [Recurring Fractions](miscellaneous/recurring-fractions/problem.md) | Miscellaneous |
| 28 | [No of Diagonals](combinatorics/no-of-diagonals/problem.md) | Combinatorics |
| 29 | [GCD](basics/gcd/problem.md) | Basics |
| 30 | [Modular Exponentiation](basics/modular-exponentiation/problem.md) | Basics |
| 31 | [Sieve of Eratosthenes](basics/sieve-of-eratosthenes/problem.md) | Basics |
| 32 | [Prime Factorization](basics/prime-factorization/problem.md) | Basics |
| 33 | [Stars and Bars](basics/stars-and-bars/problem.md) | Basics |
| 34 | [Week Day](../../practice-sets/minimal/set-02/week-day/problem.md) | Minimal · Set 02 |
| 35 | [Character Encoding](character-encoding/problem.md) | Mathematics |
| 36 | [Ugly Number](ugly-number/problem.md) | Mathematics |
| 37 | [Attacking Knights](../../practice-sets/standard/set-02/attacking-knights/problem.md) | Standard · Set 02 |
| 38 | [Integer Break](../../practice-sets/standard/set-03/int-break/problem.md) | Standard · Set 03 |
| 39 | [Big Factorial](../../practice-sets/standard/set-04/big-factorial/problem.md) | Standard · Set 04 |
| 40 | [Non Zero Digit](../../practice-sets/standard/set-04/non-zero-digit/problem.md) | Standard · Set 04 |
| 41 | [Tricky Sum](../../practice-sets/standard/set-04/tricky-sum/problem.md) | Standard · Set 04 |
| 42 | [Number of Ways to Reach B](number-of-ways-to-reach-b/problem.md) | Combinations |

## Study examples

- Exact nCr · [Example](examples/exact-ncr/example.cpp)
