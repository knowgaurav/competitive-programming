---
title: "Meet in the Middle — exponential state space reduction"
aliases:
  - "Meet in the middle pattern"
  - "Bidirectional search"
type: pattern
topic: recursion
patterns:
  - meet_in_the_middle
tags:
  - dsa/type/pattern
  - dsa/topic/recursion
  - dsa/pattern/meet_in_the_middle
note_read_min: 5
estimate_basis: "Bidirectional search, state-space halving, involution symmetry, and hash-based intersection"
---

# Meet in the Middle — exponential state space reduction

[Study home](../Study_Home.md) · [Recursion roadmap](../topics/recursion/README.md)

**Read:** about 5 minutes. Use Meet in the Middle when the total search space $B^D$ is too large to explore exhaustively from the start to the target, but the transition steps can be split into two symmetrical halves of depth $D/2$.

### The Core Invariant
1. **Symmetric or Invertible Operations**: Forward transitions from start $S$ and backward transitions from target $T$ must share a common state representation. When operations are self-inverses (involutions, such as substring reversals or bitwise XOR), backward search uses the exact same operation.
2. **Intermediate State Caching**: All states reachable at depth $\lfloor D/2 \rfloor$ from $S$ are generated and indexed in a lookup table (hash set or sorted array).
3. **Collision Detection**: States reachable at depth $\lceil D/2 \rceil$ from $T$ are matched against the precomputed table to detect an intersection.

### Why Meet in the Middle Collapses Exponents
Searching $D = 4$ steps with branching factor $B \approx 50$ requires $B^4 \approx 6.25 \times 10^6$ operations. Splitting into two searches of depth 2 requires only $2 \times B^2 \approx 2 \times 2,500 = 5,000$ operations—reducing execution time by orders of magnitude:

| Actual example | What to revisit |
| :--- | :--- |
| [4 Reversals](../topics/recursion/meet-in-the-middle/4-reversals/problem.md) | Bidirectional depth-2 search on string reversals, involution symmetry, and origin collision detection. |
| [Modulo Subsequence](../topics/recursion/meet-in-the-middle/modulo-subsequence/problem.md) | Subsequence halving ($2^{N/2}$ generation), modulo boundary partitioning ($x + y < M$ vs $x + y \ge M$), and binary search partner matching. |
