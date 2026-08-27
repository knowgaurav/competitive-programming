# Good Substring Count (Substrings with Equal Character Frequency)

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ of lowercase English letters, count the total number of non-empty substrings in which all distinct characters present appear with the exact same frequency.
- **Core Pattern**: **Frequency Array / Prefix Counting with Sliding Property**.
  - A substring $S[i \dots j]$ is valid ("good") if for every character $c$ present in $S[i \dots j]$, $\text{freq}[c] = K$ for some constant integer $K \ge 1$.
  - **Equivalence Condition**: If a substring of length $L = j - i + 1$ contains $D$ distinct characters, it is "good" if and only if every present character appears exactly $L / D$ times (or equivalently, $\text{distinct\_count} \times \text{max\_freq} = L$).

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Dispatch Service Tier Trip Balancing)**: "Uber's platform monitors ride event logs across different vehicle tiers (e.g., `'u'` for UberX, `'x'` for UberXL, `'b'` for Black, `'c'` for Comfort). An operational window is considered 'balanced' if every active vehicle tier in that window served the exact same number of completed trips. Given the full sequential event log, count the number of balanced continuous time windows."
- 🏢 **Meta (Feed Post Reaction Symmetry Audit)**: "Meta's creator analytics tracks stream events for reactions (e.g., `'l'` for like, `'h'` for heart, `'s'` for share). An engagement window is 'symmetrical' if every distinct reaction type recorded within the interval occurred with identical frequency. Count how many continuous subsegments of engagement events achieve perfect symmetry."
- 🔍 **Google (Distributed Cluster Heartbeat Pulse Symmetry)**: "Google Cloud Borg receives a sequence of pulse signals from distributed worker groups identified by letter IDs. An execution slice is 'harmonic' if all participating worker groups emitted the exact same number of heartbeats. Find the total number of harmonic execution slices in the trace log."
- 📦 **Amazon (Conveyor Belt Multi-Category Picking Batches)**: "Amazon Fulfillment center automated robotic arms scan sequential item barcodes. A packaging interval is valid for equal-ratio bundling if every distinct product category picked within that segment is present in equal amounts. Determine the total count of valid contiguous picking segments."

---

## Key Edge Cases to Speak Out Loud
- **Single Character Substrings ($L = 1$)**: Every single-character substring has 1 distinct character with count 1, so all $N$ single characters are always valid.
- **Uniform String (e.g., `"aaaa"`)**: All characters are identical. Every substring has $D = 1$ and equal frequency, yielding $\frac{N(N+1)}{2}$ good substrings.
- **All Unique Characters (e.g., `"abcdef"`)**: Every substring contains unique characters ($F = 1$), meaning every substring is good $\to \frac{N(N+1)}{2}$.
- **Alternating Characters (e.g., `"abab"`)**: Valid substrings are `"a"`, `"b"`, `"a"`, `"b"`, `"ab"`, `"ba"`, `"abab"` (total 7). Odd-length multi-character substrings like `"aba"` fail because `'a': 2, 'b': 1`.
- **Large Result Overflow**: For $N = 10^5$, maximum result is $\frac{10^5 \times 10^5}{2} = 5 \times 10^9$, which exceeds 32-bit signed integer (`int32`). Use 64-bit integers (`long long` in C++ / `int64`).

---

## Follow-up Questions (Round 2)
1. **Can we optimize the check from $\mathcal{O}(\Sigma)$ to $\mathcal{O}(1)$ for each substring extension?**
   - *Answer*: Yes. While extending $j$ from $i$, track `distinct_count` and `max_freq`. Because the total number of characters is $L = j - i + 1$, all present characters have equal frequency if and only if $\text{distinct\_count} \times \text{max\_freq} == L$. This eliminates the 26-character loop entirely, bringing execution time down from $\mathcal{O}(N^2 \cdot \Sigma)$ to pure $\mathcal{O}(N^2)$.
2. **What if the alphabet size $\Sigma$ is large (e.g., general ASCII or integer IDs)?**
   - *Answer*: The condition $\text{distinct\_count} \times \text{max\_freq} == L$ still holds in $\mathcal{O}(1)$ per step using an `unordered_map` or frequency array over unique IDs.
3. **Can we solve this using fixed-length sliding windows for each possible $(D, F)$ pair?**
   - *Answer*: For a fixed number of distinct characters $D \in [1, 26]$ and fixed frequency $F \in [1, \lfloor N/D \rfloor]$, the required window length is fixed at $L = D \times F$. Sliding a window of size $L$ takes $\mathcal{O}(N)$. Total work is $\sum_{D=1}^{26} \sum_{F=1}^{N/D} N = N \sum_{D=1}^{26} \frac{N}{D} \approx 3.85 N^2$.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why does $\text{distinct\_count} \times \text{max\_freq} == L$ guarantee that EVERY character has frequency equal to $\text{max\_freq}$?**
  - *A*: The sum of frequencies of all $D$ distinct characters is exactly $L$. Since no character frequency can exceed $\text{max\_freq}$, the maximum possible sum of frequencies across $D$ characters is $D \times \text{max\_freq}$. If $D \times \text{max\_freq} == L$, no character can have frequency strictly less than $\text{max\_freq}$ (otherwise the sum would be $< L$, contradiction). Thus, all $D$ characters must have frequency equal to $\text{max\_freq}$.
- **Q: Why is standard Two-Pointers / Sliding Window not directly applicable for arbitrary target length?**
  - *A*: The property "all non-zero frequencies are equal" is non-monotonic. Adding a character can make an invalid substring valid (e.g., `"aab"` $\to$ `"aabb"`) or a valid substring invalid (e.g., `"ab"` $\to$ `"aba"`). Hence, a single shrinking window pointer cannot find all valid windows without fixing either length $L$, distinct count $D$, or frequency $F$.
- **Q: What is the benefit of fixing the starting index $i$ vs. fixing the window length $L$?**
  - *A*: Fixing starting index $i$ and expanding $j$ requires only one pass for each $i$, incrementally maintaining counts in $\mathcal{O}(1)$ per character. It needs no window shrinkage or duplicate maintenance.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Incremental Frequency with $\mathcal{O}(1)$ Mathematical Check ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(\Sigma)$ Space - Optimal)
```cpp
long long countGoodSubstringsOptimal(const string& s) {
    int n = s.length();
    long long count = 0;

    for (int i = 0; i < n; i++) {
        int freq[26] = {0};
        int distinct = 0;
        int max_freq = 0;

        for (int j = i; j < n; j++) {
            int c = s[j] - 'a';
            if (freq[c] == 0) distinct++;
            freq[c]++;
            if (freq[c] > max_freq) max_freq = freq[c];

            int len = j - i + 1;
            // Math Invariant: distinct * max_freq == len guarantees all present counts == max_freq
            if (distinct * max_freq == len) {
                count++;
            }
        }
    }
    return count;
}
```

### Approach 2: Baseline Simulation with Full Alphabet Scan ($\mathcal{O}(N^2 \cdot \Sigma)$ Time, $\mathcal{O}(\Sigma)$ Space)
```cpp
bool isGood(const int freq[26]) {
    int target = -1;
    for (int c = 0; c < 26; c++) {
        if (freq[c] > 0) {
            if (target == -1) target = freq[c];
            else if (freq[c] != target) return false;
        }
    }
    return true;
}

long long countGoodSubstringsBaseline(const string& s) {
    int n = s.length();
    long long count = 0;
    for (int i = 0; i < n; i++) {
        int freq[26] = {0};
        for (int j = i; j < n; j++) {
            freq[s[j] - 'a']++;
            if (isGood(freq)) count++;
        }
    }
    return count;
}
```

### Approach 3: Fixed-Length Sliding Window ($\mathcal{O}(N^2)$ Time, $\mathcal{O}(\Sigma)$ Space)
```cpp
long long countGoodSubstringsFixedWindow(const string& s) {
    int n = s.length();
    long long count = 0;

    for (int len = 1; len <= n; len++) {
        int freq[26] = {0};
        int distinct = 0;
        int max_f = 0;

        auto add = [&](char ch) {
            int c = ch - 'a';
            if (++freq[c] == 1) distinct++;
        };
        auto remove = [&](char ch) {
            int c = ch - 'a';
            if (--freq[c] == 0) distinct--;
        };

        for (int i = 0; i < len; i++) add(s[i]);
        
        for (int i = 0; i <= n - len; i++) {
            if (i > 0) {
                remove(s[i - 1]);
                add(s[i + len - 1]);
            }
            if (len % distinct == 0) {
                int target = len / distinct;
                bool valid = true;
                for (int c = 0; c < 26; c++) {
                    if (freq[c] > 0 && freq[c] != target) {
                        valid = false;
                        break;
                    }
                }
                if (valid) count++;
            }
        }
    }
    return count;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Inner Loop Cost | Best Use Case |
|---|---|---|---|---|
| **Incremental $\mathcal{O}(1)$ Math Check** | $\mathcal{O}(N^2)$ | $\mathcal{O}(\Sigma)$ | $\mathcal{O}(1)$ arithmetic | **Interview Recommended**: Cleanest, fastest |
| **Baseline 26-Scan** | $\mathcal{O}(N^2 \cdot \Sigma)$ | $\mathcal{O}(\Sigma)$ | $\mathcal{O}(26)$ loop | Quick brute force / proof-of-concept |
| **Fixed-Length Sliding Window** | $\mathcal{O}(N^2 \cdot \Sigma)$ | $\mathcal{O}(\Sigma)$ | $\mathcal{O}(\Sigma)$ validation | When length constraints or streaming bounds apply |

---

## Pitfalls & Code Bugs to Avoid
1. **Iterating 26 times inside inner loop**: Doing 26 operations for every $(i, j)$ pair is $\approx 26 \times \frac{N^2}{2} \approx 13 N^2$ operations; replacing with `distinct * max_freq == len` runs $\approx 13\times$ faster.
2. **32-Bit Integer Overflow for Result**: `res` must be `long long` because total valid substrings can reach $\frac{N(N+1)}{2} \approx 5 \times 10^9$ for strings with all identical characters.
3. **Reallocating vector in inner loops**: Avoid `vector<int> freq(26, 0)` allocation inside hot loops; use fixed-size stack arrays `int freq[26] = {0}`.
4. **Incorrect Equality Condition**: Checking only `freq[c] == max_freq` without verifying `distinct * max_freq == len` can miss characters with lower non-zero counts.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N^2)$ using the $\mathcal{O}(1)$ invariant validation ($\mathcal{O}(N^2 \cdot \Sigma)$ for full alphabet scan), where $N$ is string length and $\Sigma = 26$.
- **Space Complexity**: $\mathcal{O}(\Sigma)$ auxiliary space (26 entries for lowercase English letters).
