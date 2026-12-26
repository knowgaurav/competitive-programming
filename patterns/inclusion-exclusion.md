---
title: "Inclusion–exclusion — cancel overlapping violations"
aliases:
  - "Inclusion exclusion pattern"
  - "PIE counting pattern"
type: pattern
topic: maths
patterns:
  - inclusion_exclusion
tags:
  - dsa/type/pattern
  - dsa/topic/maths
  - dsa/pattern/inclusion_exclusion
note_read_min: 5
estimate_basis: "Follow the signed weight of one object belonging to multiple bad sets"
---

# Inclusion–exclusion — count memberships carefully

[Study home](../Study_Home.md) · [Maths roadmap](../topics/mathematics/README.md) · [Stars and bars](stars-and-bars.md)

**Read:** about 5 minutes. Use this pattern when an unrestricted count is easy, but several restrictions overlap.

Define each bad set precisely. Start with all objects, subtract single bad-set counts, add pair intersections, subtract triple intersections, and continue. The invariant is the signed weight of an individual object: an object in `r>0` bad sets gets weight `(1−1)^r=0`; an object in none keeps weight one.

Do not interpret an intersection of `j` selected bad sets as “exactly `j` violations.” The object may violate other conditions too. Inclusion–exclusion needs those repeated memberships to cancel.

| Canonical problem | Concrete invariant |
| --- | --- |
| [Character Encoding](../topics/mathematics/character-encoding/problem.md) | A tuple such as `(3,3,0)` receives weights `+1,−1,−1,+1` and disappears. |

In [its visual guide](../topics/mathematics/character-encoding/stars-and-bars-pie.md), equal ceilings make every subset of size `j` have the same residual count. Multiplying by `C(n,j)` groups them without enumerating all subsets. Different ceilings generally remove that symmetry.
