---
type: support
title: Josephus Problem — Discussion
parent_problem: '[[practice-sets/standard/set-02/josephus-problem/problem]]'
topic: recursion
---

# Josephus Problem

[Josephus Problem](problem.md) · [Study home](../../../../Study_Home.md)

**Pattern:** Recursion / relabelling a shrinking circle (reduce size `n` to `n-1`)
**Difficulty:** Medium
**Equivalent:** LeetCode 1823 — Find the Winner of the Circular Game
**Limits:** 1 sec / 256 MB

---

## Problem Statement

There are `n` people standing in a circle waiting to be executed. Counting begins at the person in
position `1` and proceeds around the circle in increasing order (after `n` comes `1` again).

In each step, `k - 1` people are skipped and the `k`-th person is executed. The circle shrinks as
people are removed, and elimination continues until only one person remains — that person is set
free.

Given `n` and `k`, find the **original position** you should stand in so that you are the survivor.

---

## The Counting Rule, Stated Precisely

This is where most wrong answers come from, so it is worth spelling out:

- You point at a starting person and say **"one"**. That person **is counted**, not skipped.
- Move to the next living person and say **"two"**.
- Keep going until you say **"k"**. That person **dies**.
- The next round starts at the person **immediately after the dead one**, and that person is again
  counted as **"one"**.

> **Common mistake:** treating the restart person as "already counted" and beginning the next count
> at the person after them. They are not already counted — they are number one.

Dead people are removed entirely. They are never counted again and are simply skipped over.
If the circle is smaller than `k`, counting wraps around and the same person can be counted twice
in one round. That is legal.

---

## Part 1 — Brute-Force Dry Run (`n = 6`, `k = 3`)

Alive: `1, 2, 3, 4, 5, 6`.

### Round 1 — start at `1`

| say | person |
|---|---|
| one | 1 |
| two | 2 |
| **three** | **3** ← dies |

Alive: `1, 2, 4, 5, 6`. Next round starts at **4**.

### Round 2 — start at `4`

| say | person |
|---|---|
| one | 4 |
| two | 5 |
| **three** | **6** ← dies |

Alive: `1, 2, 4, 5`. Next starts at **1** (the one after 6).

### Round 3 — start at `1`

| say | person |
|---|---|
| one | 1 |
| two | 2 |
| **three** | **4** ← dies |

After `2` comes `4`, because `3` is already dead.

Alive: `1, 2, 5`. Next starts at **5**.

### Round 4 — start at `5`

| say | person |
|---|---|
| one | 5 |
| two | 1 |
| **three** | **2** ← dies |

Alive: `1, 5`. Next starts at **5**.

### Round 5 — start at `5`

| say | person |
|---|---|
| one | 5 |
| two | 1 |
| **three** | **5** ← dies |

Only two people remain, so counting wraps and `5` is counted twice.

Alive: **`1`**.

### Answer: person **1** survives.

This is the ground truth every faster method must reproduce.

---

## Part 2 — The Key Observation

Simulation works but is slow. The insight:

> **After the very first kill, what is left is the same puzzle, one person smaller.**

Look at round 1 again. Person `3` died. What remains is:

- five people in a circle
- counting about to begin at person `4`
- same `k = 3`

That is *literally* "Josephus with `n = 5`". The only difference is the seats have awkward names
(`4, 5, 6, 1, 2`) instead of clean ones (`1, 2, 3, 4, 5`).

So if the `5`-person answer were already known, it could simply be **translated** back into the
`6`-person naming. No simulation needed.

---

## Part 3 — The Translation Table

Survivors after round 1, written **in the order counting will proceed**:

```
4, 5, 6, 1, 2
```

Hand out fresh names `1..5` in that order:

| fresh name | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| real person | 4 | 5 | 6 | 1 | 2 |

Read it as a dictionary: "fresh name 3" means "really person 6".

### Finding the pattern

| fresh | real | arithmetic |
|---|---|---|
| 1 | 4 | `1 + 3` |
| 2 | 5 | `2 + 3` |
| 3 | 6 | `3 + 3` |
| 4 | 1 | `4 + 3 = 7`, loops past 6 → `1` |
| 5 | 2 | `5 + 3 = 8`, loops past 6 → `2` |

**Every row is "add 3, loop around at 6."** Not sometimes `+3` and sometimes something else —
always `+3`, with wraparound.

### The `-2` vs `+3` confusion

Subtracting the rows naively gives `+3, +3, +3, -2, -2`, which looks like two different rules.
It is one rule. On a circle of `6`, walking forward `4` seats and backward `2` seats land on the
same person, because `-2 + 6 = +4`. Likewise here `-2 + 5 = +3` when the circle had 5 remaining
slots to wrap over.

It is a clock. On a 12-hour clock `11 + 3 = 2`, not `14`. Nobody says the clock has two rules —
it has one rule plus wraparound.

### Why the shift is exactly `k`

Nothing special about `3`:

1. Counting starts at person `1` and kills the `k`-th person counted — so the first to die is
   person `k` itself.
2. Counting restarts at the next person, `k + 1`.
3. That person receives fresh name `1`.

So fresh name `1` = real person `k + 1`, and every fresh name after it is `k` ahead of its real
number. The offset between the two naming systems is always `k`.

**Cross-check with `k = 2`, `n = 5`:** person `2` dies, counting restarts at `3`, survivors in
order are `3, 4, 5, 1` → fresh `1` = real `3`, shift `+2 = k`. ✓

---

## Part 4 — The Recurrence

Doing this in 1-based numbering is painful because `%` in C++ wraps at `0`, not `1`.
So work in 0-based and convert at the very end.

Let `J0(n)` = surviving seat among `n` people, seats numbered `0 .. n-1`.

**Base case** — one person, seat `0`, cannot die:

```
J0(1) = 0
```

**Recursive case** — solve the smaller circle, then translate:

```
J0(n) = ( J0(n-1) + k ) % n
```

In words: *take the winning seat in the `(n-1)`-circle, shift it forward by `k` seats, loop around
if it goes past the end.*

**Final answer** in human numbering:

```
survivor = J0(n) + 1
```

### The 1-based translation, if written directly

```
real = ((fresh - 1 + k) % n) + 1
```

Three moves: drop to 0-based (`-1`), shift and wrap (`+k`, `% n`), climb back to 1-based (`+1`).

---

## Part 5 — Dry Run of the Formula (`n = 6`, `k = 3`)

| circle size | computation | `J0` | human |
|---|---|---|---|
| 1 | base case | 0 | 1 |
| 2 | `(0 + 3) % 2 = 3 % 2 = 1` | 1 | 2 |
| 3 | `(1 + 3) % 3 = 4 % 3 = 1` | 1 | 2 |
| 4 | `(1 + 3) % 4 = 4 % 4 = 0` | 0 | 1 |
| 5 | `(0 + 3) % 5 = 3 % 5 = 3` | 3 | 4 |
| 6 | `(3 + 3) % 6 = 6 % 6 = 0` | **0** | **1** |

**Answer: person 1** — matches the brute-force dry run in Part 1. ✓

### Independent check of the `n = 5` row

The table claims the 5-person circle is won by person `4`. Simulate it separately with `k = 3`:

- `1,2,3,4,5`: count `1,2,3` → **3 dies**. Left `1,2,4,5`, start at `4`.
- count `4,5,1` → **1 dies**. Left `2,4,5`, start at `2`.
- count `2,4,5` → **5 dies**. Left `2,4`, start at `2`.
- count `2,4,2` → **2 dies**. Survivor **4**. ✓

Then watch the translation work for `n = 6`: the 5-circle winner is seat `3` (0-based).
`3 + 3 = 6`, loop at `6` → seat `0` → person `1`. Exactly what the full simulation gave.

---

## Solution (C++14)

```cpp
#include <bits/stdc++.h>
using namespace std;

// 0-based surviving seat among n people, killing every k-th
long long josephus(long long n, long long k) {
    long long seat = 0;                     // n = 1: the lone person is seat 0
    for (long long size = 2; size <= n; size++)
        seat = (seat + k) % size;           // relabel the (size-1)-circle into the size-circle
    return seat;
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    long long n, k;
    cin >> n >> k;
    cout << josephus(n, k) + 1 << '\n';     // back to 1-based
    return 0;
}
```

Recursive form — same statement, easier to read, but depth `n` can blow the stack:

```cpp
long long josephus(long long n, long long k) {
    if (n == 1) return 0;
    return (josephus(n - 1, k) + k) % n;
}
```

Prefer the loop.

---

## Complexity

- **Time:** `O(n)` — one modulo per circle size.
  - Naive simulation with a `vector`/list is `O(n * k)`.
  - Simulation with an order-statistic tree / BIT is `O(n log n)`.
- **Space:** `O(1)` for the iterative version, `O(n)` recursion stack for the recursive one.

---

## Edge Cases

- `k = 1` → everyone dies in order, survivor is always person `n`.
  Formula check: `J0(n) = (J0(n-1) + 1) % n = n - 1` → human `n`. ✓
- `n = 1` → answer `1`, handled by the base case.
- `k > n` is fine — the `% size` absorbs it.
- `seat + k` can overflow 32-bit for large `k`; use `long long`.
- Do **not** apply `%` to a 1-based number directly; step down to 0-based first.

---

## Special Case — `k = 2` (bonus)

When `k = 2` there is a closed form. Write `n = 2^m + l` with `0 <= l < 2^m`. Then the survivor is
`2l + 1`. Equivalently: take `n` in binary and rotate the leading `1` bit to the end.

Example `n = 6 = 110b` → rotate → `101b = 5`. Check against the recurrence:
`J0(1)=0, J0(2)=0, J0(3)=(0+2)%3=2, J0(4)=(2+2)%4=0, J0(5)=(0+2)%5=2, J0(6)=(2+2)%6=4` → human
`5`. ✓

---

## Follow-up Problems

- LeetCode 1823 — Find the Winner of the Circular Game (identical)
- CSES 2162 / 2163 — Josephus Problem I & II (needs BIT / order-statistic tree for large `n`)
- LeetCode 390 — Elimination Game (same "relabel the survivors" trick, different elimination rule)
- LeetCode 1441 / 1006 — small simulation-vs-formula warmups
- Classic: Josephus with `k = 2` closed form (bit rotation, above)
