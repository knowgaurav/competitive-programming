---
title: "4 Reversals"
aliases:
  - "Four Substring Reversals"
  - "Meet in the Middle String Reversals"
type: problem
topic: recursion
patterns:
  - meet_in_the_middle
  - backtracking
tags:
  - dsa/type/problem
  - dsa/topic/recursion
  - dsa/pattern/meet_in_the_middle
  - dsa/pattern/backtracking
note_read_min: 10
first_learn_min: 50
recall_min: 12
solve_min: 30
estimate_basis: "Two-sided depth-two reversal search, five visual traces, restoration invariant, origin-count bug, and ordered-map costs"
status: unassessed
last_reviewed:
next_review:
---

# 4 Reversals — Big Tech Interview Field Notes

[Study home](../../../Study_Home.md) · [Recursion roadmap](../../../Topics/Recursion.md) · [Meet-in-the-middle pattern](../../../Patterns/meet_in_the_middle.md)

**Study budget (mentor estimate):** learn 50 min · recall 12 min · timed re-solve 30 min.
**This file:** about 10 min to read, included in the learning budget.

| Implemented approach | Study guide / reading budget | Source implementation | Time / auxiliary space | Search mechanism |
| :--- | :--- | :--- | :--- | :--- |
| Bidirectional Meet-in-the-Middle (source has an origin-count bug) | [Visual walkthrough](./meet_in_the_middle.md) · 18 min; this Q&A · 10 min | [`helper` and `solve` in solution.cpp](./solution.cpp) | $\mathcal{O}(NB^2\log(U+1))$ time / $\mathcal{O}(NU+N)$ auxiliary space | Depth-two cutoff; a correct match needs both starting sides |

Here $U$ is the number of distinct map keys across both searches. For $N \ge 2$, loose worst-case bounds are $\mathcal{O}(N^5\log N)$ time and $\mathcal{O}(N^5)$ space. The source uses an ordered `map`, not a hash table, and does not prune duplicate recursion paths.

> [!WARNING] Preserved implementation has a correctness bug
> `cache[state] >= 2` counts visits, not starting sides. For any valid input with $N \ge 2$, the $N^2$ pairs of singleton reversals from `S` alone make the source print `YES`, even when transformation is impossible. For `S = "12"`, `T = "13"`, the correct answer is `NO`. See the [visual counterexample](./meet_in_the_middle.md#3-the-trap-two-visits-are-not-two-starting-sides) and the origin-aware correction below. The source file remains unchanged.

Here $N$ is the string length. Each substring reversal choice corresponds to choosing a pair $(i, j)$ with $0 \le i \le j < N$, yielding a branching factor $B = \frac{N(N+1)}{2}$. The search tree explores depth $K = 2$ forward from $S$ and depth $K = 2$ backward from $T$, collapsing an exponential $\mathcal{O}(B^4)$ search down to $2 \times \mathcal{O}(B^2)$.

Revisit after actual learning at roughly 1, 3, 7, 14, and 30 days; adjust after recall. Generating notes does not record a completed review.

> **Quick Pitch (Say this before you code)**:
> *"Searching 4 substring reversals forward from $S$ incurs an astronomical branching factor of $(N(N+1)/2)^4$. But substring reversal is a symmetric involution—reversing the same substring twice restores the exact original string. Therefore, the state-transition graph is undirected. We perform a Meet-in-the-Middle bidirectional search: generate all states reachable in 2 reversals forward from $S$, generate all states reachable in 2 reversals backward from $T$, and check if their reachable state sets intersect."*

---

## 1. Problem Summary & The "Aha!" Moment

### Problem in Plain English
You are given two strings $S$ and $T$ of equal length $N$. In a single operation, you may choose any substring $S[i \dots j]$ ($0 \le i \le j < N$) and reverse it in-place. 

Your task is to determine whether it is possible to transform string $S$ into string $T$ using **at most 4 substring reversals**. If possible, output `"YES"`; otherwise, output `"NO"`.

### The Interviewer's Trap: The Exponential Explosion ($B^4$)
Why can't you just write a standard depth-4 DFS search from $S$?
- In a string of length $N$, the number of possible substrings is $\frac{N(N+1)}{2}$.
- For $N = 10$, there are $\frac{10 \times 11}{2} = 55$ possible reversals at every step.
- An exhaustive 4-step DFS from $S$ explores:
  $$B^4 = 55^4 = 9,150,625 \text{ move sequences!}$$
- For $N = 30$, $B = 465 \implies B^4 = 465^4 \approx 4.67 \times 10^{10}$ move sequences, before reversal and lookup work. Feasibility depends on the actual constraints and runtime budget.
- A greedy choice that fixes the next character has no established guarantee of meeting the four-move budget. The exhaustive two-sided method avoids relying on that assumption.

### The Core Mental Leap
The solution hinges on two mathematical observations:

1. **Reversals are Involutions (Symmetric Bidirectional Edges)**:
   - If string $A$ transforms into string $B$ via reversing substring $[i, j]$, then reversing the exact same substring $[i, j]$ on $B$ transforms it back into $A$!
   - This means every transition edge in the state space is bidirectional: $S \xrightarrow{R} B \iff B \xrightarrow{R} S$.

2. **The "Meet-in-the-Middle" State Collapse**:
   - Instead of traversing 4 steps from $S$ toward $T$, we split the path in half:
     - Search **2 steps forward from $S$** and record all reachable intermediate strings in a set $\mathcal{F}$.
     - Search **2 steps backward from $T$** and record all reachable intermediate strings in a set $\mathcal{B}$.
   - If $\mathcal{F} \cap \mathcal{B} \neq \emptyset$, there exists an intermediate string $M$ reachable in 2 steps from $S$ and 2 steps from $T$.
   - Concatenating these two paths yields a valid transformation sequence of $2 + 2 = 4$ reversals!
   - For $N = 10$:
     $$2 \times B^2 = 2 \times 55^2 = 2 \times 3,025 = 6,050 \text{ leaf visits}$$
   - The leaf count falls from **9,150,625 to 6,050**. This is a search-tree comparison, not a measured speedup; reversal work and map lookup still cost time.

---

## 2. Big Tech Interviewer Phrasings (Illustrative Stories)

These are mock interview scenarios, not claims about company production systems or measured performance.

| Company lens | 🗣️ Interviewer Asks | 🧑‍💻 The Real-Talk Pro Answer |
| --- | --- | --- |
| Uber | “A toy route-order puzzle allows reversing any consecutive segment. Can two routes be reconciled within four moves?” | “Each reversal undoes itself. I can explore two moves from each route and match the exact intermediate order.” |
| Meta | “Our toy replica puzzle records repeated observations from two starting arrangements. Does a count of two prove agreement?” | “No. Both observations might come from the same replica. I need separate membership or origin bits.” |
| Google | “Why can the target-side search use the same reversal helper?” | “The move is its own inverse, so forward and backward neighbors are identical.” |
| Amazon | “A tray-order simulator finds a meeting arrangement. How do we produce the moves?” | “Store the endpoint pairs on each side. Append the target-side pairs in reverse order, then verify the reconstructed path.” |

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Character Frequency / Multiset Mismatch (`sort(S) != sort(T)`)**:
   - *Verbal Script*: *"Before executing any recursive branching, we should verify whether $S$ and $T$ are anagrams. Substring reversals only rearrange existing characters—they never create or destroy characters. If their frequency histograms differ, transformation is impossible. A fixed-alphabet histogram check takes $\mathcal{O}(N)$; sorting takes $\mathcal{O}(N\log N)$. The preserved source has neither guard."*

2. **Identical Initial Strings ($S == T$)**:
   - *Verbal Script*: *"If $S$ already equals $T$, 0 reversals are required. Because a reversal of length 1 (i.e. $i == j$) is an identity operation that leaves the string unchanged, we can pad 0 operations into 2 or 4 operations by performing dummy single-character reversals. The algorithm naturally handles this because $j = i$ is included in the nested loop."*

3. **Fewer Than 4 Reversals (1, 2, or 3 Reversals)**:
   - *Verbal Script*: *"The problem asks if $S$ can reach $T$ in at most 4 reversals. Since reversing any substring of length 1 is a no-op ($j = i$), any path of length 0, 1, 2, or 3 can be padded to exactly 4 reversals by repeating length-1 reversals. Thus, searching for exactly 2 steps forward and 2 steps backward completely covers all solutions of $\le 4$ operations."*

4. **Extreme Boundaries ($N = 1$ and $N = 2$)**:
   - *Verbal Script*: *"For $N = 1$, only 1 substring exists (length 1), which is a no-op; $S$ and $T$ must be identical. For $N = 2$, there are only 3 possible substrings: $[0,0]$, $[1,1]$, and $[0,1]$. Here $B = 3$, so there are nine leaf visits per side but only two distinct strings for an anagram pair."*

5. **All Identical Characters (e.g., $S = \text{"aaaa"}$, $T = \text{"aaaa"}$)**:
   - *Verbal Script*: *"When all characters are identical, every reversal yields the exact same string. The map stores just one distinct key, but the source still explores all $B^2$ paths per side. Key deduplication does not prune recursive calls, and repeated visits also expose the origin-count bug."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Question 1: *"The problem states AT MOST 4 reversals. But your helper function strictly terminates at depth $K = 2$. What if the minimal path requires only 1, 2, or 3 reversals?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"That is one of the neatest properties of substring reversals!
> - Reversing a substring of length 1 (where $i = j$) does nothing—it is an identity operation.
> - If $S$ can reach $T$ in 0 reversals ($S == T$), we can do: 2 dummy reversals from $S$ and 2 dummy reversals from $T$, meeting at $S$.
> - If $S$ can reach $T$ in 2 reversals, $S$ does 2 real reversals to reach $T$, while $T$ does 2 dummy length-1 reversals to stay at $T$. They meet at $T$!
> - If $S$ can reach $T$ in 1 reversal, $S$ does 1 real reversal + 1 dummy reversal, while $T$ does 2 dummy reversals.
> Because the helper loop includes $j = i$, dummy operations are automatically explored at every depth. Therefore, searching for exactly depth 2 from both sides fully covers all paths of length $\le 4$!"*

---

### 🗣️ Question 2: *"Why are you allowed to run the exact same `helper(T, 0)` function starting from T? Don't we have to invert the transitions when moving backward?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"In a general directed graph, backward search requires following incoming edges in reverse. But substring reversal is a self-inverse operation (an involution):
> $$\text{reverse}(\text{reverse}(S, i, j), i, j) = S$$
> Reversing indices $[i, j]$ is its own inverse! Moving backwards from $T$ using a reversal is identical to moving forward from $T$ using that same reversal. The state space is a completely undirected graph, which allows us to execute the exact same forward exploration code starting from $T$."*

---

### 🗣️ Question 3: *"Look closely at the collision loop: `if (it.second >= 2) flag = true;`. What if string $S$ reaches the same intermediate string $M$ via two distinct 2-step paths, but $T$ never reaches $M$? Doesn't your count become 2 and trigger a FALSE POSITIVE?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Yes! That is a critical flaw with using a raw increment counter in a shared `map<string, int>`.
> - If $S$ can reach string $M$ through path $A$ and also through path $B$, `cache[M]` will be incremented twice by $S$ alone!
> - If $T$ never reaches $M$, `it.second >= 2` is still true, returning `YES` when the true answer might be `NO`.
> - To make this rock-solid and production-grade, we should either:
>   1. Use two separate `unordered_set<string> from_S` and `unordered_set<string> from_T`, and check if any element in `from_S` exists in `from_T`.
>   2. Or in a single map, store a bitmask of origins: `cache[S] |= 1` during forward search, and `cache[S] |= 2` during backward search, checking for `it.second == 3` (both bits set). That completely eliminates false positives!"*

---

### 🗣️ Question 4: *"Why do you backtrack by reversing again rather than passing the string by value?"*
🧑‍💻 **The Real-Talk Pro Answer**:
> *"Passing strings by value in C++ copies the string on every recursive call and may allocate, depending on its length:
> - At branching factor $B \approx 55$, depth 2 creates $\approx 3,025$ frames.
> - Those copies add work even when short-string storage avoids heap allocation.
> - By passing `string &S` by reference and calling `reverse(S.begin() + i, S.begin() + i + len)` before and after the recursive call, each side mutates its own string buffer without a string copy per recursive call. The map still allocates nodes and copies newly inserted keys. It maintains the classic backtracking invariant: the buffer is always restored upon return."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🎯 Round 2 Escalation 1: What if the move budget becomes 6 or 8?

**🗣️ Interviewer Asks:** “Can you keep the same trick for six reversals?”

**🧑‍💻 The Real-Talk Pro Answer:** “Yes: split six moves into three from each side. For ten characters, $B = 55$, so each side generates $55^3 = 166,375$ leaves. Reversal and string-key costs still apply. For eight moves, each side needs four levels, so the cost rises quickly. Bidirectional BFS with visited frontiers may reduce duplicate work and find shortest paths, but it does not guarantee feasibility for large inputs. A* requires a proven admissible lower bound for the exact problem; a breakpoint heuristic from a distinct-item permutation problem should not be copied blindly to strings with repeated characters.”

---

### 🎯 Round 2 Escalation 2: Reconstructing the Actual Sequence of Reversals
- **Interviewer Prompt**: *"Instead of returning YES/NO, output the exact 4 pairs of $[i, j]$ reversals used to transform $S$ into $T$."*
- **Candidate Strategy**:
  > *"To reconstruct the path:
  > 1. In the forward search from $S$, store a transition map:
  >    `unordered_map<string, pair<string, pair<int, int>>> parent_S;`
  >    recording the predecessor string and the $(i, j)$ reversal applied.
  > 2. In the backward search from $T$, do the same with `parent_T`.
  > 3. Once a collision state $M$ is detected:
  >    - Trace backward from $M$ to $S$ using `parent_S` and reverse the sequence to get the first 2 operations.
  >    - Trace from $M$ to $T$ using `parent_T` to get the remaining 2 operations directly.
  >    - Concatenate both lists to print the 4 operations."*

### 🎯 Round 2 Escalation 3: Compact state storage

**🗣️ Interviewer Asks:** “Can we store less than a full string for every leaf?”

**🧑‍💻 The Real-Talk Pro Answer:** “A compact hash reduces the candidate-index payload, but a fingerprint is not exact identity. For a guaranteed-correct answer, I must verify matching strings or use an injective encoding for the allowed state universe. Double hashing lowers collision probability; it does not remove it. Computing a fresh hash still reads the string, and any verification storage counts toward memory.”

---

## 6. Alternative Solutions & Trade-off Matrix

### Production-Grade Implementation (Dual Origin Bitmask & Early Anagram Guard)

Here is the robust, production-ready version that resolves the duplicate-path false positive:

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

int N;
// Bitmask origin tracker:
// 1 = reached from forward search (S)
// 2 = reached from backward search (T)
// 3 = (1 | 2) reached from BOTH sides -> MATCH FOUND!
unordered_map<string, int> state_origin;

void dfs(string &curr, int depth, int origin_bit, bool &found) {
    if (found) return; // Early exit if match already discovered

    if (depth == 2) {
        int &mask = state_origin[curr];
        mask |= origin_bit;
        if (mask == 3) {
            found = true;
        }
        return;
    }

    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {
            reverse(curr.begin() + i, curr.begin() + j + 1);
            dfs(curr, depth + 1, origin_bit, found);
            reverse(curr.begin() + i, curr.begin() + j + 1); // Backtrack
            if (found) return;
        }
    }
}

bool can_transform(string S, string T) {
    if (S.length() != T.length()) return false;
    N = S.length();

    // Sanity check: Substring reversals preserve character frequencies
    string s_sorted = S, t_sorted = T;
    sort(s_sorted.begin(), s_sorted.end());
    sort(t_sorted.begin(), t_sorted.end());
    if (s_sorted != t_sorted) return false;

    // Reset state
    state_origin.clear();
    bool found = false;

    // Step 1: Forward search from S (origin_bit = 1)
    dfs(S, 0, 1, found);

    // Step 2: Backward search from T (origin_bit = 2)
    dfs(T, 0, 2, found);

    return found;
}
```

### Trade-Off Matrix

Let $U$ be the number of distinct stored states and $B=N(N+1)/2$.

| Approach | Time / auxiliary space | Interview trade-off |
| --- | --- | --- |
| **Preserved depth-two DFS + ordered map** | $O(NB^2\log(U+1))$ / $O(NU+N)$ | Efficient search split, but the raw count test is incorrect. |
| **Origin-aware hash map (documented correction)** | Expected $O(NB^2)$ / $O(NU+N)$ | Tracks both origins; avoids the false positive. Expected lookup performance assumes a well-behaved hash table. |
| **Depth-four DFS, without caching** | $O(NB^4)$ / $O(N)$ | Correct exhaustive search with restoration and an appropriate acceptance condition, but explores many more paths. |
| **Bidirectional BFS with visited frontiers** | Depends on unique states and generated edges; worst case remains large | Useful for shortest paths or variable budgets. Account for string storage and transition work. |
| **A* with a proven admissible heuristic** | Worst case remains exponential | A follow-up option only when the heuristic is valid for the stated inputs. |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. ⚠️ **False Positive from Shared Integer Increment**:
   - *Bug*: Using `cache[S] += 1` for both $S$ and $T$, then checking `it.second >= 2`.
   - *Explanation*: If $S$ can reach the exact same intermediate string $M$ via two distinct 2-step sequences, `cache[M]` reaches 2 even if $T$ never reaches $M$. Use separate sets or an origin bitmask (`1` vs `2`).

2. ⚠️ **Omitting Anagram / Character Histogram Sanity Check**:
   - *Bug*: Launching the full $B^2$ search when $S$ and $T$ contain completely different characters.
   - *Explanation*: Reversals preserve character counts. Checking `sort(S) == sort(T)` upfront filters impossible queries in $\mathcal{O}(N \log N)$ without searching thousands of states.

3. ⚠️ **Accidental String Copying in Recursive Signature**:
   - *Bug*: Declaring `void helper(string S, int K)` instead of `void helper(string &S, int K)`.
   - *Explanation*: Passing by value creates a string copy on every branch, with possible allocation depending on string length. Passing by reference avoids per-call string copies. Map nodes and new string keys still require storage.

4. ⚠️ **Subtle Reversal Iterator Range Bug**:
   - *Bug*: Writing `reverse(S.begin() + i, S.begin() + j)` instead of `reverse(S.begin() + i, S.begin() + j + 1)`.
   - *Explanation*: `reverse` takes a half-open range `[first, last)`. If you want to reverse including index $j$, the end iterator must be `S.begin() + j + 1` or `S.begin() + i + len`.

---

## 8. Complexity in Plain English

### 🗣️ Interviewer Asks: “Which cost belongs to this source?”

🧑‍💻 **The Real-Talk Pro Answer:**

> “The branching factor is $B=N(N+1)/2$. Each side makes $1+B+B^2$ calls and $B^2$ leaf updates. Reversing and undoing segments costs $O(NB^2)$ overall. The source uses `map<string, int>`, so a leaf update needs $O(\log(U+1))$ string comparisons in the worst case, and each comparison can cost $O(N)$. Total time is $O(NB^2\log(U+1))$. Since $U \le 2B^2$, a loose bound for $N \ge 2$ is $O(N^5\log N)$.”

### 🗣️ Interviewer Asks: “What about memory and repeated characters?”

🧑‍💻 **The Real-Talk Pro Answer:**

> “There are $U$ distinct string keys, each of length $N$, plus map nodes and counters. That takes $O(NU)$, while the working strings take $O(N)$. The helper has only three active frames because its stopping depth is fixed at two. Total auxiliary space is $O(NU+N)$, with loose bound $O(N^5)$. Duplicates reduce stored keys but do not reduce the source's recursive leaf visits.”

The hash-map correction above instead has expected $O(NB^2)$ time, assuming well-behaved hashing and accounting for reading string characters. String payload bytes alone do not measure actual map memory: allocations, string objects, tree pointers, and counters add overhead.

For the complete numerical tree and the restoration trace, use the [visual walkthrough](./meet_in_the_middle.md).
