---
title: "Minimum Sum of Partition Minima"
type: problem
topic: dynamic_programming
patterns: []
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
revision_problem_id: 2a1b85ba-844d-55a3-8839-d85800056a8c
status: unassessed
last_reviewed: null
next_review: null
---

# Minimum Sum of Partition Minima

[Study home](../../../Study_Home.md) · [Dynamic Programming](../README.md)

Try each possible start of the last group while tracking its minimum. Check the number of remaining groups before indexing the table.

## Source files

- [C++ attempt](attempt.cpp) · 2024-06-09
  - The loop can read nums[-1] and can recurse with a negative partition count.
