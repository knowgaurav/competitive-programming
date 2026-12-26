---
type: support
title: Minimum Swap Palindrome — Discussion
parent_problem: '[[practice-sets/standard/set-04/minimum-swap-palindrome/problem]]'
topic: greedy
---

# Minimum Adjacent Swaps to Make a String a Palindrome

[Minimum Swap Palindrome](problem.md) · [Study home](../../../../Study_Home.md)

| | |
|---|---|
| **Source** | Unknown (classic problem; appears as GfG "Minimum number of adjacent swaps for palindrome" and Codeforces 8B-style "mamad") |
| **Difficulty** | Unknown (commonly rated Medium) |
| **Pattern** | Greedy exchange argument + two pointers (optionally Fenwick tree for large $n$) |
| **Time** | $O(n^2)$ per test with the in-place version; $O(n \log n)$ with a Fenwick tree |
| **Space** | $O(1)$ extra for the in-place version; $O(n)$ with a Fenwick tree |
| **Discussion status** | Complete — approach derived by hints, user's code debugged and corrected |

---

## Problem Restatement

You are given a string $s$ made only of lowercase letters `a`–`z`.

- **Allowed operation:** swap two **adjacent** characters, `swap(s[i], s[i+1])`. Each such swap costs $1$.
- **Goal:** make $s$ a palindrome (it reads identically forwards and backwards).
- **Output:** the minimum total number of adjacent swaps needed, or $-1$ if no sequence of swaps can ever produce a palindrome.

The critical consequence of "adjacent only" is that cost is a **distance**, not a **count of moved items**. Moving one character from index $i$ to index $j$ costs exactly $|i - j|$ swaps, because it must step through every position in between. This is a very different problem from "any two positions may be swapped", where the answer would instead be driven by cycle decomposition.

A second consequence: adjacent swaps can reach **any** permutation of $s$. They never create or destroy letters. So feasibility depends purely on the multiset of letters, never on their starting order.

---

## Constraints and Expected Complexity

Constraints used in this discussion:

$$
1 \le T \le 100, \qquad 1 \le |s| \le 1000
$$

Reading the constraints as a clue:

- $|s| \le 1000$ means $n^2 = 10^6$ per test case. With $T \le 100$ that is on the order of $10^8$ elementary character comparisons and swaps in the absolute worst case, and far less in practice. Character-level work is cheap, so a straightforward $O(n^2)$ per test solution is intended and passes.
- $O(n^3)$ would be $10^9$ per test, which is hopeless.
- If the limit were raised to $|s| \le 10^5$, the $O(n^2)$ scan-and-shift would be $10^{10}$ and would need to be replaced by the $O(n \log n)$ Fenwick-tree variant described later.

An important distinction: constraints do **not** derive the algorithm. They only tell us whether a candidate complexity is practical enough to be worth pursuing.

---

## Brute Force

The naive idea is to enumerate every arrangement of the letters that forms a palindrome, and for each one compute the minimum adjacent swaps needed to transform $s$ into it (which equals the number of inversions between the two orderings). Take the minimum over all candidate palindromes.

Why this wastes work:

- The number of distinct palindromic arrangements is factorial in the letter counts. For a string of $1000$ characters this is astronomically large.
- The enumeration ignores a strong structural fact: the choice of the outermost pair is forced to be optimal by a local rule, so there is nothing to search over.

The optimal method removes the entire search by proving that a single greedy choice at each step is always safe.

---

## Key Observation

There are two independent facts.

### Fact 1 — Feasibility

Since adjacent swaps can produce any permutation, $s$ can be rearranged into a palindrome **if and only if** its letter multiset admits a palindromic arrangement. In a palindrome, every character at position $i$ is mirrored at position $n-1-i$, so characters come in pairs, with at most one leftover character allowed to sit exactly in the centre.

Therefore:

$$
\text{feasible} \iff \#\{\,c : \operatorname{freq}(c) \bmod 2 = 1\,\} \le 1
$$

Otherwise the answer is $-1$. Note that when $n$ is even the sum of frequencies is even, so the count of odd-frequency letters is automatically even; the condition then collapses to "zero odd-frequency letters". When $n$ is odd, exactly one letter has odd frequency. The single check `odd_count <= 1` correctly covers both cases.

### Fact 2 — The greedy pairing rule

Fix the left pointer at index `low` and the right pointer at index `high`. Whatever letter ends up at `low` must have a twin at `high`. Since we never want to disturb `low`, we choose which occurrence of `s[low]` to drag to `high`.

**The correct choice is the rightmost occurrence of that letter within the current window.**

Concrete check with `s = "aabba"`, where `s[0] = 'a'` and the `a`s live at indices $0$, $1$, and $4$:

| candidate occurrence | target index | swaps to move it there |
|---|---|---|
| index $4$ | $4$ | $0$ |
| index $1$ | $4$ | $3$ |

The rightmost occurrence is already closest to the destination, so it is cheapest. Any other occurrence lies strictly further left, and moving it costs strictly more while providing no compensating benefit — this is made precise in the correctness section.

### Fact 3 — The odd character has no partner

If `s[low]` is the unique odd-frequency letter and no other copy remains in the window, it cannot be paired at all; it belongs in the exact centre. The cheapest repair is a **single swap with its right neighbour** (cost $1$), after which `low` is re-examined without advancing. The odd letter drifts one position toward the centre each time this fires.

---

## Algorithm

In-place $O(n^2)$ version, matching the given constraints:

1. Count the frequency of each of the $26$ letters. If more than one frequency is odd, print $-1$ and stop.
2. Set `low = 0` and `cost = 0`.
3. While `low < n/2`:
   1. Set `high = n - low - 1`.
   2. Scan `temp` from `high` downward while `temp > low` and `s[temp] != s[low]`.
   3. **If `temp == low`** (no partner found): this is the odd centre character. Do `swap(s[low], s[low+1])`, add $1$ to `cost`, and `continue` **without advancing `low`**.
   4. **Otherwise** a partner sits at `temp`. Bubble it rightward one position at a time until it reaches `high`, add `high - temp` to `cost`, and advance `low` by $1$.
4. Print `cost`.

The scan lower bound must be `low`, not `n/2`. The partner may legitimately live anywhere in the half-open range $(\text{low}, \text{high}]$, including positions left of the midpoint.

---

## Correctness Intuition

Two claims must hold.

### Claim A — Choosing the rightmost occurrence is optimal

Let `c = s[low]` and suppose two occurrences of `c` sit at indices $p < q$ inside the window, with $q$ being the rightmost. Suppose an optimal solution instead sends the copy at $p$ to `high`.

The copy at $q$ lies strictly between $p$ and `high`. As the copy at $p$ travels rightward past position $q$, it must swap with the copy at $q$. But those two characters are **identical**, so exchanging them changes nothing about the resulting string. We may therefore relabel them: treat the character that continues to `high` as "the one originally at $q$", and the character that stops at position $q$'s vacated slot as "the one originally at $p$". The total swap count is unchanged, and now the solution is one that sent the rightmost copy. Hence no solution that uses a non-rightmost copy is ever strictly better.

The cost itself is exactly the number of characters strictly between $q$ and `high`, inclusive of `high`, which is $\text{high} - q$ in the in-place formulation, because the travelling character must step over each of them once.

### Claim B — Matched characters can be permanently discarded

Once positions `low` and `high` are fixed to the same letter, they occupy the two outermost slots of the palindrome. Every remaining character must end up strictly inside them. No adjacent swap sequence that keeps the outer pair fixed will ever move an inner character across them, so the inner characters form an independent subproblem of exactly the same type on a shorter string. There is no cross-interaction to reconsider, so the greedy commits safely and recurses.

### Claim C — The algorithm terminates

Each iteration either advances `low` (at most $n/2$ times) or moves the unique odd letter one position to the right (at most $n$ times, since it can never move left). The total iteration count is therefore $O(n)$.

---

## Dry Run

### Example 1 — `s = "mamad"`, answer `3`

Frequencies: `m`:2, `a`:2, `d`:1 → one odd letter → feasible. $n = 5$, so the loop runs while `low < 2`.

| iteration | `low` | `high` | string before | `s[low]` | `temp` found | action | cost added | string after | running cost |
|---|---|---|---|---|---|---|---|---|---|
| 1 | 0 | 4 | `m a m a d` | `m` | 2 | bubble index $2 \to 4$ | $4-2 = 2$ | `m a a d m` | 2 |
| 2 | 1 | 3 | `m a a d m` | `a` | 2 | bubble index $2 \to 3$ | $3-2 = 1$ | `m a d a m` | 3 |
| — | 2 | — | `m a d a m` | — | — | `low == n/2`, stop | — | — | **3** |

Result `madam`, cost $3$.

The bubbling in iteration 1, shown step by step: `m a m a d` → swap $(2,3)$ → `m a a m d` → swap $(3,4)$ → `m a a d m`. Notice the characters `a` and `d` between the source and destination each shifted **left by one**. That shift is exactly what a single long-range `swap` would fail to reproduce.

### Example 2 — `s = "bacca"`, answer `2` (the unmatched branch fires twice)

Frequencies: `b`:1, `a`:2, `c`:2 → feasible. $n = 5$, loop while `low < 2`.

| iteration | `low` | `high` | string before | `s[low]` | scan result | action | cost added | string after | running cost |
|---|---|---|---|---|---|---|---|---|---|
| 1 | 0 | 4 | `b a c c a` | `b` | `temp` falls to $0$ — no other `b` | unmatched → swap $(0,1)$, do **not** advance `low` | 1 | `a b c c a` | 1 |
| 2 | 0 | 4 | `a b c c a` | `a` | $4$ | already in place, bubble is empty | 0 | `a b c c a` | 1 |
| 3 | 1 | 3 | `a b c c a` | `b` | `temp` falls to $1$ — no other `b` | unmatched → swap $(1,2)$, do **not** advance `low` | 1 | `a c b c a` | 2 |
| 4 | 1 | 3 | `a c b c a` | `c` | $3$ | already in place | 0 | `a c b c a` | 2 |
| — | 2 | — | `a c b c a` | — | — | stop | — | — | **2** |

This example is the counterexample to the intuition that the unmatched branch can fire only once. After the first swap, the odd letter `b` sits at index $1$; iteration 2 consumes index $0$; then `low` advances onto index $1$, which holds `b` again — still partnerless.

### Example 3 — `s = "aabb"`, answer `2`

$n = 4$, `n/2 = 2`. `s[0] = 'a'`; the partner is at index $1$, which is **left of the midpoint**.

| iteration | `low` | `high` | string before | `temp` | action | cost added | string after |
|---|---|---|---|---|---|---|---|
| 1 | 0 | 3 | `a a b b` | 1 | bubble index $1 \to 3$: `a b a b` → `a b b a` | $3-1 = 2$ | `a b b a` |
| 2 | 1 | 2 | `a b b a` | 2 | already in place | 0 | `a b b a` |

Total $2$. This is precisely the input that exposes the `temp >= N/2` bug described under Common Mistakes.

---

## Complexity

Derivation factor by factor, for one test case:

- **Outer loop iterations:** at most $n/2$ successful pairings plus at most $n$ unmatched nudges $\Rightarrow O(n)$ iterations.
- **Work per iteration:** the inner scan walks from `high` down to at worst `low`, costing $O(n)$. The bubbling costs `high - temp`, also $O(n)$.
- **Per test case:** $O(n) \times O(n) = O(n^2)$.

Summed across test cases with $T \le 100$ and $n_i \le 1000$:

$$
\sum_{i=1}^{T} O(n_i^2) \le 100 \times 10^6 = 10^8
$$

That is the pessimistic bound. Two refinements make the practical figure much smaller: the scan length is `high - low`, which shrinks as the pointers converge (averaging roughly $n/2$), and the total bubbling work equals the final answer, which is bounded by the maximum inversion count $\approx n^2/4$. The operations are single-character comparisons and swaps, so this comfortably fits a typical $1$–$2$ second limit.

**Space:** $O(1)$ auxiliary — a $26$-element frequency array plus a few scalars. The string is modified in place.

### Scaling to $n \le 10^5$

The $O(n^2)$ approach breaks at $10^{10}$ operations. The replacement:

1. Precompute, for every letter, the sorted list of indices where it occurs. This turns "find the rightmost occurrence of `c` at index $\le r$" into a binary search or a `deque` pop, rather than a linear scan.
2. Maintain a Fenwick tree (binary indexed tree) over $[0, n)$ initialised to all ones, marking which original indices are still alive. Matching a character does `update(i, -1)`.
3. The cost to drag the character at original index $j$ to the right end is `query(j+1, r)` — the number of **alive** characters strictly to its right — which is the compressed distance after all earlier deletions.

Total: $O(n \log n)$ time, $O(n)$ space.

---

## Integer Overflow

The answer is bounded by the maximum possible number of inversions, which is

$$
\binom{n}{2} = \frac{n(n-1)}{2} \le \frac{1000 \times 999}{2} = 499500
$$

so a $32$-bit `int` is sufficient here. The competitive template used in this discussion applies `#define int long long`, which makes `cost` a `long long` automatically — harmless and safe. If the constraint grew to $n \le 10^5$, the answer could reach roughly $5 \times 10^9$, which **overflows** a $32$-bit `int`, so `long long` becomes mandatory at that scale.

---

## C++14 Implementation

This is the **user's approach, corrected**. Two defects from the original submission were fixed: the inner-scan lower bound, and replacing the single long-range `swap` with genuine adjacent bubbling.

```cpp
#include <bits/stdc++.h>
using namespace std;

bool can_be_made_palindrome(const string &S) {
    vector<int> freq(26, 0);
    for (size_t i = 0; i < S.size(); i++) {
        freq[S[i] - 'a']++;
    }

    int odd_count = 0;
    for (int i = 0; i < 26; i++) {
        if (freq[i] % 2) {
            odd_count++;
        }
    }

    return odd_count <= 1;
}

void solve() {
    string S;
    cin >> S;

    if (!can_be_made_palindrome(S)) {
        cout << -1 << '\n';
        return;
    }

    long long N = (long long)S.size();
    long long low = 0;
    long long cost = 0;

    while (low < N / 2) {
        long long high = N - low - 1;
        long long temp = high;

        while (temp > low && S[temp] != S[low]) {
            temp--;
        }

        if (temp == low) {
            // S[low] is the unique odd-frequency letter: nudge it one step toward the centre
            swap(S[low], S[low + 1]);
            cost += 1;
            continue;   // deliberately do NOT advance low
        }

        for (long long i = temp; i < high; i++) {   // adjacent walk, so inner chars shift left by one
            swap(S[i], S[i + 1]);
        }
        cost += (high - temp);
        low++;
    }

    cout << cost << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

Compiles under `-std=c++14`. No C++17 or later features are used.

---

## Edge Cases

| input | reasoning | output |
|---|---|---|
| `"a"` | $n = 1$; `n/2 == 0`, so the loop never runs | `0` |
| `"aa"` | already a palindrome; iteration 1 finds `temp == high` | `0` |
| `"ab"` | two letters with odd frequency | `-1` |
| `"abc"` | three letters with odd frequency | `-1` |
| `"aaaa"` | all identical; every match is already in place | `0` |
| `"racecar"` | already a palindrome with an odd centre; every scan finds `temp == high` | `0` |
| `"aabb"` | partner lies left of the midpoint — breaks the `N/2` scan bound | `2` |
| `"bacca"` | unmatched branch fires twice | `2` |
| `"mamad"` | standard case with a genuine odd centre | `3` |

An empty string is excluded by the constraint $|s| \ge 1$, but the code would return `0` anyway.

---

## Common Mistakes

1. **Bounding the inner scan by `N/2` instead of by `low`.** The partner of `s[low]` may sit anywhere in $(\text{low}, \text{high}]$, including left of the midpoint. Restricting to $[\,N/2,\ \text{high}\,]$ hides valid partners, wrongly triggers the "odd centre" branch, and on `"aabb"` swaps two identical `a`s — producing an unchanged string with `low` unchanged, hence an **infinite loop** and a TLE verdict.
2. **Using `swap(S[high], S[temp])` while charging `high - temp`.** The charge is right but the state transition is wrong: adjacent bubbling shifts every character in $[\text{temp}+1,\ \text{high}]$ left by one, whereas a single `swap` leaves them in place. On `a b c d` with `temp = 1`, `high = 3`, bubbling gives `a c d b` but the single swap gives `a d c b`. Subsequent iterations then read a string that was never paid for, producing wrong answers.
3. **Advancing `low` in the unmatched branch.** The odd letter is not paired by that swap; the same index must be re-examined. Advancing skips a character and corrupts the pairing.
4. **Assuming the unmatched branch fires at most once.** It can fire repeatedly (see `"bacca"`). It must be handled by the ordinary loop body, not as a one-shot special case.
5. **Pairing the leftmost matching occurrence.** Cheaper-looking on the surface but strictly worse; only the rightmost occurrence minimises travel distance.
6. **Skipping the feasibility check.** Without the odd-frequency test, an infeasible string sends the loop into the unmatched branch forever.
7. **Using static prefix sums for the Fenwick variant.** Characters are deleted as they are matched, so a fixed prefix-sum array becomes stale; the structure must support point updates.

---

## Doubts Raised and Their Answers

### 1. When the outermost pair is chosen, which occurrence of the letter should be dragged to the end?

**Answer: the rightmost occurrence of that letter within the current window.**

With `s = "aabba"` and `s[0] = 'a'`, the `a`s are at indices $0$, $1$, $4$. Sending the copy at index $4$ to index $4$ costs $0$ swaps; sending the copy at index $1$ to index $4$ costs $3$. The rightmost copy is by definition the closest to the destination.

The general justification is an exchange argument: if an optimal solution moved a non-rightmost copy at index $p$ to `high`, that copy must pass over the rightmost copy at index $q > p$. Because the two characters are identical, swapping them changes nothing observable, so the labels can be exchanged without altering the swap count. The resulting solution is one that used the rightmost copy and costs the same. Hence the rightmost choice is never worse.

### 2. Can the "no partner found" situation occur more than once during the run?

**Answer: yes, it can occur many times.** This corrects the intuition that at most one letter has odd frequency, therefore the branch fires at most once.

The global parity fact is correct — at most one letter may have odd frequency, or the answer is $-1$. But that says nothing about how many *iterations* encounter a partnerless left character.

Mechanism: when the branch fires at index `low`, the odd letter is swapped to index `low + 1`. The next iteration matches and consumes index `low`, then advances `low` to `low + 1` — which now holds the odd letter again, still with no partner. The branch fires again.

Counterexample `s = "bacca"` (frequencies `b`:1, `a`:2, `c`:2):

1. `low = 0`, `s[0] = 'b'`, no other `b` → swap $(0,1)$, cost $1$, string `abcca`.
2. `low = 0`, `s[0] = 'a'`, partner at index $4$, already in place, cost $+0$. `low → 1`, `high → 3`.
3. `low = 1`, `s[1] = 'b'`, no other `b` in $[1,3]$ → **fires again**, swap $(1,2)$, cost $2$, string `acbca`.
4. `low = 1`, `s[1] = 'c'`, partner at index $3$, in place. `low → 2`, loop ends.

Final string `acbca`, total cost $2$.

The branch is nevertheless bounded: each firing costs $1$ and shifts the odd letter one position right, so it can fire at most $O(n)$ times overall, keeping the outer loop linear in iteration count.

### 3. Can prefix sums be used to compute how many characters remain to the right of an index?

**Answer: the instinct is right, but a static prefix-sum array is insufficient — the structure must support updates.**

The quantity needed is "how many **still-alive** characters lie strictly to the right of index $j$". Characters are removed from consideration as they are matched, so the counts change over time. A precomputed immutable prefix-sum array answers only the initial question and becomes stale after the first deletion.

The correct structure is a **Fenwick tree (binary indexed tree)** over $[0, n)$ initialised to all ones:

- `update(i, -1)` marks index `i` as consumed, in $O(\log n)$.
- `query(j+1, r)` returns the number of alive indices in that range, in $O(\log n)$.

The swap cost to drag the character at original index $j$ to the current right boundary is exactly `query(j+1, r)`. This is what allows the $O(n \log n)$ version for $n \le 10^5$. For the $n \le 1000$ constraint in this problem, no such structure is needed — direct scanning and bubbling on the string itself is simpler and fast enough.

### 4. Why did the submitted code produce TLE even though $n \le 1000$ and $T \le 100$?

**Answer: the complexity was never the issue — the code entered an infinite loop.**

The submitted inner scan was:

```cpp
while(temp >= N/2){        // wrong bound
```

This searches only $[\,N/2,\ \text{high}\,]$, so a partner located in $(\text{low},\ N/2)$ is never seen.

Failing input `s = "aabb"`, with $N = 4$ and `N/2 == 2`:

| state | what happens |
|---|---|
| `low = 0`, `high = 3`, `s = "aabb"` | scan checks `s[3] = 'b'`, `s[2] = 'b'` against `s[0] = 'a'`; no match |
| `temp` drops to $1$ | loop exits because $1 < 2$ |
| `temp < N/2` | takes the unmatched branch: `swap(S[0], S[1])` |
| both characters are `'a'` | **the string is unchanged**, `low` is unchanged, `cost++`, `continue` |

The state is byte-for-byte identical at the top of the next iteration, so it repeats forever. The real partner was at index $1$, excluded by the bound.

The fix is to scan down to `low` and treat `temp == low` as the no-partner signal:

```cpp
while (temp > low && S[temp] != S[low]) {
    temp--;
}
if (temp == low) { /* odd centre character */ }
```

The intended $O(n^2)$ solution runs in roughly $10^6$ character operations per test case, so $T = 100$ is not a performance concern.

### 5. Why does `swap(S[high], S[temp])` give wrong answers even though the cost `high - temp` is charged correctly?

**Answer: the cost accounting is right, but the resulting string is wrong.**

Adjacent bubbling and a single long-range swap are different permutations:

- Bubbling `temp → high`: the character at `temp` walks right, and every character in $[\text{temp}+1,\ \text{high}]$ shifts **left by one**.
- Single `swap(S[temp], S[high])`: only those two positions exchange; everything in $[\text{temp}+1,\ \text{high}-1]$ stays put.

On `a b c d` with `temp = 1`, `high = 3`:

| method | result |
|---|---|
| bubbling | `a c d b` |
| single swap | `a d c b` |
| | `c` and `d` are in opposite order |

Later iterations read those middle characters to decide their own matches, so from that point on the algorithm is computing costs for a string it never actually paid to produce. The number of swaps charged is identical either way — `high - temp` — so only the state transition needs fixing:

```cpp
for (long long i = temp; i < high; i++) {
    swap(S[i], S[i + 1]);
}
cost += (high - temp);
```

### 6. Why is it safe to discard both matched characters permanently and never reconsider them?

**Answer: because the outer pair partitions the problem into an independent subproblem.**

Once index `low` and index `high` hold the same letter, they are the first and last characters of the final palindrome. Every remaining character must land strictly between them. No adjacent-swap sequence that preserves this outer pair can move an inner character across an outer one, so the inner characters neither affect nor are affected by the outer pair beyond the cost already paid.

Combined with Doubt 1's exchange argument — which shows the outer pair choice is never worse than any alternative — the greedy commits to a locally optimal choice that cannot block a globally optimal completion. That is exactly the condition needed for a greedy algorithm to be correct, and it is why the problem reduces to the same problem on a shorter string.

### 7. Why is the answer `-1` decided purely by letter frequencies, ignoring the starting order?

**Answer: because adjacent swaps generate every permutation.**

Any permutation can be built from adjacent transpositions (this is the standard fact that adjacent transpositions generate the symmetric group — bubble sort is a constructive proof). So the reachable set of strings from $s$ is exactly the set of all arrangements of its multiset of letters. The starting order affects only the *cost*, never the *possibility*.

A palindromic arrangement exists precisely when at most one letter has odd frequency, since every non-central position is mirrored and therefore consumes letters two at a time.

---

## Summary

- **Feasibility:** at most one letter may have odd frequency, otherwise print $-1$. This depends only on the multiset, because adjacent swaps reach every permutation.
- **Greedy rule:** for the current left pointer, drag the **rightmost** matching occurrence to the right pointer. Justified by an exchange argument over identical characters.
- **Odd character:** when no partner exists, swap with the right neighbour for cost $1$ and **re-examine the same index**. This can fire multiple times — `"bacca"` triggers it twice.
- **State transition:** perform real adjacent bubbling, not a long-range `swap`, or the intermediate string diverges from the one being charged for.
- **Scan bound:** search down to `low`, never to `n/2`; a partner may live left of the midpoint, and the wrong bound causes an infinite loop on `"aabb"`.
- **Complexity:** $O(n^2)$ time, $O(1)$ space in place — sufficient for $n \le 1000$, $T \le 100$. Upgrade to positions-lists plus a Fenwick tree for $O(n \log n)$ if $n$ reaches $10^5$.

### Follow-up Problems

- LeetCode 1864 — Minimum Number of Swaps to Make the Binary String Alternating (same adjacent-cost intuition on a binary alphabet).
- LeetCode 1963 — Minimum Number of Swaps to Make the String Balanced (greedy two-pointer on brackets).
- Codeforces 8B "Obsession with Robots" family / the classic `mamad` variant (identical problem statement).
- Counting inversions with a Fenwick tree (the underlying cost model, worth practising standalone).
- LeetCode 2193 — Minimum Number of Moves to Make Palindrome (this exact problem, with larger constraints demanding the $O(n \log n)$ version).
