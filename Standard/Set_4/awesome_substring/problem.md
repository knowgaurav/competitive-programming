# Find Longest Awesome Substring

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ consisting of digits `'0'` to `'9'`, return the maximum length of a non-empty substring that can be rearranged into a palindrome (defined as an "awesome" substring).
- **Core Pattern**: **Bitmask Prefix Parity + Earliest-Index Lookup (XOR Parity States)**.
  - A substring $S[j+1 \dots i]$ can form a palindrome if and only if at most one digit in the substring appears an odd number of times.
  - Track the cumulative frequency parity of all 10 digits as a 10-bit integer mask ($0 \le mask < 2^{10} = 1024$), where bit $d$ is toggled via `mask ^= (1 << digit)`.
  - Substring parity mask is given by $mask_i \oplus mask_j$.
  - For each current prefix mask $mask_i$, maximize $(i - j)$ by checking the earliest index $j$ where:
    1. **All even frequencies (0 odd)**: $mask_j = mask_i$
    2. **Exactly one odd frequency**: $mask_j = mask_i \oplus (1 \ll d)$ for all $d \in [0, 9]$.
  - Store only the **first occurrence** of each mask in `first_seen` (initialized with `first_seen[0] = -1`).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Symmetric GPS Telemetry Window Maximization)**: "An Uber autonomous driving logger produces a sequential stream of 10 telemetry sensor codes ('0'-'9'). System safety tests require finding the longest continuous sensor recording window whose events can be symmetrically balanced (palindromic log reconstruction). Compute the maximum valid duration."
- 🏢 **Meta (Feed Interaction Symmetry Burst Detection)**: "Meta's user engagement pipeline monitors sessions characterized by 10 action types. Detect the longest continuous session segment where user action frequencies can be symmetrically balanced with at most one central pivot action."
- 🔍 **Google (Genomic Signal Parity Substring Analysis)**: "Google DeepMind's basecaller analyzes 10-state neural quantizations across DNA sequences. Identify the longest contiguous segment where nucleotide state counts satisfy single-pivot palindromic parity."
- 📦 **Amazon (Warehouse Dual-Armed Conveyor Sorting Window)**: "Amazon Robotics conveyor sorter tags parcels with destination cluster IDs 0-9. Find the largest continuous batch of packages that can be balanced evenly onto dual picking bins with at most one central unshared package."

---

## Key Edge Cases to Speak Out Loud
- **Single Character String (`N = 1`)**: Any single character string is trivially awesome $\to$ return `1`.
- **All Same Characters**: e.g., `"88888"` $\to$ entire string is awesome (length $5$).
- **No Repeated Characters**: e.g., `"12345"` $\to$ no two matching digits exist; maximum awesome substring is any single character (length $1$).
- **Whole String is Awesome**: e.g., `"3242415"` contains `"24241"` (can be arranged as `"24142"`) $\to$ return `5`.
- **Base Case ($S[0 \dots i]$ is valid from start)**: Setting `first_seen[0] = -1` allows substrings starting at index 0 to correctly evaluate length $i - (-1) = i + 1$.

---

## Follow-up Questions (Round 2)
1. **What if the string consists of 26 lowercase English letters (`'a'` to `'z'`)?**
   - *Answer*: Mask size becomes $2^{26} \approx 6.7 \times 10^7$. A direct table requires $\sim 268\text{ MB}$, or use `unordered_map<int, int>`. For each index, check the current mask and $26$ bit-flip variations in $\mathcal{O}(26 \cdot N)$ time.
2. **What if we need to Count the Total Number of Awesome Substrings instead of the Longest?**
   - *Answer*: Maintain a frequency map `count_map[mask]`. For each prefix mask $mask_i$, add `count_map[mask_i]` and $\sum_{d=0}^9 \text{count\_map}[mask_i \oplus (1 \ll d)]$ to the total count, then increment `count_map[mask_i]++`.
3. **How do you return the actual Substring indices $[L, R]$?**
   - *Answer*: Maintain $(best\_L, best\_R)$ and update them whenever a strictly greater length $i - \text{first\_seen}[target]$ is encountered.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why store only the FIRST occurrence of each mask, never overwriting it?**
  - *A*: Substring length is calculated as $i - j$. To maximize this length for the current right endpoint $i$, we want the left endpoint $j$ to be as small as possible (the earliest appearance of that state). Overwriting $j$ with later indices reduces window size.
- **Q: Why does XOR ($\oplus$) correctly capture character parity?**
  - *A*: XOR toggles a bit between 0 (even count) and 1 (odd count). The parity difference between prefix $0 \dots i$ and prefix $0 \dots j$ is precisely $mask_i \oplus mask_j$. If the result is 0 or a power of 2 ($1 \ll d$), the substring in between has at most one odd-frequency character.
- **Q: How does a flat array `vector<int> first_seen(1024, -2)` compare to `unordered_map`?**
  - *A*: With only $2^{10} = 1024$ possible states, a flat array avoids dynamic heap allocations, hash collisions, and hash table lookups, achieving $\mathcal{O}(1)$ direct cache-friendly memory access.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Flat Array Bitmask State DP ($\mathcal{O}(10 \cdot N)$ Time, $\mathcal{O}(1024)$ Space - Optimal & Fastest)
```cpp
int longestAwesomeArray(const string& s) {
    vector<int> first_seen(1024, -2);
    first_seen[0] = -1;
    int mask = 0, max_len = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        mask ^= (1 << (s[i] - '0'));
        if (first_seen[mask] != -2) {
            max_len = max(max_len, i - first_seen[mask]);
        }
        for (int d = 0; d < 10; d++) {
            int target = mask ^ (1 << d);
            if (first_seen[target] != -2) {
                max_len = max(max_len, i - first_seen[target]);
            }
        }
        if (first_seen[mask] == -2) {
            first_seen[mask] = i;
        }
    }
    return max_len;
}
```

### Approach 2: Hash Map Bitmask State DP (`unordered_map`)
```cpp
int longestAwesomeMap(const string& s) {
    unordered_map<int, int> first_seen;
    first_seen[0] = -1;
    int mask = 0, max_len = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        mask ^= (1 << (s[i] - '0'));
        if (first_seen.count(mask)) max_len = max(max_len, i - first_seen[mask]);
        for (int d = 0; d < 10; d++) {
            int target = mask ^ (1 << d);
            if (first_seen.count(target)) max_len = max(max_len, i - first_seen[target]);
        }
        if (!first_seen.count(mask)) first_seen[mask] = i;
    }
    return max_len;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Hash Overhead | Best Use Case |
|---|---|---|---|---|
| **Flat Array Bitmask DP** | $\mathcal{O}(10 \cdot N)$ | $\mathcal{O}(1024) = \mathcal{O}(1)$ | None (direct indexed) | **FAANG Standard**: Maximum speed, cache-friendly |
| **Hash Map Bitmask DP** | $\mathcal{O}(10 \cdot N)$ | $\mathcal{O}(\min(N, 1024))$ | Hash collisions possible | General / dynamic state alphabets |
| **Brute Force Substrings** | $\mathcal{O}(10 \cdot N^2)$ | $\mathcal{O}(10)$ | None | $N \le 100$ sanity testing only |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing `first_seen[0] = -1` Initialization**: Without this, awesome prefixes starting at index 0 ($S[0 \dots i]$) cannot match against the empty prefix base state.
2. **Updating Existing `first_seen` Keys**: Writing `first_seen[mask] = i` unconditionally overwrites earlier occurrences, shrinking the maximum substring length.
3. **Skipping Digit Bit-Flips**: Forgetting any digit $d \in [0, 9]$ in the 1-odd parity check loop misses valid odd-length palindromic substrings.
4. **Brute Force Iteration**: Checking all $\mathcal{O}(N^2)$ substrings takes $\mathcal{O}(N^2)$ time, which will TLE on $N = 10^5$.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(10 \cdot N) = \mathcal{O}(N)$ — For each of the $N$ characters, we perform 1 exact lookup and 10 bit-flipped mask lookups.
- **Space Complexity**: $\mathcal{O}(2^{10}) = \mathcal{O}(1024) = \mathcal{O}(1)$ auxiliary space for tracking state indices across all possible 10-bit bitmasks.
