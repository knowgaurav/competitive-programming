---
title: Count binary strings avoiding 0100
aliases:
- Subsequence and substring avoidance
type: problem
topic: dynamic_programming
patterns:
- state_machine_dp
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/state_machine_dp
note_read_min: 3
first_learn_min: 55
recall_min: 8
solve_min: 35
estimate_basis: Compare two match invariants, trace four implementations, and diagnose bitmask and numeric hazards
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 1492f720-310f-5342-87a3-3b813130713b
---

# Count binary strings avoiding `0100`

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [State machine DP](../../../../patterns/state-machine-dp.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 8 min · first learning 55 min · timed re-solve 35 min. Core review: Pitch/Concept/Mistakes 1 min, main guide including diagrams 4 min, active recall 3 min. Reading is included; comparisons are optional.

| Visual guide | DP time / auxiliary space | Read + trace |
| --- | --- | --- |
| [rec4: substring fallback — main](substring-fallback.md) | O(n) / O(n) | 4 min |
| [rec1: subsequence recursion — optional](subsequence-recursion.md) | O(n) / O(n) | 3 min |
| [rec2: rolling subsequence — optional](rolling-subsequence.md) | O(n) / O(1) | 3 min |
| [rec3: bitmask pitfalls — optional](bitmask-pitfalls.md) | Undefined behavior; see guide | 3 min |

**Problem in plain English:** Given nonnegative `n`, count length-`n` binary strings avoiding `0100`, separately as a subsequence and as a contiguous substring. The file specifies neither input bounds nor an output modulus; its four output lines compare approaches, with a defective third implementation.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Count prefixes by the matching history that affects future choices. Subsequence progress persists across gaps; substring progress follows suffix overlap.”

### 1. Concept — what knowledge applies?

**Finite-state counting DP:** Merge prefixes with identical future legal continuations. Matching history, rather than the whole generated string, determines the state.

### 2. Framework — how do I recognize it?

- Binary choices at every position → enumeration costs O(2^n) → count transitions between small states.
- Subsequence allows gaps → retain the longest matched target prefix → four live states.
- Substring requires adjacency → retain the longest suffix matching a target prefix → mismatches can fall back.

**Company-story analogies, not interview claims:** Uber event streams, Meta moderation, Google query filters, and Amazon order logs could distinguish scattered suspicious events from consecutive signatures.

### 3. Form — which reusable solution shape?

**State machine DP:** `rec1`/`rec2` avoid subsequences; `rec3`/`rec4` avoid substrings. The guides trace their different state meanings.

1. Start with one empty prefix in state 0.
2. Subsequence: exactly one bit advances; the other stays. Reject match 4 before accepting `level==n`.
3. Substring: on bits `(0,1)`, states 0–3 transition to `(1,0)`, `(1,2)`, `(3,0)`, `(reject,2)`.
4. Sum valid completions; `rec2` simultaneously updates `a, a+b, b+c, c+d`.

Tiny trace: `01100` contains subsequence `0100`, but no substring `0100`. At `n=5`, the respective counts are **26** and **28**.

### 4. Tactics — what should I reuse elsewhere?

- Repeated pattern symbols → track matched positions, not distinct symbols.
- Substring fallback → retain useful overlap: `010` + `1` ends in `01`.
- Only adjacent DP layers needed → rolling counts remove recursion and O(n) stack use.

### 5. Mistakes & distinctions — what could go wrong?

- Empty / short input → `n=0` gives 1; `n<4` gives `2^n` in both tasks.
- **Actual `rec3` bugs:** `&& 7` yields a Boolean instead of masking; `dp[N][5]` cannot hold all eight masks. At `n=4`, it returns 14 instead of 15; at `n>=5`, column 5 is reachable and out of bounds.
- **Actual numeric limits:** `mod` is unused; signed counts can overflow. `rec2` also narrows its 64-bit sum to `int`.
- Large `n` → deep recursion risks stack exhaustion; memo rows require `n<=N`. Reset the shared cache between approaches, as the wrappers do.

**Complexity:** Valid four-state methods take O(n) transitions. `rec1`/`rec4` need O(n) stack; rolling `rec2` needs O(1) algorithmic space. This executable still allocates `5N` global integers and each wrapper clears them: actual per-wrapper cost O(N+n). No correctness bound applies to `rec3` after invalid indexing.

**Round 2 / alternative trade-offs:** For a longer target, build prefix-fallback transitions; a corrected last-bits mask grows exponentially with target length. Related: [Hard Problem](../hard-problem/problem.md) minimizes deletion cost using persistent subsequence progress.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why different states?** Gaps preserve subsequence progress; substring matching retains suffix overlap.
2. **Why no factor of two in `rec1`?** One bit advances and the other stays.
3. **Why guard the mask by length?** Leading zero padding is not three actual input bits.
</details>
