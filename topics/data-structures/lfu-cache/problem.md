---
title: LFU Cache (Least Frequently Used Cache Design)
aliases:
- LFU Cache
- Least Frequently Used Cache
- O(1) LFU Cache
type: problem
topic: design_data_structure
patterns:
- hash_table_with_dll
tags:
- dsa/type/problem
- dsa/topic/design_data_structure
- dsa/pattern/hash_table_with_dll
note_read_min: 3
first_learn_min: 45
recall_min: 6
solve_min: 30
estimate_basis: 'Dual hash maps with DLL frequency buckets: O(1) node iterators and lazy min_freq tracking'
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: eafa600d-ff1a-5d28-b2d2-479f6bbbe73a
---

# LFU Cache (Least Frequently Used Cache Design)

[Home](../../../Study_Home.md) · [Design Data Structure](../README.md) · [Hash Table with DLL](../../../patterns/hash-table-with-dll.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 45 min · timed re-solve 30 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Dual-Map DLL — main](dual-map-dll.md) | $\mathcal{O}(1)$ / $\mathcal{O}(\text{cap})$ | 4 min |

**Problem in plain English:** Design a data structure that implements a Least Frequently Used (LFU) cache with a fixed `capacity`. Support `get(key)` and `put(key, value)` in average $\mathcal{O}(1)$ time. When capacity is reached, invalidate and evict the least frequently accessed key; if frequencies tie, evict the least recently used (LRU) among them.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “A single priority queue gives $\mathcal{O}(\log N)$, which fails the $\mathcal{O}(1)$ interview bar. Instead, pair two hash maps: `cache` maps `key` to `{freq, iterator}` for instantaneous node access, while `freqs` maps `freq` to a doubly linked list of `{key, val}` maintaining recency order (`front` is LRU, `back` is MRU). A single scalar `min_freq` tracks the global floor, resetting to 1 on new insertions and incrementing only when a lone bucket empties during promotion.”

### 1. Concept — what knowledge applies?

**Partitioned Bucketing with Invariant Tracking:** Decouple frequency sorting from recency ordering by grouping items into distinct frequency buckets. Use hash-addressed direct iterators to splice nodes in $\mathcal{O}(1)$ without scanning.

### 2. Framework — how do I recognize it?

- Constraint demands strict $\mathcal{O}(1)$ time for both lookup and ordered eviction $\to$ rules out heaps/balanced BSTs ($\mathcal{O}(\log N)$).
- Two-level eviction criteria (frequency primary, recency secondary) $\to$ partition elements into frequency buckets, each managed by a Doubly Linked List (DLL).

**Company-story analogies:**
- 🚗 **Uber:** Dynamic driver dispatch caching; evict stale regional ETA computations that receive zero ride pings.
- 🏢 **Meta:** News feed ranking asset cache; retain viral post media (high frequency) over one-off profile pictures.
- 🔍 **Google:** Query suggestion engine; prioritize trending search prefixes while purging one-hit-wonder keystrokes.
- 📦 **Amazon:** Warehouse picking shelf layout; keep fast-moving SKUs on front racks and demote seasonal slow-movers.

### 3. Form — which reusable solution shape?

Maintain two tables and a scalar:
- `cache`: `unordered_map<int, pair<int, list<pair<int,int>>::iterator>>`
- `freqs`: `unordered_map<int, list<pair<int,int>>>`
- `min_freq`: tracks the minimum active frequency.

**Key Invariant:** For every active key, its node resides in `freqs[freq]`. `freqs[min_freq]` is guaranteed non-empty when items exist.

**Algorithm Steps:**
1. **`get(key)`:** If missing, return `-1`. Otherwise: read value, erase iterator from `freqs[freq]`, increment `min_freq` if `freqs[freq]` is now empty and `freq == min_freq`, append node to `freqs[freq + 1]`, and update `cache[key]`.
2. **`put(key, val)`:** If `key` exists, update value and call `get(key)` to promote frequency. If full, evict `freqs[min_freq].front()`, erase its key from `cache`, and pop front. Then reset `min_freq = 1`, append `{key, val}` to `freqs[1]`, and register in `cache`.

### 4. Tactics — what should I reuse elsewhere?

- **Iterator Inlining:** Store `list::iterator` directly inside the lookup hash table to achieve true $\mathcal{O}(1)$ node unlinking via `list::erase(it)`.
- **Lazy `min_freq` Increment:** Never search for the next minimum frequency. Since frequency only increases by 1 on access, `min_freq` can only increment by 1 when the current minimum bucket becomes empty.
- **Eviction via `front()`:** Append newest elements to `back()`; the victim is always deterministically `freqs[min_freq].front()`.

### 5. Mistakes & distinctions — what could go wrong?

- **Zero capacity crash:** If `capacity == 0`, an unguarded `put` dereferences empty `freqs[min_freq]` $\to$ guard with `if (capacity <= 0) return;`.
- **Stale `min_freq` on new insert:** Forgetting to reset `min_freq = 1` when adding a brand new key $\to$ eviction picks the wrong bucket.
- **Iterator invalidation trap:** Using `vector` instead of `list` $\to$ reallocations invalidate stored iterators. `std::list` guarantees iterator stability across node insertions and deletions elsewhere.
- **Wrong tie-breaker:** Evicting from `back()` instead of `front()` violates the secondary LRU constraint.

**Complexity:** $\mathcal{O}(1)$ average time for both `get` and `put` operations. Auxiliary space is $\mathcal{O}(\text{capacity})$ storing at most $N$ entries across `cache` and `freqs`.

**Round 2 / alternative trade-offs:**
- **Tree-based approach:** `std::set` / Balanced BST storing `(freq, timestamp, key)` achieves simpler code but costs $\mathcal{O}(\log N)$ per operation.
- **Redis LFU approach:** Instead of storing complete lists, track a probabilistic logarithmic 8-bit counter with exponential decay over time, consuming only 24 bits of metadata per key.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — bucket promotion, min_freq correctness, and memory layout</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why does `min_freq` only ever increase by 1 during `get()`?** A `get()` access only increments the frequency of *one* specific item from $f$ to $f+1$. It can only empty bucket $f$. If bucket $f$ was `min_freq` and is now empty, the new minimum must be $f+1$ because no items exist below $f$.
2. **Why does a new `put()` unconditionally set `min_freq = 1`?** Every newly inserted key begins with access count 1. Thus, bucket 1 is guaranteed populated, making 1 the new global minimum frequency regardless of prior state.
3. **What is the penalty of `unordered_map` bucket fragmentation?** Dynamic node allocation in `std::list` causes pointer chasing and cache misses. In high-performance systems, an intrusive doubly linked list over a pre-allocated contiguous slab array eliminates heap overhead.
</details>
