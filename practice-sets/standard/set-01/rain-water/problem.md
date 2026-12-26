---
title: Rain Water
aliases:
- Rain Water • Two Pointers
type: problem
topic: two_pointers
patterns: []
tags:
- dsa/type/problem
- dsa/topic/two_pointers
revision_problem_id: ec9dd987-8855-5b83-9f93-aa9f03b775e8
status: unassessed
last_reviewed: null
next_review: null
track: standard
practice_set: set-01
---

# Rain Water

[Study home](../../../../Study_Home.md) · [Two Pointers](../../../../topics/two-pointers/README.md) · [C++ solution](solution.cpp)

[Rain Water on AlgoZenith](https://maang.in/problems/Rain-Water-462)

Record the highest bar strictly to the left and right of each position. Where both sides rise above the current bar, the lower boundary sets the water level. Add the difference to a 64-bit total.

**Check** · Heights 3, 0, 2, 0, 4 trap 7 units. A monotone array traps none. Two passes plus summation take O(n) time and O(n) additional space.

**Practice set** · Standard / Set 01
