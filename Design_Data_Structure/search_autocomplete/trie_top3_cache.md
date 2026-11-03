---
title: "Search Autocomplete — Trie Top-3 Cache"
aliases:
  - "Search Autocomplete visual guide"
  - "Search Autocomplete notes"
type: approach
topic: design_data_structure
patterns:
  - trie_with_top_k
tags:
  - dsa/type/approach
  - dsa/topic/design_data_structure
  - dsa/pattern/trie_with_top_k
parent_problem: "[[Design_Data_Structure/search_autocomplete/problem]]"
approach: trie_top3_cache
note_read_min: 4
estimate_basis: "3 diagrams tracing in-node top-3 cache architecture, keystroke cursor traversal, and end-of-sentence ancestor promotion"
---

# Search Autocomplete — Trie Top-3 Cache

[Home](../../Study_Home.md) · [Design Data Structure](../../Topics/Design_Data_Structure.md) · [Problem and interview Q&A](./problem.md)

[Source implementation](./solution.cpp) — entry: `AutocompleteSystem::input`

**Read and trace:** about 4 minutes. This is the main revision path.

### Recognition

- **Concept:** Prefix Trie with in-node top-$K$ caching.
- **Framework:** Keystroke prefix query with <10ms SLA $\to$ persistent cursor + cached completions; subtree DFS is too slow.
- **Form:** `TrieNode` with `children` map + in-node `top_3` array, tracked by active cursor `curr_node`.

### Visual trace

**Worked example:** Sentences `"iron"` (5), `"island"` (4), `"ironman"` (3), `"is"` (2). Session: type `'i'`, `'r'`, then commit `'#'` on `"is"`.

#### 1. In-node top-3 cache architecture

![Prefix Trie Architecture: In-Node Top-3 Cache](./assets/autocomplete_architecture.svg)

1. Root branches to Node `'i'`. Its `top_3` pre-stores `["iron", "island", "ironman"]`. `"is"` (freq 2) is dropped (`size > 3`).
2. Node `'i'` branches to Node `'r'` (`top_3 = ["iron", "ironman"]`) and Node `'s'` (`top_3 = ["island", "is"]`).

**Invariant:** Each node's `top_3` is pre-sorted by frequency descending, then ASCII ascending.

#### 2. Keystroke traversal: input('i') then input('r')

![Interactive Keystroke Traversal: Persistent Cursor](./assets/autocomplete_keystroke_traversal.svg)

1. **`input('i')`:** `curr_node` advances from `root` to Node `'i'`, returning `curr_node->top_3` in $\mathcal{O}(1)$ time.
2. **`input('r')`:** `curr_node` advances to Node `'r'`, returning `curr_node->top_3 = ["iron", "ironman"]` in $\mathcal{O}(1)$ time.

**Invariant:** Cursor `curr_node` retains state across calls, turning each keystroke into an $\mathcal{O}(1)$ transition.

#### 3. Sentence commit input('#'): ancestor promotion

![Sentence Commit input('#'): Ancestor Top-3 Promotion](./assets/autocomplete_update_promotion.svg)

1. Delimiter `'#'` terminates `"is"`, incrementing `freq["is"]` from 2 to 5.
2. At ancestor Node `'i'`, `"is"` enters `top_3`. Tie-break with `"iron"` (5) keeps `"iron"` first (`'ir' < 'is'`); `"ironman"` is popped.
3. Cursor resets to `root` and buffer resets to `""`.

**Invariant:** Commit updates $L$ ancestors in $\mathcal{O}(L \cdot K \log K) = \mathcal{O}(L)$ time; lookups stay $\mathcal{O}(1)$.

### Tactics & mistakes

- **Persistent cursor:** Retain `curr_node` across calls; walking from `root` wastes $\mathcal{O}(L)$ time per keystroke.
- **Top-$K$ pruning:** Sort at most 4 items during insert (`top_3.size() <= 4`); sorting $\le 4$ items is $\mathcal{O}(1)$ without a heap.
- **Dead-end safety:** On unknown characters, set `curr_node = nullptr` and return `{}`, but buffer `curr_s` so `'#'` learns the phrase.

**Cost:** $\mathcal{O}(1)$ average per keystroke; $\mathcal{O}(L \cdot K \log K) = \mathcal{O}(L)$ on `'#'` commit ($K=3$). Space: $\mathcal{O}(N \cdot L \cdot K)$.

### 30-second recall

| Prompt | Short answer |
| --- | --- |
| Why store `top_3` in each node? | Enables $\mathcal{O}(1)$ keystroke cache reads, eliminating subtree DFS latency. |
| What happens on an unknown prefix? | `curr_node` becomes `nullptr` and returns `{}`, but `curr_s` keeps buffering. |
| When is the cache re-sorted? | Only on `'#'` commit along the $L$ ancestor nodes of the completed sentence. |
