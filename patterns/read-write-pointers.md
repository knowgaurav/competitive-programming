---
title: "Read-Write Pointers"
aliases:
  - "Read-Write Pointers"
  - "Fast-Read Slow-Write"
  - "In-Place Array Compaction"
type: pattern
topic: two_pointers
patterns:
  - read_write_pointers
tags:
  - dsa/type/pattern
  - dsa/topic/two_pointers
  - dsa/pattern/read_write_pointers
note_read_min: 2
estimate_basis: "Decouple reading raw elements from writing modified state in-place with guaranteed write lag"
---

# Read-Write Pointers

[Home](../Study_Home.md) · [Two Pointers](../topics/two-pointers/README.md)

**Read:** 2 minutes. When performing in-place filtering, modification, or compression without auxiliary storage:
1. **Decoupled Pointers:** Maintain a fast read pointer scanning input elements and a slow write pointer committing the validated or compacted output.
2. **Lagging Write Invariant:** The transformation must satisfy output size $\le$ input size across all prefixes. The write head always satisfies $write \le read$, preventing unread raw data from being overwritten.
3. **Chunk Advancement:** When processing repeating or contiguous segments, advance the read head by segment lengths rather than single increments, maintaining an amortized $\mathcal{O}(N)$ scan.

| Problem | Decision to remember |
| --- | --- |
| [String Compression](../topics/two-pointers/string-compression/problem.md) | Scan consecutive runs; write char and serialized multi-digit lengths while maintaining $res \le i$. |

Cost: $\mathcal{O}(N)$ time, $\mathcal{O}(1)$ auxiliary space.
