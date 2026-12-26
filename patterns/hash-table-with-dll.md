---
title: "Hash Table with Doubly Linked List"
aliases:
  - "Hash Table with DLL"
  - "Frequency Buckets with DLL"
type: pattern
topic: design_data_structure
patterns:
  - hash_table_with_dll
tags:
  - dsa/type/pattern
  - dsa/topic/design_data_structure
  - dsa/pattern/hash_table_with_dll
note_read_min: 2
estimate_basis: "Combine hash maps for O(1) random access with doubly linked lists for O(1) ordered insertion, deletion, and eviction"
---

# Hash Table with Doubly Linked List

[Home](../Study_Home.md) · [Design Data Structure](../topics/data-structures/README.md)

**Read:** 2 minutes. When a system requires $O(1)$ random lookup, updates, and order-based evictions (e.g., LRU, LFU):
1. **Hash Table** provides $O(1)$ direct node access by storing direct pointers/iterators to nodes in a Doubly Linked List.
2. **Doubly Linked List (DLL)** maintains temporal (recency) or frequency order, permitting $O(1)$ node removal (`node->prev->next = node->next`) and $O(1)$ insertion at boundaries.
3. For multi-tier eviction (like LFU), arrange multiple DLLs partitioned by access frequency (`freq -> DLL`), tracked by a global `min_freq` variable.

| Problem | Decision to remember |
| --- | --- |
| [LFU Cache](../topics/data-structures/lfu-cache/problem.md) | Dual hash maps (`key -> {freq, iter}` and `freq -> DLL`) with lazy `min_freq` increment on bucket exhaustion. |

Cost: $O(1)$ average time per operation, $O(\text{capacity})$ auxiliary space.
