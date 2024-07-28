---
title: "Light Em Up"
type: problem
topic: greedy
patterns: []
tags:
- dsa/type/problem
- dsa/topic/greedy
revision_problem_id: ecf2ea72-d26c-58df-afa1-666b37ca37a4
status: unassessed
last_reviewed: null
next_review: null
---

# Light Em Up

[Study home](../../../Study_Home.md) · [Greedy](../README.md)

Track the parity of active flips. When a position still needs a flip, the last chance to start one there is now.

## Source files

- [C++ attempt](attempt.cpp) · 2024-07-28
  - The final flip can write one past the end of the difference array.
