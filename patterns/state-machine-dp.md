---
title: "State machine & DFA DP"
aliases:
  - "State Machine DP"
  - "Subsequence Prevention DP"
  - "Prefix Match DP"
type: pattern
topic: dynamic_programming
patterns:
  - state_machine_dp
tags:
  - dsa/type/pattern
  - dsa/topic/dynamic_programming
  - dsa/pattern/state_machine_dp
note_read_min: 2
estimate_basis: "Recognize bounded prefix matching states, forbidden substring/subsequence transitions, and deletion cost minimization"
---

# State machine & DFA DP

[Home](../Study_Home.md) · [Dynamic Programming](../Topics/Dynamic_Programming.md)

**Read:** 2 minutes. Use State Machine DP when constraints require avoiding or enforcing a specific sequence or pattern, and the relevant history can be collapsed into a small set of discrete matching stages (DFA states).

Maintain the matching history needed to decide future transitions:
- Subsequence avoidance retains the longest matched target prefix across gaps. With deletion costs, delete a matching character or keep it and advance.
- Substring avoidance retains the longest suffix that is a target prefix; a mismatch may fall back to an overlapping prefix.
- Counting generated strings adds counts along each legal character transition. Reject forbidden completions; cost minimization instead assigns them infinity.

| Problem | Decision to remember |
| --- | --- |
| [Hard Problem (Subsequence Prevention DP)](../Dynamic_Programming/String_Based/hard_problem/problem.md) | Track matched prefix length of `"hard"` in $0..3$; delete matching character or advance state. |
| [Count binary strings avoiding 0100](../Dynamic_Programming/String_Based/subsequence_and_substring/problem.md) | Count generated prefixes; distinguish persistent subsequence progress from substring suffix fallback. |
| [Count binary strings: three-bit history](../Dynamic_Programming/String_Based/count_of_binary_strings/problem.md) | Last three bits determine legal appends; sentinel `111` prevents false short-prefix matches. |

With `m` live states, processing a fixed input takes O(Nm) DP work; generating strings over alphabet A takes O(Nm|A|) with precomputed transitions. Rolling layers use O(m) DP space, excluding transition storage.
