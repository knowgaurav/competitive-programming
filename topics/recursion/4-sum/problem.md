---
title: "4Sum"
type: problem
topic: recursion
patterns: []
tags:
- dsa/type/problem
- dsa/topic/recursion
revision_problem_id: 976f82c6-8388-524d-98b7-d48d2502388b
status: unassessed
last_reviewed: null
next_review: null
---

# 4Sum

[Study home](../../../Study_Home.md) · [Recursion](../README.md)

Keep the first pair strictly to the left of the second. Compare inserting candidate sums before and after the lookup.

## Source files

- [Query before insertion](attempt.cpp) · 2024-05-15
- [Insert before query](approaches/insert-before-query.cpp) · 2024-05-15
  - Compile the scans separately. The query-first draft misses some right pairs because it inserts them one step late.
