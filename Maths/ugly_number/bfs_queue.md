---
title: "Ugly Number — BFS queue exploration"
aliases:
  - "Ugly Number — BFS queue"
type: approach
topic: maths
patterns:
  - number_theory
  - prime_factorization
  - breadth_first_search
tags:
  - dsa/type/approach
  - dsa/topic/maths
  - dsa/pattern/breadth_first_search
parent_problem: "[[Maths/ugly_number/problem]]"
approach: bfs_queue
note_read_min: 12
estimate_basis: "Trace FIFO order, early returns, repeated quotients, and the search cost"
---

# Ugly Number — follow the BFS queue

[Study home](../../Study_Home.md) · [Maths roadmap](../../Topics/Maths.md) · [Problem and interview Q&A](./problem.md) · [Factorization pattern](../../Patterns/prime_factorization.md)

**Read and trace:** about 12 minutes. Easy problem; this implementation uses breadth-first state exploration. Interview practice contexts: Uber, Meta, Google, and Amazon; the examples here are teaching analogies.

**Source:** `Solution::isUgly` in [solution.cpp](./solution.cpp). This is the existing user implementation, including its shortcuts and level loop.

| Sibling guide | Time | Auxiliary space | What changes |
| --- | --- | --- | --- |
| [Three explicit division loops](./iterative_factor_division.md) | O(log n) | O(1) | Follow one shrinking integer |
| [Concise factor loop](./concise_loop.md) | O(log n) | O(1) | Use an outer factor loop and an inner division loop |

## Let's turn division into a journey

Picture a number as a bag of prime building blocks. Dividing by 2 removes one 2-block; dividing by 3 or 5 removes the corresponding block. The BFS asks which smaller numbers we can reach by those allowed moves.

The journey is correct: a positive starting number is ugly exactly when these moves can remove every block. The implementation accepts a queue front of `1`, `3`, or `5` immediately. It also accepts when an allowed division produces `1`, before enqueueing that quotient. Those shortcuts are valid because all three accepted front values already satisfy the definition.

What makes this approach expensive is that different journeys can land at the same number. The queue stores those journeys separately because the code has no visited set.

## 1. Watch 84 create repeated states

![BFS reduction tree for 84 showing two occurrences of 14 and three terminal occurrences of 7](./assets/bfs_queue_diagram1_repeated_states.svg)

Follow the picture from top to bottom. Each numbered row is a completed BFS depth; equal values in separate boxes are separate queue entries, not different integers.

1. Start with `q = [84]`, so `count = 1`. Pop `84`; divisibility by 2 and 3 appends `42`, then `28`.
2. The next outer iteration captures `count = 2`. Pop `42` and append `21`, then `14`. The queue temporarily reads `[28, 21, 14]`. Pop `28` and append another `14`. The completed level is `[21, 14, 14]`.
3. Capture `count = 3`. Processing `21` appends `7`; each of the two `14` entries also appends `7`. The completed level is `[7, 7, 7]`.
4. Every `7` fails all three divisibility checks. Pop each one, the queue empties, and the function returns `false`.

Notice the purple `14` boxes. Removing 2 then 3 from `84` or removing 3 then 2 gives the same quotient. The red `7` boxes make the failure visible: no allowed operation can remove the forbidden prime 7.

This input visits **9 queue occurrences but only 6 distinct values**: `84, 42, 28, 21, 14, 7`. The peak queue size is 3. The picture is an unfolded search tree; it does not pretend the implementation merges equal states.

## 2. The successful trace stops before the queue empties

![Actual FIFO snapshots for 30 ending at curr equal to 5 with six entries still in the queue](./assets/bfs_queue_diagram2_fifo_early_return.svg)

Let's walk through `n = 30` using the exact enqueue order: divide by 2, then 3, then 5 whenever legal. The orange box is the current front.

| Action | Queue after that action |
| --- | --- |
| Start | `[30]` |
| Pop `30`; append `15, 10, 6` | `[15, 10, 6]` |
| Pop `15`; append `5, 3` | `[10, 6, 5, 3]` |
| Pop `10`; append `5, 2` | `[6, 5, 3, 5, 2]` |
| Pop `6`; append `3, 2` | `[5, 3, 5, 2, 3, 2]` |
| Read `curr = 5` | Return `true` immediately |

The final green front is still in the queue: the acceptance check comes **before** `q.pop()`. The function doesn't expand `5`, doesn't enqueue `1`, and doesn't process the remaining entries. Local queue storage is released as the function exits.

The `count` captured at the start of a level means newly appended children wait for the next outer iteration. It never means the queue remains that size throughout the inner loop. Level grouping is unnecessary for this yes/no problem, but it is part of this implementation and explains the trace.

## 3. Why one input is cheap and another repeats work

![Single reduction route for 8 and an unfolded prefix of the branching reduction tree for 84](./assets/bfs_queue_diagram3_one_path_or_many.svg)

For `8`, only division by 2 is legal: the queue holds `8`, then `4`, then `2`. From `curr = 2`, the computed quotient `1` triggers the division shortcut. The green `1` is that computed result, not an enqueued item. This example uses a queue of size 1.

The lower half is a **prefix** of the `84` trace, ending where repeated `14` entries appear. It shows the source of extra work without claiming every input has three children at every step.

Think of two delivery-planning searches that reach the same remaining task list by completing independent tasks in opposite orders. They are equivalent states, even though the queue holds both histories. That is a useful interview analogy; no company implementation is being asserted.

## Why it works, and what it costs

Write the positive input as `n = 2ᵃ × 3ᵇ × 5ᶜ × k`, where `k` has no factor 2, 3, or 5. Every legal edge removes one allowed prime factor and keeps `k` unchanged.

If `k > 1`, no path reaches `1`, `3`, or `5`; exhaustive search eventually drains the queue. If `k = 1`, continuing legal divisions reaches a successful front or a quotient of `1`. Every child is smaller than its positive parent, so the search terminates.

Let `d = a + b + c`, `P` be the number of inspected queue occurrences, and `W` the peak queue size. Each occurrence does constant work and creates at most three children, so actual cost is **O(P) time and O(W) auxiliary space**. A loose worst-case bound for both is **O(3ᵈ)**: the unfolded tree has depth at most `d` and branching factor at most 3. This is a bound in factor depth, not a claim that every input takes exactly that much work. Pure powers have one route; mixed factors can repeat many permutations. Early success may cut the search short.

A visited set could remove repeated quotient states, but that is an unimplemented alternative. The stronger simplification is to avoid exploring different orders at all; the sibling division guides explain why one order is enough.

## Guards and pitfalls to remember

- `n <= 0` returns `false` without creating or exploring the queue. The actual code expresses this as an outer `if (n > 0)`.
- `n = 1`, `3`, or `5` succeeds at the front check. `n = 2` succeeds at the quotient check.
- The BFS is correct. Duplicate work affects cost, not the returned answer.
- A diagram that expands all of `30`'s theoretical descendants would misrepresent this implementation's early return.
- No visited container is present; don't quote the cost of a deduplicated graph traversal for this code.

## 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| --- | --- | --- | --- |
| 1 | Two purple `14` boxes | Different orders repeat the same quotient | “My queue explores factor-removal paths without deduplicating states.” |
| 2 | Three red `7` boxes | Forbidden primes survive every edge | “Allowed divisions can never remove a factor of 7.” |
| 3 | Green front `5` | Acceptance happens before pop | “This version returns on front values 1, 3, or 5, or on a quotient of 1.” |
| 4 | `8` shrinking along one route | The search bound is not every input's cost | “Actual cost is proportional to queue occurrences; O(3ᵈ) is a loose worst-case bound.” |
| 5 | A single integer in the sibling guides | Order independence removes the search | “I would choose repeated factor division for O(log n) time and O(1) space.” |

## Source implementation

The complete implementation is the first `class Solution` in [solution.cpp](./solution.cpp), starting at `Solution::isUgly`. Read that class with the queue table beside you: check `q.front()`, acceptance, `q.pop()`, then the three independent divisibility checks. The guide documents the saved implementation; it does not replace its structure.
