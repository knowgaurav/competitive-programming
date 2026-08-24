# Word Break

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ and a dictionary of $N$ valid words, determine if $S$ can be segmented into a space-separated sequence of one or more dictionary words. Return `"Yes"` if possible, else `"No"`.
- **Core Pattern**: **1D Dynamic Programming / Prefix Reachability (with Hash Set or Trie)**.
  - Define `dp[i]` as a boolean indicating whether the prefix $S[0 \dots i-1]$ can be completely segmented into valid dictionary words.
  - State Transition for each $i \in [1, |S|]$:
    $$dp[i] = \bigvee_{j=0}^{i-1} (dp[j] \land (S[j \dots i-1] \in \text{dict}))$$
  - Base case: `dp[0] = true` (empty prefix is trivially valid).
  - Can be solved iteratively using 1D DP or recursively using memoized interval search (`helper(L, R)`).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Ride Query & Landmark Tokenization)**: "Uber's rider pickup geocoding service receives continuous unspaced location search strings (e.g. `'grandcentralterminalnewyork'`). Given a dictionary of verified gazetteer location keywords, determine if the query string can be cleanly segmented into recognized road/landmark tokens."
- 🏢 **Meta (Hashtag & Composite Search Parsing)**: "Meta's search bar parses concatenated campaign hashtags (e.g., `'#summertechsummit2026'`). Given a lexicon dictionary of verified topic keywords, verify if the hashtag can be partitioned into valid dictionary entities."
- 🔍 **Google (Search Query Spell-Correction & Word Splitting)**: "Google Search receives merged query text lacking spaces (e.g., `'peanutbutterjelly'`). Determine whether the entire character sequence can be parsed into existing dictionary words before passing it to ranking models."
- 📦 **Amazon (Warehouse ASIN & Category Barcode Tokenizer)**: "Amazon Fulfillment Center automated barcode scanners read concatenated department-category codes without delimiters. Validate whether the barcode sequence can be completely decomposed into known SKU category prefixes."

---

## Key Edge Cases to Speak Out Loud
- **Empty String**: $S = \text{""} \to$ Vacuously segmentable (`true`), though typical constraints enforce $|S| \ge 1$.
- **Entire String in Dictionary**: $S \in \text{dict} \to$ Immediate `true` without needing internal cuts.
- **Single Character Mismatch**: String contains a letter absent from all dictionary words $\to$ Immediate `false`.
- **Backtracking Trap (Branching Explosion without DP)**: $S = \text{"aaaaaab"}$, $\text{dict} = \{\text{"a"}, \text{"aa"}, \text{"aaa"}\} \to$ Naive recursion branches $\mathcal{O}(2^{|S|})$ times, causing TLE.
- **Word Reusability**: Words from the dictionary can be reused unlimited times (e.g., $S = \text{"applepenapple"}$, $\text{dict} = \{\text{"apple"}, \text{"pen"}\}$).
- **Max Word Length Constraint**: If the longest dictionary word has length $M$, inner loop cut point $j$ only needs to check $j \ge i - M$.

---

## Follow-up Questions (Round 2)
1. **Word Break II (Reconstruct and return all possible sentences)**:
   - *Answer*: Use DFS / Backtracking with memoization (`unordered_map<int, vector<string>>` mapping suffix start indices to list of sentences).
2. **Word Break with Minimum Number of Words or Minimum Penalty**:
   - *Answer*: Change state from boolean to integer: `dp[i] = min(dp[j] + 1)` for $j < i$ with $S[j \dots i-1] \in \text{dict}$.
3. **Massive Dictionary ($10^6$ words) and Very Long Strings**:
   - *Answer*: Construct a **Trie** from the dictionary. For every reachable index $i$ where `dp[i] == true`, step through the Trie character-by-character from $S[i]$ forward. When a word terminal node is hit at $i + len$, set `dp[i + len] = true`. This removes repeated substring hash computation.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is 1D DP ($\mathcal{O}(|S|)$ space) preferred over 2D Interval DP `dp[L][R]` ($\mathcal{O}(|S|^2)$ space)?**
  - *A*: 1D DP only evaluates valid prefix cuts starting from $0$. 2D interval DP computes arbitrary sub-ranges $S[L \dots R]$ that may never be part of any valid left-to-right segmentation, incurring redundant $\mathcal{O}(|S|^3)$ substring extraction and hashing overhead.
- **Q: How does pruning by maximum word length improve complexity?**
  - *A*: By calculating $M = \max_{w \in \text{dict}} |w|$, the inner search only considers $j \in [\max(0, i - M), i - 1]$. The time complexity reduces from $\mathcal{O}(|S|^2)$ to $\mathcal{O}(|S| \cdot M)$, which is strictly linear $\mathcal{O}(|S|)$ when $M \ll |S|$.
- **Q: Why use `unordered_set` instead of `std::set` in C++?**
  - *A*: `unordered_set` provides average $\mathcal{O}(L)$ lookup time via hashing (where $L$ is word length), whereas `std::set` (Red-Black Tree) takes $\mathcal{O}(L \log |\text{dict}|)$ due to string comparisons at each tree level.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 1D Dynamic Programming with Hash Set ($\mathcal{O}(|S|^2)$ - Optimal & Standard)
```cpp
bool wordBreak1D(const string& s, const vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.length();
    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}
```

### Approach 2: Trie + 1D DP ($\mathcal{O}(|S| \cdot M + \sum |word|)$ - Best for Large Dictionaries)
```cpp
struct TrieNode {
    bool is_end = false;
    TrieNode* child[26] = {nullptr};
};

bool wordBreakTrie(const string& s, const vector<string>& wordDict) {
    TrieNode* root = new TrieNode();
    for (const string& w : wordDict) {
        TrieNode* curr = root;
        for (char c : w) {
            if (!curr->child[c - 'a']) curr->child[c - 'a'] = new TrieNode();
            curr = curr->child[c - 'a'];
        }
        curr->is_end = true;
    }

    int n = s.length();
    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 0; i < n; i++) {
        if (!dp[i]) continue;
        TrieNode* curr = root;
        for (int j = i; j < n; j++) {
            if (!curr->child[s[j] - 'a']) break;
            curr = curr->child[s[j] - 'a'];
            if (curr->is_end) dp[j + 1] = true;
        }
    }
    return dp[n];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Pruning Efficiency | Best Use Case |
|---|---|---|---|---|
| **1D DP + Hash Set** | $\mathcal{O}(\|S\|^2 \cdot L)$ | $\mathcal{O}(\|S\| + \text{dict})$ | With $M = \max \|w\| \to \mathcal{O}(\|S\| \cdot M)$ | **FAANG Standard**: Shortest code, intuitive |
| **1D DP + Trie** | $\mathcal{O}(\|S\| \cdot M + \text{Trie})$ | $\mathcal{O}(\text{Trie})$ | High (stops immediately on missing prefix) | Large dictionaries ($N \ge 10^5$) |
| **2D Interval Memoization** | $\mathcal{O}(\|S\|^3)$ | $\mathcal{O}(\|S\|^2)$ | Low | General grammar parsing / CYK variants |
| **Naive Backtracking** | $\mathcal{O}(2^{\|S\|})$ | $\mathcal{O}(\|S\|)$ stack | None | Unusable without memoization |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Base Case (`dp[0] = true`)**: Forgetting to set `dp[0] = true` leaves all prefix match transitions disabled, returning `false` on all inputs.
2. **`substr` Index vs Length Confusion**: In C++, `s.substr(start, length)` takes string length, not end index. Writing `s.substr(j, i)` extracts $i$ characters rather than $i - j$.
3. **Passing Dictionaries by Value**: Passing `set<string>` or large strings by value inside recursive helper functions incurs heavy memory allocation and $\mathcal{O}(N)$ copying per call.
4. **Inefficient `std::set` Lookup**: Using `std::set<string>` adds an extra $\mathcal{O}(\log |\text{dict}|)$ factor compared to `std::unordered_set<string>`.

---

## Time & Space Complexity
- **Time Complexity**:
  - Standard 1D DP: $\mathcal{O}(|S|^2 \cdot L_{avg})$ where $L_{avg}$ is average word length for substring hashing.
  - With Max Word Length Pruning $M$: $\mathcal{O}(|S| \cdot M \cdot L_{avg})$.
  - Trie-based 1D DP: $\mathcal{O}(|S| \cdot M + \sum |w|)$ where transitions are $\mathcal{O}(1)$.
- **Space Complexity**: $\mathcal{O}(|S| + \sum |w|)$ auxiliary space for the DP array and the dictionary hash set / Trie.
