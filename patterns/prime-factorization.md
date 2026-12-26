---
title: "Prime factorization — strip allowed primes"
aliases:
  - "DSA permitted-prime stripping"
type: pattern
topic: maths
patterns:
  - prime_factorization
tags:
  - dsa/type/pattern
  - dsa/topic/maths
  - dsa/pattern/prime_factorization
note_read_min: 4
estimate_basis: "Understand exhaustive prime removal, order independence, and the remaining-factor invariant"
---

# Prime factorization — inspect what remains

[Study home](../Study_Home.md) · [Maths roadmap](../topics/mathematics/README.md) · [Number theory](number-theory.md)

When an integer is valid exactly when its prime factors belong to a permitted set, repeatedly divide out each permitted prime. Use `while` to remove multiplicity, and inspect the final residual.

**Invariant:** after exhausting a prime, that prime is absent from the current integer; dividing by other primes cannot introduce it again. Every forbidden prime factor remains throughout the process. A final residual of 1 means all original factors were permitted.

| Concrete example | Saved visual guides |
| --- | --- |
| [Ugly Number](../topics/mathematics/ugly-number/problem.md) | [Explicit loops](../topics/mathematics/ugly-number/iterative-factor-division.md), [concise loop](../topics/mathematics/ugly-number/concise-loop.md), [BFS comparison](../topics/mathematics/ugly-number/bfs-queue.md) |

The positivity guard guarantees progress and avoids zero's infinite division loop. For the fixed set `{2, 3, 5}`, successful divisions number at most `floor(log₂ n)`, with constant auxiliary state. A variable-sized prime list has its own scanning/storage costs; don't copy the fixed-set bounds without checking that constraint.
