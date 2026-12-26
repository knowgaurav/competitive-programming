---
title: "Trie with Top-K Caching"
aliases:
  - "Trie with Top-K Ranking"
  - "Prefix Tree with In-Node Cache"
type: pattern
topic: design_data_structure
patterns:
  - trie_with_top_k
tags:
  - dsa/type/pattern
  - dsa/topic/design_data_structure
  - dsa/pattern/trie_with_top_k
note_read_min: 2
estimate_basis: "Trie nodes storing pre-ranked top-K completions for instant O(1) prefix queries"
---

# Trie with Top-K Caching

[Home](../Study_Home.md) · [Design Data Structure](../topics/data-structures/README.md)

**Read:** 2 minutes. When interactive keystroke prefix queries demand instantaneous responses:
1. **In-Node Top-$K$ Cache:** Store a pre-sorted list of the top-$K$ completions directly on each Trie node along the prefix path.
2. **Persistent Traversal Cursor:** Maintain an active `curr_node` pointer across consecutive keystrokes, avoiding repeated traversals from `root`.
3. **Eager Update on Commit:** Update and re-sort the top-$K$ candidate list on ancestor nodes only when a query finishes or its frequency changes.

| Problem | Decision to remember |
| --- | --- |
| [Search Autocomplete System](../topics/data-structures/search-autocomplete/problem.md) | Cache pre-sorted top 3 sentences per Trie node; advance cursor on keystroke and commit on `'#'`. |

Cost: $\mathcal{O}(1)$ average lookup per keystroke, $\mathcal{O}(L \cdot K \log K)$ per commit, $\mathcal{O}(N \cdot L \cdot K)$ auxiliary space.
