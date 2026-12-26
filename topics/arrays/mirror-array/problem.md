---
title: Mirror Array
aliases:
- Mirror Array • Arrays
type: problem
topic: arrays
patterns: []
tags:
- dsa/type/problem
- dsa/topic/arrays
revision_problem_id: a0f9eba4-776d-5323-914b-991ed3333778
status: unassessed
last_reviewed: null
next_review: null
---

# Mirror Array

[Study home](../../../Study_Home.md) · [Arrays](../README.md) · [C++ solution](solution.cpp)

[Mirror Array on AlgoZenith](https://maang.in/problems/Mirror-Array-1142)

Swap the first and last elements of each row, then move both indices inward. Stop after m / 2 swaps. For an even width, one extra swap would undo the middle pair.

**Check** · 1 2 3 4 becomes 4 3 2 1. A one-column row stays unchanged. The swaps take O(nm) time and O(1) additional space beyond the stored matrix.
