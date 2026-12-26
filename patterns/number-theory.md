---
title: "Number theory — divisibility and invariant factors"
aliases:
  - "DSA number theory pattern"
type: pattern
topic: maths
patterns:
  - number_theory
tags:
  - dsa/type/pattern
  - dsa/topic/maths
  - dsa/pattern/number_theory
note_read_min: 4
estimate_basis: "Review divisibility, factor multiplicity, and legal reductions through one concrete problem"
---

# Number theory — ask what arithmetic preserves

[Study home](../Study_Home.md) · [Maths roadmap](../topics/mathematics/README.md) · [Prime factorization](prime-factorization.md)

Use arithmetic structure when a problem asks about divisibility, permitted factors, or exact repeated splitting. Start with the input domain: zero and negatives may not obey the positive-integer progress argument.

For Ugly Number, division by a permitted prime removes one copy of that prime and preserves every other prime factor. A forbidden prime therefore survives every allowed reduction. Prime factorization gives a way to follow one deterministic sequence instead of enumerating all orders.

| Concrete example | What to explain |
| --- | --- |
| [Ugly Number](../topics/mathematics/ugly-number/problem.md) | Positivity guard, repeated division, and the residual test |

Do not confuse “has only allowed prime factors” with “is divisible by at least one allowed number.” For example, 14 is divisible by 2 but still contains the forbidden factor 7.
