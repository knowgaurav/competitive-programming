---
title: String Compression
aliases:
- String Compression
- LeetCode 443
- In-Place Run-Length Encoding
- Read-Write Pointers
type: problem
topic: two_pointers
patterns:
- read_write_pointers
tags:
- dsa/type/problem
- dsa/topic/two_pointers
- dsa/pattern/read_write_pointers
note_read_min: 3
first_learn_min: 20
recall_min: 6
solve_min: 15
estimate_basis: In-place two-pointer run-length encoding with write-lag invariant
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: a1afd565-61d1-5a5a-84cd-cc5a102159c8
---

# String Compression

[Home](../../../Study_Home.md) · [Two Pointers](../README.md) · [Visual guide](read-write-pointers.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 20 min · timed re-solve 15 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Read-Write Pointers — main](read-write-pointers.md) | $\mathcal{O}(N)$ / $\mathcal{O}(1)$ | 4 min |

**Problem in plain English:** Compress character array `chars` in-place via run-length encoding. For each consecutive group of repeating characters, write the character followed by its count if $> 1$. Return the new length using $\mathcal{O}(1)$ auxiliary space.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “We decouple scanning from modification using fast-read (`i`) and slow-write (`res`) pointers. Because any run of length $L \ge 1$ compresses into at most $1 + \text{digits}(L) \le L$ characters, write index never overtakes read index. We scan runs, write characters and multi-digit counts, jumping in chunks in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space.”

### 1. Concept — what knowledge applies?

**In-Place Compaction & Lagging Write Invariant:** Maintaining write index $\le$ read index guarantees that unprocessed input elements are never overwritten before examination.

### 2. Framework — how do I recognize it?

- In-place $\mathcal{O}(1)$ space $\to$ separate read head scanning forward from write head committing output.
- Contiguous runs $\to$ lookahead count with outer loop advancing by chunk size.
- Non-expanding bound ($1 + \text{digits}(L) \le L$) $\to$ zero buffer stomping guarantee.

**Analogies:** 📦 **Amazon / Uber:** Compacting continuous sensor logs directly into the network buffer before flushing.

### 3. Form — which reusable solution shape?

Two-pointer read-write scan with chunk jumping.

**Key Invariant:** $res \le i$ holds at every step. Unprocessed elements at $\ge i$ remain intact.

**Steps:**
1. Initialize write index `res = 0` and read index `i = 0`.
2. While `i < N`:
   - Count matching characters: `curr_length`.
   - Write `chars[res++] = curr`.
   - If `curr_length > 1`: serialize digits of `curr_length` into `chars[res++]`.
   - Advance `i += curr_length`.
3. Return `res`.

### 4. Tactics — what should I reuse elsewhere?

- **Lagging Write Head:** Use separate read/write pointers when mutations guarantee non-expanding output.
- **Chunk Advancement:** Jump `i += curr_length` so each element is visited once in $\mathcal{O}(N)$ time.
- **ASCII Serialization:** Convert counts $\ge 10$ into character digits (`'1'`, `'2'`) in-place.

### 5. Mistakes & distinctions — what could go wrong?

- **Length for $L = 1$:** Appending `'1'` for unique characters violates specifications.
- **Multi-Digit Hazard:** Assuming count $< 10$; lengths $\ge 10$ require multiple digit slots.
- **Stomping Paranoia:** Allocating auxiliary buffers instead of proving the $res \le i$ bound.
- **Missing Boundary:** Omitting `i + curr_length < N` in the lookahead.

**Complexity:** $\mathcal{O}(N)$ time (each character read and written at most once), $\mathcal{O}(1)$ auxiliary space.

**Round 2 / curveballs:**
- **Streaming:** If characters arrive sequentially via an iterator, buffer `(prev_char, count)` and flush on transitions.
- **Decompression:** Expansion requires precomputing final size and writing backwards from right to left.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — in-place safety, time complexity, and edge cases</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why is in-place writing safe?**
   $L=1$ writes 1 char ($res \le i$). $L \ge 2$ writes $1 + \text{digits}(L) \le L$ chars. Write head $res$ never passes read head $i$.

2. **Why $\mathcal{O}(N)$ runtime?**
   The outer loop advances by `curr_length`. Each element is examined once by the lookahead.

3. **What if all characters are unique?**
   Every run has length 1. No counts are added; $res == i$, returning $N$ untouched.
</details>
