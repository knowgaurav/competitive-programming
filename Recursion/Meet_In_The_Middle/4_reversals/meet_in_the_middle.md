---
title: "4 Reversals — meet-in-the-middle visual walkthrough"
aliases:
  - "4 Reversals — two searches and one shared string"
  - "Four Substring Reversals — visual revision"
type: approach
topic: recursion
patterns:
  - meet_in_the_middle
  - backtracking
tags:
  - dsa/type/approach
  - dsa/topic/recursion
  - dsa/pattern/meet_in_the_middle
  - dsa/pattern/backtracking
parent_problem: "[[Recursion/Meet_In_The_Middle/4_reversals/problem]]"
approach: meet_in_the_middle
note_read_min: 18
focus_recall_min: 5
estimate_basis: "Five concrete reversal diagrams, mutable-buffer restoration, origin-count bug, and ordered-map cost reasoning"
---

# 4 Reversals — two searches and one shared string

[Study home](../../../Study_Home.md) · [Recursion roadmap](../../../Topics/Recursion.md) · [Meet-in-the-middle pattern](../../../Patterns/meet_in_the_middle.md) · [Problem and interview Q&A](./problem.md)

**Read and trace:** about 18 minutes, included in the problem's learning budget. **Optional focused recall:** 5 minutes.

**Pattern:** meet in the middle + recursive backtracking. **Practice difficulty:** challenging, as a mentor estimate. **Interview practice lens:** Uber, Meta, Google, Amazon; the analogies below are illustrative, without claims about their production systems.

**Source:** [`helper(string &S, int K)` and `solve()` in solution.cpp](./solution.cpp). This is the only implemented approach. The source is preserved. The origin-bitmask example in `problem.md` is a documented correction, rather than another solution file.

**Actual source bounds:** let `B = N(N+1)/2` and `U` be the distinct keys across both searches. Time is `O(NB² log(U+1))`; auxiliary space is `O(NU + N)`. With `U ≤ 2B²`, these become `O(N⁵ log N)` time and `O(N⁵)` space for `N ≥ 2`.

> [!WARNING] Read the idea and the source behavior separately
> The two-sided search idea is correct. The source's final test, `cache[state] >= 2`, counts leaf visits without remembering which starting string produced them. For every valid input with `N ≥ 2`, repeated one-character reversals already make that test return `YES`, including impossible transformations. The third diagram shows why. This guide documents the issue without changing your solution.

## 1. The mental leap: let two searches shake hands

Let's break this down together. A reversal lets you choose two endpoints. Even a ten-character string has 55 choices for the first move, another 55 for the second, and so on. Four levels produce 9,150,625 move sequences before accounting for the work inside each reversal.

Think of two friends trying to meet on a trail. One starts at `S`; the other starts at `T`. Each walks two moves. If they reach the same exact string, the first friend's route followed by the second friend's route in reverse joins `S` to `T`.

Here is a concrete witness. The digits are characters in strings, and the small numbers above each cell are zero-based indices. Orange cells mark the next chosen segment; blue and purple distinguish the two starting sides.

![Two reversal paths from 123456 and 624153 meet at the same indexed string 324156](./assets/meet_in_the_middle_diagram1_shared_state.svg)

Follow the numbered operations:

1. From `S = "123456"`, reverse `[0,2]`: `123456 → 321456`.
2. Reverse `[2,3]`: `321456 → 324156`. This is the meeting string `M`.
3. From `T = "624153"`, reverse `[0,5]`: `624153 → 351426`.
4. Reverse `[1,4]`: `351426 → 324156`. Both sides now have the same `M`.

To travel from `S` all the way to `T`, use **①, ②, ④, ③**. The last two operations run in the opposite order: `324156 → 351426 → 624153`.

Why can we reuse those moves backward? Reversing a particular segment twice restores it. The endpoints remain valid because a reversal preserves the string's length. Nothing about this argument needs the digits to be unique; repeated characters are allowed.

**Important distinction:** the illustrated witness uses four operations, but does not claim that four is the minimum for this pair. The task asks whether a path within the budget exists.

## 2. One string buffer, many temporary arrangements

The helper receives `string &S`. Each recursive frame shares the same mutable string belonging to that search. It changes the segment, explores the child, then reverses that segment again before considering a sibling.

![A shared string changes from 1234 to 3214 to 3124, copies a leaf key into cache, and restores both parent arrangements](./assets/meet_in_the_middle_diagram2_backtracking.svg)

Walk through this selected branch slowly:

1. `helper(S, 0)` sees `1234`. Operation ① reverses `[0,2]`, making `3214`.
2. `helper(S, 1)` sees `3214`. Operation ② reverses `[1,2]`, making `3124`.
3. At `K == 2`, the helper executes `cache[S] += 1` and returns. Operation ③ in the picture represents the map copying the string key on its first insertion. It is a record of the leaf, independent of the live buffer.
4. Back in the depth-one frame, operation ④ reverses `[1,2]` again. The buffer is `3214`, exactly as it was on entry to that frame.
5. After that frame has finished all its child branches, operation ⑤ reverses `[0,2]` again. The root buffer is `1234`.

The diagram follows one child path. The actual loops explore all siblings before a frame returns. For instance, the depth-one frame will try other endpoint pairs after restoring `3214`.

**The promise on every return:** the string equals its value at that call's entry. That promise prevents one branch from contaminating another.

The half-open iterator range is also worth checking. The source computes `len = j-i+1`, so its end iterator `S.begin()+i+len` is the same as `S.begin()+j+1`. The character at index `j` participates in the reversal.

At depth two, the helper records the leaf and stops. It does not record an intermediate state at depth zero or one. The final diagram explains why this still covers shorter valid paths.

## 3. The trap: two visits are not two starting sides

Let's use `S = "12"` and `T = "13"`. The correct answer is `NO`: reversing characters cannot replace `2` with `3`.

![Two singleton-only paths from 12 increment the same cache key twice even though target 13 cannot reach that key](./assets/meet_in_the_middle_diagram3_same_origin_trap.svg)

The blue branches show two selected leaf visits from `S`:

- Reverse `[0,0]` twice: `12 → 12 → 12`.
- Reverse `[1,1]` twice: `12 → 12 → 12`.

Both increments belong to `S`. After those two illustrated visits, the raw count for `"12"` is already two, while the purple side can never contain `"12"`.

The source explores additional branches too. For this entire input, its final cache is `{"12": 5, "21": 4, "13": 5, "31": 4}`. It prints `YES` because at least one count is two or larger.

Here is the stronger observation: a length-`N` string has `N` single-character reversals. Every ordered pair of those moves leaves it unchanged. Consequently, the search from `S` alone visits `S` at least `N²` times. For `N ≥ 2`, a count-based collision is guaranteed, regardless of `T`. Even an anagram guard would leave this bug in place for unreachable anagram pairs.

**What a real handshake needs:** membership from each starting side. Two sets, or an origin bitmask, express that property. Repeated visits from `S` must remain `S`-only.

| Visits to the same string | Raw counter | Origin mask | Genuine meeting? |
| --- | --- | --- | --- |
| `S`, then `S` | `2` | `1 OR 1 = 1` | No |
| `T`, then `T` | `2` | `2 OR 2 = 2` | No |
| `S`, then `T` | `2` | `1 OR 2 = 3` | Yes |

The [interview notes](./problem.md#6-alternative-solutions--trade-off-matrix) contain the origin-bitmask correction. This table explains its requirement; your source file still uses the original counter.

For a company-style analogy, picture reconciliation work at Uber or Meta: ten observations from one replica do not establish agreement between two replicas. For Google or Amazon search exercises, picture explorers starting at opposite ends of a reversible puzzle. These are teaching scenarios, not descriptions of deployed systems.

## 4. Count paths separately from stored strings

For `S = "12"`, there are three endpoint pairs: `[0,0]`, `[1,1]`, and `[0,1]`. The first two are different legal moves with the same visible result. The third swaps the characters.

![A complete depth-two search for string 12 has three first-level paths, nine leaves, and two ordered-map keys with counts five and four](./assets/meet_in_the_middle_diagram4_paths_and_keys.svg)

Read the tree from top to bottom:

- The root is one call at `K = 0`.
- Three first moves produce `12`, `12`, and `21` at `K = 1`.
- Each child tries the same three moves, creating nine leaf visits at `K = 2`.
- Five leaves contain `12`; four contain `21`. They occupy only two map keys.

Notice what the map does and does not save. It merges identical **stored keys**. It does not stop duplicate branches from being explored: there is no visited-state guard before recursion. An all-equal string still produces every move sequence, even though its map has one key.

For a general length `N`, each side makes exactly `1 + B + B²` helper calls, including the root. Both sides together make `2(1 + B + B²)` calls and **`2B²` leaf visits**. At `N = 10`, that is 6,050 leaves, compared with 9,150,625 leaves for four levels from one side. Those are search counts, not measured runtimes or counts of distinct states.

### Why the meeting idea is correct

**If both sides reach a common state:** reverse the target-side sequence and append it to the input-side sequence. Reversals undo themselves, so the concatenation reaches `T` in at most four moves.

**If a path of at most four moves exists:** pad it with single-character moves to make four, then split after move two. The first half reaches some `M` from `S`; the last half, read backward, reaches the same `M` from `T`.

This proves the set-intersection criterion. It does not justify the source's raw frequency test.

### What the actual implementation costs

Let `U` be the number of distinct keys in the shared map across both sides; `U ≤ 2B²`.

| Work or storage | Cost in the source | Reason |
| --- | --- | --- |
| Apply and undo reversals | `O(NB²)` total | Each edge is reversed twice; a segment can have length `N` |
| Leaf map updates | `O(NB² log(U+1))` total | Ordered `map` lookup compares string keys; each comparison can inspect `N` characters |
| New map keys | `O(NU)` stored characters | First insertion copies a string; nodes and counters add `O(U)` overhead |
| Final collision scan | `O(U)` time | `auto &it` visits entries by reference |
| Live buffers and recursion | `O(N)` buffers + `O(1)` stack frames | Two strings; depth is fixed at two, with three active helper frames |

The bounds are **`O(NB² log(U+1))` time and `O(NU + N)` auxiliary space**. The loose `N ≥ 2` bounds are `O(N⁵ log N)` and `O(N⁵)`. Small inputs or repeated characters can reduce `U`, without reducing the number of generated paths in this source.

An origin-aware hash table gives expected `O(NB²)` time when hashing strings and table behavior are accounted for. That expected hash-table bound should not be assigned to the ordered-map implementation.

## 5. Shorter paths fit without changing the stopping depth

The helper stops at exactly two moves. Think of a single-character reversal as taking a step in place: it spends one operation while preserving every character.

![String 123 reaches 321 in one real reversal and one singleton reversal, while target 321 uses two singleton reversals to meet at depth two](./assets/meet_in_the_middle_diagram5_padded_path.svg)

From `S = "123"`, reverse `[0,2]` to get `321`, then reverse `[0,0]` to stay there. From `T = "321"`, reverse `[0,0]`, then `[1,1]`, staying at `321` throughout. Both searches record the same depth-two state even though only one meaningful move was needed.

This also handles zero, two, and three meaningful moves, provided strings are nonempty and singleton reversals are legal. If those operations were forbidden, exact-depth leaf sets would need a new argument or a search that stores states at every permitted depth.

### 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Two arrows into `324156` | Meet on the same arrangement | “Search two reversals from each end and intersect the exact strings.” |
| 2 | Green arrows back to `3214` and `1234` | Put the shared buffer back | “Apply, recurse, undo; every call restores its entry state.” |
| 3 | Two blue visits to `12` | Starting side matters | “Two visits from one side prove nothing. Track both origins.” |
| 4 | Nine leaves, two map keys | Paths and unique states differ | “Generation still costs `2B²` leaves; this ordered map adds string comparison and logarithmic lookup.” |
| 5 | `321` stays `321` | Legal moves can stand still | “Singleton reversals pad a shorter path to four moves.” |

## 6. Match the implementation before you explain it

The complete preserved implementation is [solution.cpp](./solution.cpp). Its entry path is `main → solve → helper`; no second implementation was added for this documentation task.

These are the exact algorithmic statements to recognize in that source:

```cpp
#include <bits/stdc++.h>
using namespace std;

// Source landmarks; see solution.cpp for the complete implementation.
// helper receives the working string by reference.
// At K == 2:
//     cache[S] += 1;
// For every inclusive [i, j]:
//     int len = j-i+1;
//     reverse(S.begin()+i, S.begin()+i+len);
//     helper(S, K+1);
//     reverse(S.begin()+i, S.begin()+i+len);
// solve calls helper(S, 0) and helper(T, 0), then checks count >= 2.
```

Before presenting it in an interview, say the gaps out loud:

- **Origin tracking is missing.** The algorithm's decision is incorrect for `N ≥ 2`; the diagram's correct handshake is the behavior to aim for.
- **There is no length or character-frequency guard.** The statement supplies equal nonempty lengths. A shorter `T` would make iterator ranges unsafe; the source does not validate that input.
- **There is no early success return.** Both complete trees are generated before the final scan. The documented corrected version has different behavior.
- **The cache is cleared after every test case.** There is no intentional cross-test sharing.
- **Passing by reference avoids per-call string copies.** New map keys still allocate and store strings; this is not a zero-allocation search.

For related practice, [Modulo Subsequence](../modulo_subsequence/problem.md) also splits a large search. Its halves combine numerical summaries, whereas this problem matches an exact full-string state. Keep that distinction in mind when deciding what to store.

For focused recall, cover the explanations and trace the five pictures. Explain why the target-side operations reverse order, why undo happens after each child, and why `N²` same-origin visits break the raw count test. Check your answer against the [interviewer Q&A](./problem.md) afterward.
