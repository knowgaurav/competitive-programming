---
title: "LFU Cache — Dual-Map DLL"
aliases:
  - "LFU Cache dual-map DLL visual guide"
type: approach
topic: design_data_structure
patterns:
  - hash_table_with_dll
tags:
  - dsa/type/approach
  - dsa/topic/design_data_structure
  - dsa/pattern/hash_table_with_dll
parent_problem: "[[Design_Data_Structure/lfu_cache/problem]]"
approach: dual_map_dll
note_read_min: 4
estimate_basis: "3 diagrams tracing get() promotion and put() eviction on a cap=3 example"
---

# LFU Cache — Dual-Map DLL

[Home](../../Study_Home.md) · [Design Data Structure](../../Topics/Design_Data_Structure.md) · [Problem and interview Q&A](./problem.md)

[Source implementation](./solution.cpp) — entry: `LFUCache::get`, `LFUCache::put`

**Read and trace:** about 4 minutes. This is the main revision path.

### Recognition

- **Concept:** Partitioned frequency buckets with hash-addressed DLL iterators.
- **Framework:** O(1) lookup + O(1) ordered eviction → hash table alone can't evict by order; heap can't do O(1) → pair hash maps with DLLs.
- **Form:** `cache[key] → {freq, iter}` + `freqs[freq] → DLL<key,val>` + scalar `min_freq`.

### Visual trace

**Worked example:** `LFUCache(3)` → `put(1,10)`, `put(2,20)`, `put(3,30)`, `get(1)`, `put(4,40)`.

#### 1. Architecture after 3 puts

![LFU dual-map architecture with cache iterators pointing to DLL nodes in freq-1 bucket](./assets/lfu_architecture.svg)

- All 3 keys sit in the freq-1 DLL. `front()` = LRU, `back()` = MRU.
- Purple arrows are the stored iterators — they give O(1) node access without scanning.
- `min_freq = 1` tracks the eviction target bucket.

#### 2. get(1) — frequency promotion

![Node 1:10 moves from freq-1 DLL to freq-2 DLL](./assets/lfu_get_promotion.svg)

1. `freqs[1].erase(iter)` unlinks `[1:10]` from freq 1 in O(1).
2. `insert(1, 10, 2)` appends it to `freqs[2]` back. `cache[1].freq` becomes 2.
3. Freq 1 still has nodes → `min_freq` stays 1.

**Invariant:** frequency only increments by 1 per access, so `min_freq` can only rise by 1, and only when its bucket empties.

#### 3. put(4,40) — eviction + insert

![Evict front of freq-1 bucket (key 2), insert key 4 at freq 1](./assets/lfu_put_eviction.svg)

1. Cache full (3/3). Victim = `freqs[min_freq].front()` = `[2:20]`. Erase key 2 from `cache`, pop front from freq-1 DLL.
2. Reset `min_freq = 1` (new entry always has frequency 1).
3. `insert(4, 40, 1)` pushes `[4:40]` to back of freq 1.

The new entry becomes `back` (MRU) in its bucket, safe from immediate eviction.

### Tactics & mistakes

- **Iterator stability:** `list::erase(it)` is O(1) and doesn't invalidate other iterators. Using `vector` would break stored iterators on reallocation.
- **`put` reuses `get`:** When key exists, update value in-place via the stored iterator, then call `get(key)` to promote — avoids duplicating promotion logic.
- **Zero capacity edge:** `put` without a guard dereferences empty `freqs[min_freq]` → add `if (capacity <= 0) return;`.

**Cost:** O(1) average time per operation. O(capacity) auxiliary space.

### 30-second recall

| Prompt | Short answer |
| --- | --- |
| What two maps does LFU cache store? | `cache`: key→{freq, iter}; `freqs`: freq→DLL of {key,val}. |
| When does `min_freq` increment vs reset? | Increments by 1 when the current min bucket empties during `get`; resets to 1 on every new `put`. |
| Why is eviction O(1)? | Victim is always `freqs[min_freq].front()` — no search needed. |

