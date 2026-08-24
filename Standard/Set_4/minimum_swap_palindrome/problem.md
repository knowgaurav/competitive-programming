# Minimum Swaps to Make Palindrome

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ of lowercase English letters, find the minimum number of adjacent character swaps required to transform $S$ into a palindrome. If no permutation of $S$ can form a palindrome, return `-1`.
- **Core Pattern**: **Two Pointers + Greedy Outside-In Matching (Adjacent Inversion Swapping)**.
  - Check palindrome feasibility: at most one character can have an odd frequency count.
  - Process symmetrically from outer boundaries inwards using two pointers (`low = 0`, `high = N - 1 - low`).
  - For each `S[low]`, search backwards from `high` down to `low` to find its matching partner at `temp`.
  - Shift `S[temp]` to `high` using adjacent swaps, adding `high - temp` to total cost.
  - If `temp == low`, `S[low]` is the unique odd-frequency character belonging in the center; nudge it one step right (`swap(S[low], S[low+1])`, `cost++`) without advancing `low`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Symmetric Hub Fleet Balancing)**: "Uber manages a linear corridor of transit hubs labeled with vehicle classification types. To establish bidirectional symmetric dispatching, operators can swap adjacent vehicles along the line. Determine the minimum adjacent relocations to achieve palindromic symmetry across hubs, or return -1 if impossible."
- 🏢 **Meta (Bidirectional Cache Ring Alignment)**: "Meta's caching tier maintains paired data replicas across opposite ends of a circular memory buffer. To enable efficient mirrored reads, adjacent memory blocks are swapped until the sequence is palindromic. Calculate the minimal adjacent swaps required."
- 🔍 **Google (DNA Palindromic Restriction Site Alignment)**: "Google Health Bioinformatics analyzes gene sequences for palindromic enzyme cleavage sites. Given an unaligned nucleotide sequence, compute the minimum adjacent transpositions necessary to form a valid biological palindrome."
- 📦 **Amazon (Warehouse Dual-Armed Conveyor Sorting)**: "Amazon fulfillment centers utilize dual robotic arms picking items simultaneously from opposite ends of a conveyor. Items must be arranged in palindromic order for balanced picking. Compute the minimum conveyor item shifts to achieve palindrome order."

---

## Key Edge Cases to Speak Out Loud
- **Impossible Palindrome ($> 1$ Odd Frequencies)**: e.g., `"abc"`, `"aabbcde"` $\to$ immediately return `-1`.
- **Already a Palindrome**: e.g., `"racecar"`, `"abba"` $\to$ cost is `0`.
- **Unique Odd Character at Front/Edge**: e.g., `"damam"` $\to$ odd character `'d'` is discovered at `low = 0` with `temp == low`. It must be nudged right step-by-step to defer placing it at the exact center without breaking other pairs.
- **All Identical Characters**: e.g., `"aaaaa"` $\to$ cost is `0`.
- **Alternating Characters**: e.g., `"abab"` $\to$ 1 swap (`"abba"`).
- **Long String with Even Length**: Strings with all even frequencies where no center element exists.

---

## Follow-up Questions (Round 2)
1. **Can we optimize this from $\mathcal{O}(N^2)$ to $\mathcal{O}(N \log N)$?**
   - *Answer*: Yes. Determine the target palindromic permutation by pairing first and last occurrences of each character, assign each character its target final index, and then calculate the number of inversions using a **Binary Indexed Tree (Fenwick Tree)** or Merge Sort in $\mathcal{O}(N \log N)$ time.
2. **What if non-adjacent (arbitrary) swaps are allowed?**
   - *Answer*: Arbitrary swaps can be solved in $\mathcal{O}(N)$ using permutation cycle decomposition: $\text{swaps} = N - (\text{number of disjoint permutation cycles})$.
3. **What if we want to return the lexicographically smallest palindrome reachable in minimum swaps?**
   - *Answer*: When placing outer character pairs, greedily select smaller characters for outer indices among equal-distance choices while tracking transposition costs.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is the greedy outside-in strategy mathematically optimal?**
  - *A*: Fixing the outermost matching character pair first minimizes the total distance traveled by all characters. Any adjacent swap bringing a matching character to the boundary preserves the relative order of all other internal characters, which never increases the cost for inner pairs.
- **Q: Why search backwards from `high` down to `low` instead of from `low` forward to `high`?**
  - *A*: Searching backwards from `high` finds the matching partner closest to `high`, minimizing the number of adjacent swaps (`high - temp`) required to move it to position `high`.
- **Q: Why only nudge the unique odd character by 1 step (`swap(S[low], S[low+1])`) instead of moving it straight to index $N/2$?**
  - *A*: Moving the odd character directly to the center shifts multiple intermediate characters and complicates pointer tracking. Nudging it by 1 step postpones processing until inner pairs are fixed, naturally landing the character in the center with exact minimal cost.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Greedy Two-Pointer Adjacent Swapping ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(1)$ Space - Optimal & Clean)
```cpp
int minSwapsPalindrome(string s) {
    int n = s.length(), low = 0, cost = 0;
    while (low < n / 2) {
        int high = n - low - 1;
        int temp = high;
        while (temp > low && s[temp] != s[low]) temp--;
        if (temp == low) {
            swap(s[low], s[low + 1]);
            cost++;
            continue;
        }
        for (int i = temp; i < high; i++) swap(s[i], s[i + 1]);
        cost += (high - temp);
        low++;
    }
    return cost;
}
```

### Approach 2: Binary Indexed Tree / Fenwick Inversion Count ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
// 1. Assign matching character indices: pair first occurrence with last occurrence.
// 2. Build target array representing desired final permutation indices.
// 3. Count inversions in the target array using BIT / Fenwick Tree in O(N log N).
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
|---|---|---|---|---|
| **Greedy Two-Pointer Simulation** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | Low (~25 lines) | **FAANG Standard**: In-place, clean, easily explained |
| **Fenwick Tree / Inversion Count** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | High | Large scale inputs ($N \ge 10^5$) |
| **BFS / Permutation Graph** | $\mathcal{O}(N!)$ | $\mathcal{O}(N!)$ | Medium | Tiny strings ($N \le 8$) only |

---

## Pitfalls & Code Bugs to Avoid
1. **Forgetting Parity Feasibility Check**: Attempting two-pointer swaps on a string that cannot form a palindrome (e.g. `"abc"`) results in infinite loops or runtime errors. Always check `odd_count <= 1` first.
2. **Incrementing `low` when `temp == low`**: If the odd character is nudged right, do **not** increment `low`; the new character at `S[low]` must be processed in the next loop.
3. **Pure Math Distance without Mutating String**: Merely accumulating distances without actually performing character swaps leads to out-of-sync character indices and incorrect costs.
4. **Wrong Upper Bound in Loop**: Looping `low < N` instead of `low < N / 2` duplicates work and doubles the swap count.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2)$ — Outer loop runs $N/2$ times; inner loop and adjacent swap shifts take at most $\mathcal{O}(N)$ operations.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space (modifying the string in-place with $\mathcal{O}(26)$ frequency tracking).
