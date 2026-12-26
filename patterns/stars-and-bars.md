---
title: "Stars and bars — counting nonnegative allocations"
aliases:
  - "Stars and bars pattern"
type: pattern
topic: maths
patterns:
  - stars_and_bars
tags:
  - dsa/type/pattern
  - dsa/topic/maths
  - dsa/pattern/stars_and_bars
note_read_min: 5
estimate_basis: "Recover the divider correspondence and distinguish nonnegative values from positive values"
---

# Stars and bars — count divider positions

[Study home](../Study_Home.md) · [Maths roadmap](../topics/mathematics/README.md) · [Inclusion–exclusion](inclusion-exclusion.md)

**Read:** about 5 minutes. Use this pattern to count allocations of identical units across distinct, labeled positions when the total is fixed.

For `x₁+…+xₙ=k` with nonnegative values, arrange `k` unit tokens and `n−1` dividers. Adjacent dividers and dividers at either end represent zero-valued positions. The invariant is a reversible correspondence between an ordered assignment and its divider arrangement. The count is `C(k+n−1,n−1)`.

If every position must be positive, first reserve one unit per position. If positions have lower bounds, subtract those bounds and reduce the target. Upper bounds need another mechanism: overlapping violations cannot be removed independently.

| Actual example | What changes |
| --- | --- |
| [Stars and Bars prerequisite](../topics/mathematics/basics/stars-and-bars/problem.md) | Build the unrestricted allocation correspondence. |
| [Character Encoding](../topics/mathematics/character-encoding/problem.md) | Add a uniform ceiling and cancel its violations through inclusion–exclusion. |

Trace the adjacent bars in [Character Encoding's visual guide](../topics/mathematics/character-encoding/stars-and-bars-pie.md) before memorizing the combination. The positions remain distinguishable even though the unit tokens are identical.
