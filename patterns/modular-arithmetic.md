---
title: "Modular arithmetic — normalized counting and inverse tables"
aliases:
  - "Modular arithmetic pattern"
type: pattern
topic: maths
patterns:
  - modular_arithmetic
tags:
  - dsa/type/pattern
  - dsa/topic/maths
  - dsa/pattern/modular_arithmetic
note_read_min: 5
estimate_basis: "Refresh normalized subtraction, inverse existence, and factorial-table indexing"
---

# Modular arithmetic — preserve congruence through counting

[Study home](../Study_Home.md) · [Maths roadmap](../topics/mathematics/README.md) · [Inclusion–exclusion](inclusion-exclusion.md)

**Read:** about 5 minutes. Use modular counting when exact counts grow beyond machine-sized integers or the statement asks for a residue.

The invariant is congruence: each arithmetic update stores the same residue as the corresponding exact calculation. Keep subtraction normalized; a negative partial inclusion–exclusion sum is allowed mathematically even when the stored register lies in `0…MOD−1`.

Modular division requires an invertible denominator. With prime modulus `p` and factorial indices below `p`, factorial residues are nonzero and have inverses. Precomputing factorials and inverse factorials makes each combination a constant number of table reads and modular multiplications. Still check that the requested index fits the allocated table.

| Actual example | What to revisit |
| --- | --- |
| [Modular Exponentiation prerequisite](../topics/mathematics/basics/modular-exponentiation/problem.md) | Binary exponentiation and the inverse seed. |
| [Character Encoding](../topics/mathematics/character-encoding/problem.md) | Alternating counts and constant-time combination lookups after preprocessing. |

The [Character Encoding guide](../topics/mathematics/character-encoding/stars-and-bars-pie.md) traces `28`, `1000000005`, and `1` as the actual modular accumulator states for `28−30+3`.
