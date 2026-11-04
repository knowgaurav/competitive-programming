---
title: "Sum of Matrix After Queries — Reverse Offline Processing"
aliases:
  - "Sum of Matrix After Queries Visual Guide"
  - "Reverse Query Timeline Walkthrough"
type: approach
topic: prefix_sum
patterns:
  - reverse_offline_queries
parent_problem: "[[Prefix_Sum/sum_of_matrix_after_queries/problem]]"
approach: reverse_offline_queries
tags:
  - dsa/type/approach
  - dsa/topic/prefix_sum
  - dsa/pattern/reverse_offline_queries
note_read_min: 4
estimate_basis: "Trace 3 Excalidraw diagrams for timeline reversal, orthogonal cuts, and 4-step execution trace on 3x3 grid"
---

# Sum of Matrix After Queries — Reverse Offline Processing

[Home](../../Study_Home.md) · [Prefix Sum](../../Topics/Prefix_Sum.md) · [Problem and interview Q&A](./problem.md) · [Source implementation](./solution.cpp)

**Read and trace:** 4 minutes. Main revision path.

### Recognition

- **Concept:** Time-reversed simulation — the latest overwrite fixes final cell values.
- **Framework:** Sequential full-line updates $\to$ reverse the timeline to turn $\mathcal{O}(n)$ line-writes into $\mathcal{O}(1)$ checks.
- **Form:** Reverse query sweep tracking seen rows/cols with perpendicular subtraction.

### Visual trace

**Worked example:** $n = 3$, queries $Q_0=[0,0,1], Q_1=[1,0,2], Q_2=[0,0,3], Q_3=[1,1,4]$.

#### 1. Forward Overwrites vs. Reverse Locks

![Timeline Direction: Forward Overwrites vs. Reverse Locks](./assets/reverse_offline_diagram1_forward_vs_reverse.svg)

*Forward simulation rewrites history; reverse scan freezes final states immediately.*

1. **Forward:** $Q_0$ writes three 1s, which are wiped by $Q_2$ ($\mathcal{O}(q \cdot n)$ churn $\to$ TLE).
2. **Reverse:** $Q_3$ and $Q_2$ lock first; $Q_0$ is an already-seen dead write skipped in $\mathcal{O}(1)$.

*Invariant:* The chronological tail is final; the first write seen in reverse is permanent.

#### 2. Orthogonal Intersection: $(n - \text{seen}_\perp)$

![Orthogonal Intersection Subtraction](./assets/reverse_offline_diagram2_orthogonal_subtraction.svg)

*Finalized cross-lines permanently cover one cell on each new perpendicular line.*

1. **Row with locked col:** Row 0 has 3 cells; Col 1 was locked at 4, leaving $3 - 1 = 2$ active cells ($2 \times 3 = +6$).
2. **Col with locked row:** Col 0 has 3 cells; Row 0 was locked at 3, leaving $3 - 1 = 2$ active cells ($2 \times 2 = +4$).

*Invariant:* Cross-cuts resolve via counter subtraction without allocating a 2D matrix.

#### 3. Complete 4-Step Reverse Execution Trace

![Complete 4-Step Reverse Execution Trace](./assets/reverse_offline_diagram3_execution_trace.svg)

*Accumulating the final answer in 4 constant-time steps.*

1. **Step 1 ($i=3$, Col 1):** $(3 - 0) \times 4 = +12 \to \text{res} = 12$; `seen_cols[1] = true`.
2. **Step 2 ($i=2$, Row 0):** $(3 - 1) \times 3 = +6 \to \text{res} = 18$; `seen_rows[0] = true`.
3. **Step 3 ($i=1$, Col 0):** $(3 - 1) \times 2 = +4 \to \text{res} = 22$; `seen_cols[0] = true`.
4. **Step 4 ($i=0$, Row 0):** `seen_rows[0]` is true $\to$ dead write skipped ($+0$). Result = 22.

*Invariant:* Each query takes $\mathcal{O}(1)$ time, visiting each surviving line once.

### Tactics & mistakes

- **Dead-Write Guard:** Skip with `if (seen[idx]) continue` to avoid re-adding superseded writes.
- **Orthogonal Subtraction:** Multiply by $(n - \text{prev\_other\_count})$ to bypass 2D allocation.
- **64-bit Sum:** Accumulate into `long long` to prevent overflow up to $10^{13}$.

**Cost:** $\mathcal{O}(q)$ time, $\mathcal{O}(n)$ auxiliary space.

### 30-second recall

| Prompt | Short answer |
| :--- | :--- |
| **Why reverse traversal?** | Latest writes are final; earlier overwrites are skipped in $\mathcal{O}(1)$. |
| **Why subtract perpendicular count?** | Cross-lines seen earlier in reverse already claimed their intersection cell. |
| **When to stop early?** | When `prev_rows == n` and `prev_cols == n`, all cells are finalized. |
