---
title: "Rod Cutting Problem"
type: problem
topic: dynamic_programming
patterns: []
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
revision_problem_id: 26268ceb-d693-5cae-8eec-76be69174929
status: unassessed
last_reviewed: null
next_review: null
---

# Rod Cutting Problem

[Study home](../../../Study_Home.md) · [Dynamic Programming](../README.md)

Split an interval at every possible cut. Check the cost of the unsplit interval before combining the two subproblems.

## Source files

- [C++ attempt](attempt.cpp) · 2024-06-23
  - The cut cost subtracts cost[r] from itself. The memo table is also not initialized to the sentinel.
