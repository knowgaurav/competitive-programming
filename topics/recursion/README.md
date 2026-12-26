---
title: Recursion & Backtracking — DSA roadmap
aliases:
- Recursion study roadmap
- Backtracking roadmap
type: topic
topic: recursion
patterns:
- backtracking
- pruning
- factoradic
- meet_in_the_middle
tags:
- dsa/type/topic
- dsa/topic/recursion
note_read_min: 4
intro_min: 6
estimate_basis: Exhaustive combinatorial state search, branching factors, boundary pruning, factoradic permutation unranking, and bidirectional meet-in-the-middle search
---

# Recursion & Backtracking — state-space search and pruning

[Study home](../../Study_Home.md) · [Backtracking pattern](../../patterns/backtracking.md) · [Factoradic pattern](../../patterns/factoradic.md) · [Meet in the middle pattern](../../patterns/meet-in-the-middle.md)

**Prerequisites:** depth-first call stack mechanics, base cases vs recursive transitions, state mutation and clean backtracking invariants (`grid[r][c] = 1` then `grid[r][c] = 0`), and Manhattan coordinate deltas. Allow about 6 minutes for this refresher.

For combinatorial puzzles, understand the exponential explosion of naive branching ($4^L$ or $N!$) and how early dead-end detection (such as wall collisions dividing the remaining unvisited space into disconnected components), mathematical block reduction (such as factoradic ranking), or bidirectional meet-in-the-middle state halving collapses billions of operations into feasible runtime bounds.

## Ordered practice

| Order | Canonical problem | Pattern | Learn | Recall | Timed re-solve |
| --- | --- | --- | --- | --- | --- |
| 1 | [Count Valid Grid Paths](count-valid-grid-paths/problem.md) | Backtracking + geometric wall-splitting pruning | 60 min | 15 min | 35 min |
| 2 | [K-th Permutation Sequence (Hard / Large N)](kth-permutation-hard/problem.md) | Factoradic + prefix invariance | 45 min | 12 min | 25 min |
| 3 | [4 Reversals](meet-in-the-middle/4-reversals/problem.md) | Meet in the Middle + substring reversal involution | 50 min | 12 min | 30 min |
| 4 | [Modulo Subsequence](meet-in-the-middle/modulo-subsequence/problem.md) | Meet in the Middle + binary search partner matching | 50 min | 12 min | 30 min |

**Partial roadmap totals:** first pass 211 min = 6 min topic introduction + 205 min for the 4 canonical problems. Review-only recall totals 51 min; timed re-solving totals 120 min. These totals cover the indexed problems only.

Start with [Count Valid Grid Paths](count-valid-grid-paths/problem.md) to master topological pruning invariants on Hamiltonian grid traversals, proceed to [K-th Permutation Sequence (Hard / Large N)](kth-permutation-hard/problem.md) to master combinatorial ranking and prefix invariance, study [4 Reversals](meet-in-the-middle/4-reversals/problem.md) for bidirectional state-space reduction on reversible operations, and advance to [Modulo Subsequence](meet-in-the-middle/modulo-subsequence/problem.md) to master subset generation and two-regime modulo binary search.

## Problem directory

Write down the choices, the stopping condition and the state that must be restored after each branch. Trace one duplicate input.

[Study plan](../../docs/study-plan.md) · [All topics](../../Study_Home.md#topics)

| Order | Exercise | Group |
| ---: | --- | --- |
| 1 | [Combination Sum 1](../../practice-sets/minimal/set-01/combination-sum-1/problem.md) | Minimal · Set 01 |
| 2 | [Combination Sum 2](../../practice-sets/minimal/set-01/combination-sum-2/problem.md) | Minimal · Set 01 |
| 3 | [Sudoku Solver](../../practice-sets/minimal/set-01/sudoku-solver/problem.md) | Minimal · Set 01 |
| 4 | [4 Reversals](meet-in-the-middle/4-reversals/problem.md) | Meet in the Middle |
| 5 | [Count Valid Grid Paths](count-valid-grid-paths/problem.md) | Recursion |
| 6 | [Kth Permutation Hard](kth-permutation-hard/problem.md) | Recursion |
| 7 | [Modulo Subsequence](meet-in-the-middle/modulo-subsequence/problem.md) | Meet in the Middle |
| 8 | [Android Unlock Pattern](../../practice-sets/standard/set-02/android-unlock-pattern/problem.md) | Standard · Set 02 |
| 9 | [Josephus Problem](../../practice-sets/standard/set-02/josephus-problem/problem.md) | Standard · Set 02 |
| 10 | [Restore IP Addresses](restore-ip-addresses/problem.md) | Backtracking |
| 11 | [Word Search](word-search/problem.md) | Backtracking |
| 12 | [Beautiful Arrangements](beautiful-arrangements/problem.md) | Draft |
| 13 | [4Sum](4-sum/problem.md) | Draft |
| 14 | [Prime Palindromes](prime-palindromes/problem.md) | Backtracking |
| 15 | [Prime Cycles](prime-cycles/problem.md) | Backtracking |
