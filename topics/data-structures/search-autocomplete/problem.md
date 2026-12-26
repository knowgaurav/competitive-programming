---
title: Design Search Autocomplete System
aliases:
- Search Autocomplete System
- Trie with Top-3 Autocomplete
- LeetCode 642
type: problem
topic: design_data_structure
patterns:
- trie_with_top_k
tags:
- dsa/type/problem
- dsa/topic/design_data_structure
- dsa/pattern/trie_with_top_k
note_read_min: 3
first_learn_min: 40
recall_min: 6
solve_min: 25
estimate_basis: Trie with in-node top-3 cached suggestions and global frequency table
status: unassessed
last_reviewed: null
next_review: null
revision_problem_id: 84d15fc2-2b4d-5ba0-b5cf-315a0b62550e
---

# Design Search Autocomplete System

[Home](../../../Study_Home.md) · [Design Data Structure](../README.md) · [Source](solution.cpp)

**Budgets:** this sheet 3 min · complete review 6 min · first learning 40 min · timed re-solve 25 min.

| Visual guide | Time / Space | Read + trace |
| --- | --- | --- |
| [Trie Top-3 Cache — main](trie-top3-cache.md) | $\mathcal{O}(1)$ / $\mathcal{O}(N \cdot L \cdot K)$ | 4 min |

**Problem in plain English:** Return top 3 historical sentences matching active prefix, ordered by frequency descending, then ASCII ascending. Typing `'#'` completes the sentence, increments frequency, and resets the session.

**Quick pitch — 🧑‍💻 The Real-Talk Pro Answer:** “Subtree DFS per keystroke costs $\mathcal{O}(V+E)$, causing typing lag. Maintain a persistent cursor and cache pre-ranked `top_3` lists in Trie nodes. Keystrokes advance the cursor in $\mathcal{O}(1)$ time and return the cache directly. On `'#'`, insert in $\mathcal{O}(L \cdot K \log K)$ time, updating ancestor caches.”

### 1. Concept — what knowledge applies?

**Prefix Trie with In-Node Top-$K$ Cache:** Shift work from keystrokes to commits by caching pre-sorted top-3 candidates on each prefix node for $\mathcal{O}(1)$ lookups.

### 2. Framework — how do I recognize it?

- Keystroke prefix queries $\to$ Trie with persistent cursor (`curr_node`).
- Sub-10ms latency SLA $\to$ in-node cache avoids subtree DFS.
- Delimiter `'#'` $\to$ session reset and ancestor cache updates.

**Analogies:** 🔍 Google search, 🚗 Uber address auto-fill, 🏢 Meta typeahead, 📦 Amazon product search.

### 3. Form — which reusable solution shape?

Maintain TrieNode (children, top_3), freq table, and cursor state (curr_node, curr_s).

**Key Invariant:** For prefix $P$, `top_3` holds up to 3 sentences, ordered by `freq` desc, then ASCII asc.

**Steps:**
1. **Keystroke ($c \neq \text{'#'}$):** If `curr_node` is null or lacks child $c$, set `curr_node = nullptr`, append $c$, return `{}`. Else advance to `children[c]`, append $c$, return `curr_node->top_3`.
2. **Commit (`'#'`):** Insert `curr_s` with count 1, reset cursor to root and buffer to empty, return `{}`.
3. **Insert:** At each node along $s$, append $s$ to `top_3` if absent, sort by `(freq[s1] == freq[s2] ? s1 < s2 : freq[s1] > freq[s2])`, and pop if size $> 3$.

### 4. Tactics — what should I reuse elsewhere?

- **Persistent Cursor:** Retain `curr_node` across calls to avoid root-to-leaf traversals ($\mathcal{O}(1)$ vs $\mathcal{O}(L)$).
- **Top-$K$ Pruning:** Keep `top_3.size() <= 4`; sorting $\le 4$ items is $\mathcal{O}(1)$ without a heap.
- **Tie-Break Comparator:** `freq[s1] == freq[s2] ? s1 < s2 : freq[s1] > freq[s2]` enforces ASCII order on ties.

### 5. Mistakes & distinctions — what could go wrong?

- **Dead-end typing:** If a branch is missing, set `curr_node = nullptr` but buffer `curr_s` so `'#'` learns the phrase.
- **Inverted tie-breaker:** Reversing comparator violates ASCII ordering on frequency ties.
- **Space character:** Sentences include `' '`; fixed size-26 child arrays crash $\to$ use `unordered_map`.
- **Stale ancestors:** On frequency updates, all ancestor nodes must re-sort cached `top_3`.

**Complexity:** $\mathcal{O}(1)$ average per keystroke query; $\mathcal{O}(L \cdot K \log K) = \mathcal{O}(L)$ on `'#'` commit ($K=3$). Space: $\mathcal{O}(N \cdot L \cdot K)$.

**Round 2 / alternative trade-offs:**
- **Lazy DFS vs Eager Cache:** DFS saves memory but breaches keystroke SLA on short prefixes.
- **Sentence IDs:** Store 32-bit IDs in `top_3` instead of strings to cut memory by >80%.

**Recall check / probing Q&A:**
<details>
<summary>🗣️ Interviewer Asks — eager cache trade-offs, space complexity, and typing past dead-ends</summary>

**🧑‍💻 The Real-Talk Pro Answer:**

1. **Why eager caching over DFS?** Single-letter prefixes have thousands of descendants. DFS breaches latency limits; caching guarantees $\mathcal{O}(1)$ returns.
2. **What happens on an unknown prefix?** `curr_node` becomes `nullptr` and returns `{}` immediately. Buffer `curr_s` accumulates until `'#'` inserts the phrase from root.
3. **How to optimize memory in production?** Replace `vector<string>` with 32-bit integer IDs resolved through a global lookup table.
</details>
