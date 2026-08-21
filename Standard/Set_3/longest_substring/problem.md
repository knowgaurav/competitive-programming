# Longest Substring with At Most K Bad Characters

## 1. Problem Summary & Core Pattern

Given a string $S$ of length $N$, an integer $K$, and a 26-character binary mask $C$ (where $C[i] = '1'$ indicates that character $(char)('a'+i)$ is "good" and $'0'$ indicates it is "bad"), find the length of the longest contiguous substring of $S$ that contains at most $K$ bad characters. **Core pattern: Sliding Window / Two Pointers (Dynamic Expansion & Contraction)** — expand the right endpoint to include characters while maintaining a count of bad characters, and contract the left endpoint whenever the count exceeds $K$.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"A driver GPS trajectory log is represented as a sequence of road segment condition codes. Certain segment types are flagged as 'degraded' (heavy traffic, construction, potholes) based on a 26-element type mask. Find the maximum length of a continuous trip segment that contains at most $K$ degraded road segments."*
- 🏢 **Meta**: *"A content moderation pipeline scans comments for flagged/toxic character tokens based on a dictionary blacklist bitmask. Find the length of the longest clean sub-comment that contains at most $K$ censored tokens before the automated review filter triggers."*
- 🔍 **Google**: *"In Google Search query parsing, characters are classified as standard vs special operator symbols based on an alphabet configuration table. Find the maximum length of a query phrase that contains at most $K$ special characters for sub-token optimization."*
- 📦 **Amazon**: *"An automated optical barcode scanner reads strings of serialized product batch identifiers. Characters with low optical confidence are marked as 'bad' using a quality mask. Find the longest consecutive product code substring that has at most $K$ low-confidence readings."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$K = 0$**: No bad characters allowed $\to$ find the longest contiguous substring made purely of "good" characters.
- **$K \ge N$ (or $K \ge \text{total bad chars in } S$)**: Every character can be included $\to$ returns full length $N$.
- **All Characters in $S$ are Bad & $K = 0$**: Every single character violates constraint $\to$ returns $0$.
- **All Characters in $S$ are Good**: Condition is never violated $\to$ returns $N$.
- **Single Character String ($N = 1$)**: Returns $1$ if $K \ge 1$ or if the single character is good; returns $0$ if it is bad and $K = 0$.
- **26-Length Binary Mask Mapping**: The character is indexed via `idx = S[i] - 'a'`. Ensure valid bounds within $[0, 25]$.

---

## 4. Follow-up Questions (Round 2)

1. **Count Distinct Substrings with At Most $K$ Bad Characters (Codeforces 271D)**: *"Instead of finding the maximum length, count the total number of unique/distinct substrings with at most $K$ bad characters."*
   > Traverse all starting positions $i \in [0, N-1]$ and insert characters into a **Trie** or use **Rolling Hash (Double Hash / Rabin-Karp)** while tracking bad characters. Each newly created node/hash represents a unique valid substring in $O(N^2)$ time.
2. **Total Count of All Valid Substrings (Non-Distinct)**: *"Count the total number of contiguous substrings having at most $K$ bad characters."*
   > When the sliding window $[start, end]$ is valid, all substrings ending at $end$ starting from any index in $[start, end]$ are valid. Add $(end - start + 1)$ to total sum at each step in $O(N)$ time.
3. **Exact $K$ Bad Characters**: *"How to count substrings having exactly $K$ bad characters?"*
   > Use the reduction principle: $\text{countExact}(K) = \text{countAtMost}(K) - \text{countAtMost}(K - 1)$.
4. **Arbitrary Alphabet / Full Unicode**: *"What if the character set is extended ASCII or full Unicode rather than lowercase English 'a'-'z'?"*
   > Replace the fixed 26-character mask with an `unordered_set<char>` or direct boolean hash array.

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why is the time complexity $O(N)$ and not $O(N^2)$ despite the nested `while` loop?**
> Both `start` and `end` pointers only move from left to right and never move backwards. In the worst case, `end` moves $N$ times and `start` moves at most $N$ times. Each character enters the window once and exits at most once, bounding total operations to $2N = O(N)$ steps.

**Q: Can we optimize the inner while loop to achieve an even faster non-shrinking window?**
> Yes! If we only seek the maximum length, we don't need to shrink the window below its current maximum. Replacing the inner `while` with a single `if (bad_count > K)` shift (`start++`, decrement count if removed char was bad) ensures the window size never decreases. The final answer is simply $N - start$.

**Q: How does this problem relate to LeetCode 1004 (Max Consecutive Ones III) and LeetCode 424?**
> They share the identical Sliding Window template: expand `end`, update window state invariant, shrink `start` until invariant holds, update max answer. Here, the condition is `bad_count <= K`.

**Q: Why not use Binary Search on Answer?**
> Binary Search on window length $L \in [1, N]$ with a fixed-size sliding window of size $L$ takes $O(N \log N)$ time. Two pointers is strictly optimal at $O(N)$ time with simpler code and $O(1)$ space.

---

## 6. Alternative Solutions & Trade-off Table

### A. Standard Sliding Window (Optimal — Current Approach)

```cpp
int start = 0, end = 0, count = 0, res = 0;
while (end < N) {
    if (C[S[end] - 'a'] == '0') count++;
    while (count > K && start <= end) {
        if (C[S[start] - 'a'] == '0') count--;
        start++;
    }
    res = max(res, end - start + 1);
    end++;
}
return res;
```

### B. Non-Shrinking Sliding Window

```cpp
int start = 0, count = 0;
for (int end = 0; end < N; end++) {
    if (C[S[end] - 'a'] == '0') count++;
    if (count > K) {
        if (C[S[start] - 'a'] == '0') count--;
        start++;
    }
}
return N - start;
```

### C. Prefix Sums + Binary Search ($O(N \log N)$)

```cpp
vector<int> pref(N + 1, 0);
for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + (C[S[i] - 'a'] == '0');
int res = 0;
for (int i = 0; i < N; i++) {
    // Binary search for largest j where pref[j+1] - pref[i] <= K
    auto it = upper_bound(pref.begin() + i + 1, pref.end(), pref[i] + K);
    int j = (it - pref.begin()) - 1;
    res = max(res, j - i);
}
return res;
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Code Simplicity | Best Use Case |
|---|---|---|---|---|
| **Standard Sliding Window** | $O(N)$ | $O(1)$ | High | Standard interviews, very intuitive |
| **Non-Shrinking Window** | $O(N)$ | $O(1)$ | Very High | Competitive programming speed |
| **Prefix Sum + Binary Search** | $O(N \log N)$ | $O(N)$ | Moderate | Parallel/multithreaded queries |
| **Brute Force ($O(N^2)$)** | $O(N^2)$ | $O(1)$ | Trivial | $N \le 1000$ |

---

## 7. Bugs & Pitfalls to Avoid

- **Updating Result Before Shrinking**: Updating `res = max(res, end - start + 1)` before the `while (count > K)` loop includes invalid windows.
- **Incorrect Decrement on Left Pointer**: Forgetting to check `if (C[S[start] - 'a'] == '0')` when advancing `start++`, which leaves `count` artificially high.
- **Missing `start <= end` Guard**: In edge cases where $K = 0$ and all characters are bad, `start` could potentially surpass `end + 1`.
- **Character Offset Bugs**: Forgetting `- 'a'` when indexing into `C`, causing out-of-bounds string accesses.

---

## 8. Time & Space Complexity

- **Time Complexity**: **$O(N)$** — Single pass over string $S$ where `end` pointer advances $N$ times and `start` pointer advances at most $N$ times.
- **Auxiliary Space**: **$O(1)$** — Constant memory using only scalar index pointers and integer counters.
