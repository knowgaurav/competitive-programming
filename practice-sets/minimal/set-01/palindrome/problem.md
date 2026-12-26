---
title: Palindrome
aliases:
- Palindrome • Strings
type: problem
topic: strings
patterns: []
tags:
- dsa/type/problem
- dsa/topic/strings
revision_problem_id: 4e35607d-74d4-5117-bdf1-8c825287b262
status: unassessed
last_reviewed: null
next_review: null
track: minimal
practice_set: set-01
---

# Valid Palindrome II (At Most One Deletion)

[Study home](../../../../Study_Home.md) · [Strings](../../../../topics/strings/README.md) · [C++ solution](solution.cpp) · [Recursive Check](approaches/recursive-check.cpp)

## 1. Summary & Core Pattern

- **LeetCode**: [680. Valid Palindrome II](https://leetcode.com/problems/valid-palindrome-ii/)
- **Pattern**: Two Pointers (Greedy comparison with single mismatch skip)
- **Goal**: Check if a string can become a palindrome by deleting **at most one** character.

---

## 3. Critical Edge Cases (State Out Loud First!)

- Already a palindrome (0 deletions): Return `true`.
- Single character string (`N=1`): Return `true`.
- Two character string (`N=2`): Return `true` (deleting 1 char leaves 1 char).
- All identical characters (`"aaaa"`): Return `true`.
- Mismatch at edges vs center: Must check both skipping left `st+1` and skipping right `en-1`.

---

## 4. Follow-up Questions (Round 2 Escalations)

- **What if at most $K$ deletions are allowed instead of 1?**
  - Two pointers greedy fails for $K > 1$. Switch to Dynamic Programming / Edit Distance (LCS with reversed string): $O(N^2)$ time or $O(N \cdot K)$ state tree recursion with memoization.
- **Case insensitive & non-alphanumeric characters allowed?**
  - Filter non-alphanumeric chars or skip them dynamically with pointers before mismatch comparison.

---

## 5. Common Interviewer Cross-Questions (Quick Q&A)

**Q: Why doesn't a Naive approach work efficiently?**
> **A:** Naive deletion tests removing each character one by one, giving $N$ strings of length $N-1$, checked in $O(N)$ time $\rightarrow \mathcal{O}(N^2)$ overall. Two Pointers reduces this to $\mathcal{O}(N)$.

**Q: On the first mismatch (`s[i] != s[j]`), why do we only check `check_palindrome(i+1, j)` OR `check_palindrome(i, j-1)`?**
> **A:** Greedily, all characters outside $[i, j]$ were already matched and valid. The first mismatch guarantees that the single deletion MUST be either `s[i]` or `s[j]`. If neither substring is a palindrome, no valid 1-deletion palindrome exists.

**Q: Why not use recursion for every step?**
> **A:** We use simple iterative pointer loops to maintain $\mathcal{O}(1)$ auxiliary space instead of incurring recursion stack overhead.

---

## 6. Alternative Solutions & Trade-offs

### Alternative: Recursive Helper with Deletion Count Parameter
```cpp
bool isValid(string& s, int i, int j, int deletionsLeft) {
    while (i < j) {
        if (s[i] != s[j]) {
            if (deletionsLeft == 0) return false;
            return isValid(s, i + 1, j, deletionsLeft - 1) || 
                   isValid(s, i, j - 1, deletionsLeft - 1);
        }
        i++; j--;
    }
    return true;
}
```

### Quick Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Generalizes to $K$ Deletions? |
| :--- | :--- | :--- | :--- |
| **Two Pointers (`solution.cpp`)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ❌ No (Specific to $K=1$) |
| **Recursive Helper** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ stack depth | 🟢 Yes (Scales to small $K$) |
| **DP / LCS** | $\mathcal{O}(N^2)$ | $\mathcal{O}(N^2)$ or $\mathcal{O}(N)$ | 🟢 Yes (Any $K$) |

---

## 7. Common Bugs & Pitfalls

- ❌ **Checking only one branch**: Only testing `i+1` and forgetting `j-1` on mismatch (e.g., fails for `"abca"` if only `i+1` is checked).
- ❌ **Modifying string in-place**: Creating substring copies `s.substr()` on mismatch inflates space to $O(N)$. Pass index ranges `st, en` instead.

---

## 8. Time & Space Complexity

- **Time Complexity**: $\mathcal{O}(N)$ — at most two linear scans of string parts.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.

**Practice set** · Minimal / Set 01
