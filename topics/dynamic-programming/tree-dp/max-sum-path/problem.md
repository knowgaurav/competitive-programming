---
title: Max Sum Path
aliases:
- Max Sum Path • Dynamic Programming
type: problem
topic: dynamic_programming
patterns: []
tags:
- dsa/type/problem
- dsa/topic/dynamic_programming
revision_problem_id: 47808819-dbfe-5847-8b44-0192314ffd1d
status: unassessed
last_reviewed: null
next_review: null
---

# Max Sum Path

[Study home](../../../../Study_Home.md) · [Dynamic Programming](../../README.md) · [C++ solution](solution.cpp)

Use the two best incident branches through each node. On the second DFS, pass each child the best branch that excludes that child, including the path arriving from above.
