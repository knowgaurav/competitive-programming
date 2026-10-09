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
estimate_basis: "Bidirectional state-space meet-in-the-middle search, substring reversal involutions, and intermediate hash matching"
status: unassessed
last_reviewed:
next_review:
---

# 4 Reversals — Big Tech Interview Field Notes

[Study home](../../../Study_Home.md) · [Recursion roadmap](../../../Topics/Recursion.md) · [Meet-in-the-middle pattern](../../../Patterns/meet_in_the_middle.md)

**Study budget (mentor estimate):** learn 50 min · recall 12 min · timed re-solve 30 min.
**This file:** about 10 min to read, included in the learning budget.

| Implemented approach | Study guide / reading budget | Source implementation | Time / auxiliary space | Key pruning mechanism |
| :--- | :--- | :--- | :--- | :--- |
| Bidirectional Meet-in-the-Middle | Field Notes & Probing Q&A · 10 min | [`helper` in solution.cpp](./solution.cpp) | $\mathcal{O}(N^5)$ time / $\mathcal{O}(N^5)$ auxiliary space | Involution symmetry, depth-2 forward/backward cutoff, state hash collision |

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
  $$B^4 = 55^4 = 9,150,625 \text{ states!}$$
- For $N = 30$, $B = 465 \implies B^4 = 465^4 \approx 4.67 \times 10^{10}$ states, causing a massive Time Limit Exceeded (TLE) crash.
- Greedy heuristics (like matching characters from left to right) fail completely because an early reversal might scramble prefix characters to unlock a much larger beneficial permutation later.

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
     $$2 \times B^2 = 2 \times 55^2 = 2 \times 3,025 = 6,050 \text{ states}$$
   - We reduced **9.15 million operations down to 6,050 operations**—a **1,500x speedup**!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

| Company | Production Context & Engineering Scenario |
| :--- | :--- |
| 🚗 **Uber** | **Bidirectional Trajectory Reconciliation in Ride Re-routing**<br>When an active driver route diverges due to a road closure, the navigation engine computes a sequence of allowable U-turns and loop inversions to align the driver's path with an optimal pickup corridor. Searching forward from the driver's current coordinates while simultaneously searching backward from the pickup corridor meets in the middle, finding valid alignment within 4 maneuvers in microseconds. |
| 🏢 **Meta** | **Reversible Mutation Rollback & Schema Divergence Verification**<br>In a distributed configuration mesh, two replicas have drifted apart due to asynchronous schema changes involving local segment inversions. SRE tooling must verify whether Replica A can be reconciled into Replica B's configuration state within a strict budget of 4 local rollback operations without performing an expensive full database snapshot resynchronization. |
| 🔍 **Google** | **Genome Inversion Distance & Chromosome Mutation Alignment**<br>In computational genomics, a common problem is finding the minimum number of chromosomal segment inversions needed to transform one DNA sequence into another (Reversal Distance). When testing whether two mutated bacterial strains diverged within 4 generations, bidirectional meet-in-the-middle branch exploration is the gold standard for verifying genetic proximity. |
| 📦 **Amazon** | **Robotic Arm Dual-End Conveyor Package Orientation**<br>In a sortation facility, robotic arms can flip and rotate segments of a container barcode or package orientation tray. To verify whether a misaligned package sequence can be corrected to the target scanner layout within 4 kinematic flipping operations, the motion controller runs a bidirectional 2-stage state reachability check. |

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

1. **Character Frequency / Multiset Mismatch (`sort(S) != sort(T)`)**:
   - *Verbal Script*: *"Before executing any recursive branching, we should verify whether $S$ and $T$ are anagrams. Substring reversals only rearrange existing characters—they never create or destroy characters. If the character frequency histograms of $S$ and $T$ differ, transforming $S$ to $T$ is mathematically impossible. We can immediately return NO in $\mathcal{O}(N)$ time."*

2. **Identical Initial Strings ($S == T$)**:
   - *Verbal Script*: *"If $S$ already equals $T$, 0 reversals are required. Because a reversal of length 1 (i.e. $i == j$) is an identity operation that leaves the string unchanged, we can pad 0 operations into 2 or 4 operations by performing dummy single-character reversals. The algorithm naturally handles this because $j = i$ is included in the nested loop."*

3. **Fewer Than 4 Reversals (1, 2, or 3 Reversals)**:
   - *Verbal Script*: *"The problem asks if $S$ can reach $T$ in at most 4 reversals. Since reversing any substring of length 1 is a no-op ($j = i$), any path of length 0, 1, 2, or 3 can be padded to exactly 4 reversals by repeating length-1 reversals. Thus, searching for exactly 2 steps forward and 2 steps backward completely covers all solutions of $\le 4$ operations."*

4. **Extreme Boundaries ($N = 1$ and $N = 2$)**:
   - *Verbal Script*: *"For $N = 1$, only 1 substring exists (length 1), which is a no-op; $S$ and $T$ must be identical. For $N = 2$, there are only 3 possible substrings: $[0,0]$, $[1,1]$, and $[0,1]$. Here $B = 3$, so $B^2 = 9$ states, which runs instantly."*

5. **All Identical Characters (e.g., $S = \text{"aaaa"}$, $T = \text{"aaaa"}$)**:
   - *Verbal Script*: *"When all characters are identical, every reversal yields the exact same string. The search must not redundantly blow up; duplicate states simply map to the same entry in the hash set/map."*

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
> *"Passing strings by value in C++ would trigger a deep heap allocation and copy on every recursive call:
> - At branching factor $B \approx 55$, depth 2 creates $\approx 3,025$ frames.
> - Copying strings would incur thousands of heap allocations and cache misses.
> - By passing `string &S` by reference and calling `reverse(S.begin() + i, S.begin() + i + len)` before and after the recursive call, the entire search runs on a single mutable buffer with zero heap allocations. It maintains the classic backtracking invariant: the buffer is always restored upon return."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🎯 Round 2 Escalation 1: What if $K$ increases from 4 to $K = 6$ or $K = 8$?
- **Interviewer Prompt**: *"What if the interviewer changes the constraint to at most 6 reversals? Can we still use Meet-in-the-Middle with depth 3?"*
- **Candidate Strategy**:
  > *"For $K = 6$, Meet-in-the-Middle requires depth $3$ from both sides.
  > - With $N = 10$, $B = 55 \implies B^3 = 55^3 = 166,375$ states per side, which is still manageable ($~3.3 \times 10^5$ operations total).
  > - But for $N = 30$, $B = 465 \implies B^3 \approx 10^8$ states, which exceeds memory limits.
  > - In that scenario, we would switch to **Bidirectional BFS with Frontier Sets** (expanding only the smaller frontier level-by-level) or an **A\* Heuristic Search** using a breakpoint distance heuristic:
  >   - A reversal can eliminate at most 2 character-adjacency breakpoints between $S$ and $T$.
  >   - If $S$ and $T$ differ by $D$ breakpoints, the minimum number of reversals needed is at least $\lceil D / 2 \rceil$. This admissible heuristic prunes massive portions of the search tree."*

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

### 🎯 Round 2 Escalation 3: Memory Optimization & Large $N$ (Rolling Hashes)
- **Interviewer Prompt**: *"If $N$ is 100, storing strings in a `std::map<string, int>` consumes excessive memory. How do you optimize memory to $\mathcal{O}(1)$ per state?"*
- **Candidate Strategy**:
  > *"Instead of storing full `string` objects:
  > - We can compute a 64-bit polynomial rolling hash (`uint64_t`) for each intermediate string state.
  > - Storing `uint64_t` in an `unordered_set<uint64_t>` reduces each state down to 8 bytes, eliminating string allocations entirely.
  > - To guard against hash collisions in critical systems, we can either use double hashing with two independent 64-bit primes or store a small verification pool."*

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

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Meet-in-the-Middle (Implemented)** | $\mathcal{O}(N \cdot B^2) \approx \mathcal{O}(N^5)$ | $\mathcal{O}(N \cdot B^2) \approx \mathcal{O}(N^5)$ | Medium | **Optimal choice**. Halves the exponent from 4 to 2, transforming an impossible search into instant execution. |
| **Bidirectional BFS with Frontier Sets** | $\mathcal{O}(N \cdot B^2)$ | $\mathcal{O}(N \cdot B^2)$ | High | Best when $K$ is unknown or variable, expanding alternating levels. |
| **Unidirectional BFS / DFS (Naive 4 Steps)** | $\mathcal{O}(N \cdot B^4) \approx \mathcal{O}(N^9)$ | $\mathcal{O}(N \cdot B^4)$ or $\mathcal{O}(N)$ stack | Low | **Fails with TLE**. Mention first to demonstrate understanding of the branching factor, then pivot immediately. |
| **A\* Search with Breakpoint Heuristic** | $\mathcal{O}(B^d)$ where $d \ll K$ on average | $\mathcal{O}(\text{open list states})$ | Very High | Excellent discussion topic for Senior/Staff rounds when $K \ge 8$. |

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
   - *Explanation*: Passing by value creates a full string copy on every branch ($B^2$ allocations). Passing by reference with in-place backtracking eliminates allocation overhead entirely.

4. ⚠️ **Subtle Reversal Iterator Range Bug**:
   - *Bug*: Writing `reverse(S.begin() + i, S.begin() + j)` instead of `reverse(S.begin() + i, S.begin() + j + 1)`.
   - *Explanation*: `std::reverse` takes a half-open range `[first, last)`. If you want to reverse including index $j$, the end iterator must be `S.begin() + j + 1` or `S.begin() + i + len`.

---

## 8. Complexity in Plain English

### Time Complexity: $\mathcal{O}(N^5)$ Operations
- Let $N$ be the string length.
- The branching factor at each step is $B = \frac{N(N+1)}{2} = \mathcal{O}(N^2)$ possible substrings to reverse.
- We perform a 2-step search forward from $S$ and a 2-step search backward from $T$:
  $$\text{States visited} = 2 \times B^2 = 2 \times \left(\frac{N(N+1)}{2}\right)^2 = \mathcal{O}(N^4)$$
- At each node, reversing a substring takes $\mathcal{O}(N)$ character swaps, and inserting into the hash table takes $\mathcal{O}(N)$ character comparisons.
- Total Time Complexity:
  $$\mathcal{O}(N \cdot N^4) = \mathcal{O}(N^5)$$
- Contrast this with the naive 4-step search which requires $\mathcal{O}(N \cdot B^4) = \mathcal{O}(N^9)$ operations! For $N = 10$, $N^5 = 100,000$ operations versus $N^9 = 1,000,000,000$ operations.

### Space Complexity: $\mathcal{O}(N^5)$ Auxiliary Memory
- **Intermediate States Cache**:
  - The cache stores at most $B^2 = \mathcal{O}(N^4)$ unique string keys.
  - Each key is a string of length $N$, requiring $\mathcal{O}(N)$ bytes.
  - Total cache memory: $\mathcal{O}(N^5)$ bytes. For $N = 10$, $3,025 \text{ states} \times 10 \text{ bytes} \approx 30 \text{ KB RAM}$ (negligible).
- **Call Stack Memory**:
  - The maximum recursive depth is $K = 2$.
  - Stack frame memory is $\mathcal{O}(1)$ additional pointers, well within $\mathcal{O}(N)$.
