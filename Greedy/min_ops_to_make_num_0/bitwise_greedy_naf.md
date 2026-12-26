---
title: "Min Ops to Zero — Bitwise Greedy NAF"
aliases:
  - "Min Ops to Zero visual guide"
  - "NAF carry ripple visual trace"
type: approach
topic: greedy
patterns:
  - bit_manipulation_greedy
tags:
  - dsa/type/approach
  - dsa/topic/greedy
  - dsa/pattern/bit_manipulation_greedy
parent_problem: "[[Greedy/min_ops_to_make_num_0/problem]]"
approach: bitwise_greedy_naf
note_read_min: 4
estimate_basis: "3 diagrams tracing carry ripple, isolated subtract, and final clear on n=39"
---

# Min Ops to Zero — Bitwise Greedy NAF

[Home](../../Study_Home.md) · [Greedy](../../Topics/Greedy.md) · [Problem and interview Q&A](./problem.md)

[Source implementation](./solution.cpp) — entry: `Solution::minOperations`

**Read and trace:** about 4 minutes. This is the main revision path.

### Recognition

- **Concept:** Non-Adjacent Form (NAF) — greedy signed-binary representation minimizing non-zero digits.
- **Framework:** Add or subtract any $2^i$ per operation → signed binary encoding. Consecutive set bits → carry ripple collapses the cluster.
- **Form:** Right-to-left greedy: find lowest set bit, check its left neighbor. Cluster (`...11`) → add. Isolated (`...01`) → subtract.

### Visual trace

**Worked example:** $n = 39$ (`0b100111`). Watch how the algorithm handles a 3-bit cluster, then two isolated bits, finishing in 3 operations.

#### 1. Carry ripple collapses a cluster of ones

![Step 1: Adding +1 triggers a carry that wipes the 3-bit cluster 111 into a single higher bit](./assets/naf_carry_ripple.svg)

1. Lowest set bit is at position 0. Its left neighbor (bit 1) is **also set** — a cluster of three consecutive ones.
2. **Add** $2^0 = 1$: the carry ripples through `111`, clearing all three bits and producing a single `1` at bit 3.

**Invariant:** Adding at the bottom of a $k$-bit run zeroes $k$ positions and sets one higher position — net reduction of $k-1$ set bits.

#### 2. Isolated bit cleared by subtraction

![Step 2: Bit 3 is isolated (neighbor bit 4 is 0), so subtract 8 directly](./assets/naf_isolated_subtract.svg)

1. Now $n = 40$ (`101000`). Lowest set bit is at position 3. Its left neighbor (bit 4) is **clear** — isolated.
2. **Subtract** $2^3 = 8$: directly removes this bit, leaving only bit 5.

**Invariant:** When the left neighbor is 0, subtracting won't create new set bits. One operation clears exactly one bit.

#### 3. Final clear

![Step 3: Single remaining bit at position 5 is subtracted, n reaches 0 in 3 total operations](./assets/naf_final_clear.svg)

1. $n = 32$ (`100000`). Isolated bit at position 5. Subtract $32 \to 0$.
2. Total: 3 operations. The NAF of 39 is $+32 + 8 - 1$, which has exactly 3 non-zero digits.

### Tactics & mistakes

- **Two-bit test:** `(n >> right_set_bit) & 3 == 3` detects a cluster in one check. If true, add; otherwise subtract.
- **Subtract-only trap:** For $n = 7$ (`111`), subtract-only takes 3 ops ($4+2+1$). Adding $+1$ collapses to $8$, then $-8$: only 2 ops.
- **Adding to an isolated bit wastes an op:** $n = 4$ → adding gives $8$, still needs $-8$. Subtraction finishes in 1.

**Cost:** $\mathcal{O}(\log n)$ time, $\mathcal{O}(1)$ space — each iteration shifts the lowest set bit higher or removes it.

### 30-second recall

| Prompt | Short answer |
| :--- | :--- |
| When do you add vs subtract? | Add if left neighbor is set (cluster `...11`); subtract if clear (isolated `...01`). |
| Why does adding help on clusters? | Carry ripple clears $k$ bits and sets 1 higher bit — collapses $k$ subtracts into 1 add + 1 subtract. |
| What is the biggest trap? | Treating every bit independently (subtract-only = popcount) misses the cluster-collapsing optimization. |

