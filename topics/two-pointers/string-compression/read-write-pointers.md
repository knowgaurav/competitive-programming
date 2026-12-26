---
type: approach
topic: two_pointers
patterns:
- read_write_pointers
parent_problem: '[[topics/two-pointers/string-compression/problem]]'
approach: read_write_pointers
time_complexity: O(N)
space_complexity: O(1)
diagrams: 3
note_read_min: 4
title: String Compression — Read Write Pointers
---

# Read-Write Pointers — In-Place Chunk Compaction

[Home](../../../Study_Home.md) · [Two Pointers](../README.md) · [Problem and interview Q&A](problem.md) · [Source implementation](solution.cpp)

### Intuition & Mental Model

Think of in-place compression as two runners sharing a single track: an inspector (`i`) sweeps ahead to count repeating runs, while a scribe (`res`) lags behind writing compact tokens into freed slots. Because compressed runs never exceed the original group length ($1 + \text{digits}(L) \le L$), the scribe can never overwrite unread data.

---

### Step-by-Step Visual Mechanics

#### 1. The Write-Lag Safety Invariant
Reclaimed slots always stay ahead of or equal to the write pointer.

![Write-Lag Invariant](assets/read_write_diagram1_write_lag_invariant.svg)

- **Single character ($L = 1$):** Needs 1 slot; $\text{res} = i$.
- **Small run ($2 \le L \le 9$):** Uses 2 slots (`char` + `count`); leaves $L - 2$ slots free.
- **Large run ($L \ge 10$):** Uses $1 + \text{digits}(L)$ slots; leaves an idle buffer ahead.
- **Safety Invariant:** $\text{res} \le i$ holds before every write operation.

#### 2. Chunk Jumping Synchronization
We scan lookaheads and leap the outer pointer in discrete chunks rather than one index at a time.

![Two-Pointer Synchronization & Chunk Jumping](assets/read_write_diagram2_chunk_jumping.svg)

- **Lookahead:** Count run length while `chars[i + curr_length] == curr`.
- **In-Place Write:** Store `chars[res++] = curr`; append digits only if $L > 1$.
- **Chunk Leap:** Jump `i += curr_length` for a monotonic $\mathcal{O}(N)$ sweep.

#### 3. Complete Execution Trace
Step-by-step transformation of `["a", "a", "b", "c", "c", "c"]` into length 5.

![Complete Step-by-Step Execution Trace](assets/read_write_diagram3_execution_trace.svg)

- **'a' ($L=2$):** Write `'a'`, `'2'` $\to$ `res = 2`, `i = 2`.
- **'b' ($L=1$):** Write `'b'` (skip count) $\to$ `res = 3`, `i = 3`.
- **'c' ($L=3$):** Write `'c'`, `'3'` $\to$ `res = 5`, `i = 6` (EOF). Return `res = 5`.

---

### Tactics & Traps to Avoid

- **Multi-Digit Counts:** If $L \ge 10$, write each digit character individually using `to_string(L)`.
- **Skip Singletons:** Never append count `'1'` when $L = 1$.
- **Linear Sweep:** Advance `i += curr_length` per chunk so each element is touched at most twice.

---

### 30-Second Rapid Recall

| Cue | Mechanism | Safety Invariant |
| --- | --- | --- |
| In-place compaction | Fast read `i`, slow write `res` | $\text{res} \le i$ at all times |
| Consecutive run $L$ | Write char; append digits only if $L > 1$ | $1 + \text{digits}(L) \le L$ |
| Chunk traversal | Leap `i += curr_length` | $\mathcal{O}(N)$ monotonic sweep |
