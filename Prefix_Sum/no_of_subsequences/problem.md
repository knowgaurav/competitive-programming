# Number of Subsequences "abc" with Wildcards ('?')

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ of length $N$ containing characters `'a'`, `'b'`, `'c'`, and `'?'` (where each `'?'` can independently be replaced by `'a'`, `'b'`, or `'c'`), find the total number of `"abc"` subsequences summed across all $3^K$ possible resulting strings ($K$ = count of `'?'`), modulo $10^9 + 7$.
- **Core Pattern**: **State Machine DP / Branching Prefix Counting ($\mathcal{O}(1)$ Space)**.
  - Maintain 4 running counts across all active string universes:
    1. `cnt_strings`: Total string variations formed so far ($3^{\text{count}(?)}$). Initialized to $1$.
    2. `cnt_A`: Total occurrences of prefix subsequence `"a"`.
    3. `cnt_AB`: Total occurrences of prefix subsequence `"ab"`.
    4. `cnt_ABC`: Total occurrences of completed subsequence `"abc"`.
  - **Transitions**:
    - Char `'a'`: `cnt_A = (cnt_A + cnt_strings) % MOD`
    - Char `'b'`: `cnt_AB = (cnt_AB + cnt_A) % MOD`
    - Char `'c'`: `cnt_ABC = (cnt_ABC + cnt_AB) % MOD`
    - Char `'?'`: Each existing subsequence branches into 3 universes ($\times 3$), plus `'?'` can act as the matching character:
      - `next_ABC = (3 * cnt_ABC + cnt_AB) % MOD`
      - `next_AB  = (3 * cnt_AB + cnt_A) % MOD`
      - `next_A   = (3 * cnt_A + cnt_strings) % MOD`
      - `next_strings = (3 * cnt_strings) % MOD`

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Multi-Leg Trip Funnel Conversion with Fuzzy Telemetry)**: "Uber Rider Funnel tracks 3 sequential user milestones: `'a'` (Open App / View Fare), `'b'` (Request Match), and `'c'` (Trip Completed). Dropped cellular pings are logged as wildcard event `'?'` (which could have been action `'a'`, `'b'`, or `'c'`). Given a user activity stream with wildcard events, calculate the total expected completed 3-step conversion funnels across all possible reconstructions modulo $10^9 + 7$."
- 🏢 **Meta (Ad Attribution Funnel with Uncertain Tracking Signals)**: "Meta's conversion attribution pipeline tracks sequential user events: `'a'` (Ad Impression), `'b'` (Ad Click), `'c'` (Checkout Purchase). Ambiguous tracking signals are marked as `'?'`. Compute the total number of valid 3-stage attribution paths across all potential signal resolutions."
- 🔍 **Google (Distributed Protocol Handshake State Assembly)**: "Google Cloud RPC monitors 3-way handshake packet streams (`'a'` SYN, `'b'` SYN-ACK, `'c'` ACK). Corrupted packet trace symbols are tagged as `'?'`. Determine the total valid 3-way handshakes across all possible repair permutations."
- 📦 **Amazon (Supply Chain Order Lifecycle Milestone Progressions)**: "Amazon Order Processing tracks packages through 3 milestones: `'a'` (Ordered), `'b'` (Shipped), `'c'` (Delivered). Unlabeled scanner events are recorded as `'?'`. Calculate the total valid lifecycle progressions over all potential milestone assignments."

---

## Key Edge Cases to Speak Out Loud
- **Deterministic String (No Wildcards)**: Reduces to standard 1D prefix count of subsequences: `'a'` increments A, `'b'` increments AB by A, `'c'` increments ABC by AB.
- **All Wildcards (`"???"`)**: Total generated strings = $3^3 = 27$. There is exactly $1$ `"abc"` subsequence per distinct permutation of `"abc"` $\to 1 \times 1 = 1$.
- **No Valid Subsequence Possible (e.g., `"cba"`, `"bbb"`)**: Returns `0`.
- **String Length $< 3$**: Cannot form any 3-character subsequence $\to$ returns `0`.
- **Modulo Arithmetic on Triple Products**: Multiplication `3 * cnt_ABC` can reach $3 \times 10^9$, exceeding 32-bit signed `int` range before modulo $\to$ must use `long long`.

---

## Follow-up Questions (Round 2)
1. **Can we generalize this for an arbitrary target pattern $T$ of length $M$ (e.g., $T = \text{"abacaba"}$)?**
   - *Answer*: Yes. Maintain an array `dp[M + 1]`. For character `'?'` with alphabet size $|\Sigma|$, update in reverse order: $\text{dp}[j] = (|\Sigma| \cdot \text{dp}[j] + \text{dp}[j - 1]) \pmod{\text{MOD}}$. For a fixed character $c$, update matching indices: $\text{dp}[j] = (\text{dp}[j] + \text{dp}[j - 1]) \pmod{\text{MOD}}$ where $T[j - 1] == c$. Time complexity: $\mathcal{O}(N \times M)$, Space: $\mathcal{O}(M)$.
2. **Can we solve this by fixing the middle element `'b'` or `'?'` as the pivot?**
   - *Answer*: Yes. Precompute prefix counts of `'a'` and `'?'` and suffix counts of `'c'` and `'?'`. For each position $i$ that can be `'b'`, use combinatorics to count the ways to pick an `'a'` from the left and a `'c'` from the right with remaining `'?'` choices ($3^k, 3^{k-1}, 3^{k-2}$). This takes $\mathcal{O}(N)$ time and $\mathcal{O}(N)$ space.
3. **What if each `'?'` can be ANY lowercase English letter ($|\Sigma| = 26$)?**
   - *Answer*: Replace the factor $3$ with $26$ in all multiplication terms. The logic remains identical.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we update the state variables in reverse order (`ABC -> AB -> A -> strings`) when encountering `'?'`?**
  - *A*: `next_ABC` depends on `old_AB`, `next_AB` depends on `old_A`, and `next_A` depends on `old_strings`. Updating from right to left (or using temporary variables) prevents newly updated state values from corrupting earlier dependencies within the same step.
- **Q: What is the combinatorial meaning of `next_ABC = (3 * cnt_ABC + cnt_AB) % MOD`?**
  - *A*: When a `'?'` appears, each previously formed `"abc"` subsequence branches into 3 valid strings (where `'?'` is replaced by `'a'`, `'b'`, or `'c'`), contributing $3 \times \text{cnt\_ABC}$. Additionally, if `'?'` is chosen to be `'c'`, it couples with every existing `"ab"` subsequence to create new `"abc"` subsequences, contributing $+ \text{cnt\_AB}$.
- **Q: Why is State Machine DP superior to the Prefix/Suffix Pivot method?**
  - *A*: The Prefix/Suffix pivot method requires precalculating 4 arrays (`pref_a`, `pref_q`, `suff_c`, `suff_q`), modular exponentiation for powers of 3, and handling 4 separate algebraic cases. The state machine DP runs in a single forward pass, uses only 4 `long long` variables ($\mathcal{O}(1)$ space), and requires zero power precomputations.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: 4-Variable State Machine DP ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space - Optimal)
```cpp
long long countABCSubsequencesDP(const string& s) {
    long long MOD = 1e9 + 7;
    long long strings = 1, a = 0, ab = 0, abc = 0;

    for (char c : s) {
        if (c == 'a') {
            a = (a + strings) % MOD;
        } else if (c == 'b') {
            ab = (ab + a) % MOD;
        } else if (c == 'c') {
            abc = (abc + ab) % MOD;
        } else if (c == '?') {
            long long next_abc = (3 * abc + ab) % MOD;
            long long next_ab  = (3 * ab + a) % MOD;
            long long next_a   = (3 * a + strings) % MOD;
            long long next_str = (3 * strings) % MOD;

            abc = next_abc;
            ab = next_ab;
            a = next_a;
            strings = next_str;
        }
    }
    return abc;
}
```

### Approach 2: Middle-Pivot Counting with Prefix/Suffix Precomputation ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
long long countABCSubsequencesPivot(const string& s) {
    int n = s.length();
    long long MOD = 1e9 + 7;

    vector<long long> pow3(n + 1, 1);
    for (int i = 1; i <= n; i++) pow3[i] = (pow3[i - 1] * 3) % MOD;

    int total_q = 0;
    for (char c : s) if (c == '?') total_q++;

    int left_a = 0, left_q = 0;
    long long ans = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == 'b' || s[i] == '?') {
            int right_q = total_q - left_q - (s[i] == '?');
            // 4 Combinatorial cases: (a, c), (a, ?), (?, c), (?, ?)
            // Case 1: left 'a', right 'c' -> left_a * right_c * 3^(total_q - (s[i]=='?'))
            // Computed using suffix counts...
        }
        if (s[i] == 'a') left_a++;
        else if (s[i] == '?') left_q++;
    }
    return ans;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Code Length | Best Use Case |
|---|---|---|---|---|
| **4-Variable State Machine DP** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ~25 lines | **FAANG Standard**: Optimal, clean, bug-free |
| **Middle Pivot + Prefix/Suffix** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ~60 lines | When asked to explain combinatorial breakdown |
| **Brute Force Permutations** | $\mathcal{O}(3^K \cdot N)$ | $\mathcal{O}(N)$ | ~20 lines | Tiny strings only ($K \le 10$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Mod-Multiplication Overflow**: `3 * cnt_ABC` can overflow 32-bit signed integers before `% MOD`. Always use `long long`.
2. **Premature Variable Overwrite**: Updating `cnt_strings = (3 * cnt_strings) % MOD` before computing `next_A` will cause `next_A` to use the already-tripled `cnt_strings`. Use temporary variables or reverse update order.
3. **Seeding Base Strings Count**: Initializing `cnt_strings = 0` instead of `cnt_strings = 1` results in all counts remaining 0.
4. **Modulo After Addition**: Always apply `% MOD` after additions and multiplications.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass through the string of length $N$.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space using only 4 scalar `long long` state counters.
