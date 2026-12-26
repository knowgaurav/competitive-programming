---
title: Count binary strings without substring 0100
aliases:
- Binary string counting with a three-bit mask
type: problem
topic: dynamic_programming
patterns:
- state_machine_dp
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
- dsa/pattern/state_machine_dp
note_read_min: 3
first_learn_min: 40
recall_min: 7
solve_min: 25
estimate_basis: Trace the three-bit history, justify sentinel padding, and recall cache and stack limits
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 80fd4aa5-8497-545a-975a-92dc2c4afdec
---

# Count binary strings without substring `0100`

[Home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [State machine DP](../../../../patterns/state-machine-dp.md) · [Source implementation](solution.cpp)

**Budgets:** read/trace 3 min · complete revision 7 min (includes reading) · first learning 40 min · timed re-solve 25 min. Mentor estimates; no separate guides.

**Problem in plain English:** For each of `t` nonnegative lengths `N`, count binary strings containing no contiguous `0100`, modulo `1,000,000,007`. This statement is inferred from the code; original constraints are absent.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Only the previous three bits decide whether the next bit creates `0100`; I memoize valid completions by remaining length and that history.”

### 1. Concept — what knowledge applies?

Counting DP over a finite state machine: prefixes sharing the same recent history have identical legal continuations. Count their completions instead of enumerating `2^N` strings.

### 2. Framework — how do I recognize it?

- A forbidden contiguous block of length four → remember three previous bits → eight masks suffice.
- Every position offers `0` or `1` → add counts from legal choices → memoized counting.
- Multiple lengths, same forbidden block → remaining-length states are reusable across test cases.

**Company-story analogies, not company claims:** Uber trip events, Meta moderation flags, Google query signals, and Amazon order events could encode consecutive binary signatures for filtering.

### 3. Form — which reusable solution shape?

**Last-bits state machine DP.** `helper(r,s)` counts valid ways to append `r` bits to a valid prefix whose padded last three bits are `s`.

1. Start at `helper(N,7)`: `7` represents sentinel `111`.
2. When `r=0`, return 1: one completed string.
3. Appending bit `b` updates the mask to `((s<<1)|b)&7`.
4. At `s=2` (`010`), reject `b=0`; otherwise allow both bits. Sum modulo the modulus and memoize.

The sentinel cannot produce a premature `010`: after one bit its leading bits are `11`; after two, its leading bit is `1`. After three bits, all history is real.

**Trace:** `111 → 110 → 101 → 010` appends `010`; another `0` is blocked. For `N=4`, only `0100` is invalid: answer **15**.

### 4. Tactics — what should I reuse elsewhere?

- Mask with `&7` to discard older bits; retain exactly three.
- Use remaining length so cache keys do not depend on the original `N`.
- Initialize the cache once: later queries reuse suffix-completion counts.

### 5. Mistakes & distinctions — what could go wrong?

- **Edge cases to say aloud:** `N=0 → 1`; `N=1,2,3 → 2,4,8`; `N=5 → 28`.
- Starting at `000` → artificial history rejects the valid string `100`; retain the safe sentinel.
- Subsequence confusion → `01100` contains scattered `0100`, but remains valid here because adjacency matters.
- **Actual implementation limits:** memo indexing requires `N<=1,000,999`; negative lengths are unsupported. Large lengths risk stack exhaustion even within the table limit.

**Complexity:** With `M=1,001,000` allocated rows and largest query `L`, total time is O(M+8L+t), including initialization and cache reuse. Space is O(8M+L), including recursion; the global table occupies 64,064,000 bytes because `int` is macro-expanded to `long long`.

**Round 2 / alternative trade-offs:** Rolling eight-state DP removes recursion and uses O(1) space. A four-state prefix-matching automaton compresses history; compare [subsequence and substring matching](../subsequence-and-substring/problem.md).

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why block only mask 2 plus zero?** Its three bits are exactly `010`, completing `0100`.
2. **Why initialize with 7?** Padding cannot impersonate `010` before three real bits exist.
3. **Why retain memo across queries?** Remaining length and history fully determine the answer.
</details>

## Earlier attempts

- [Three bit window](approaches/three-bit-window.cpp) · 2024-06-24
  - The three-bit state avoids 0100. Counts can overflow for large lengths.
