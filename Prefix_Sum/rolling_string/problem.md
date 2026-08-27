# Rolling String (Shifting Letters II / Range Character Shifts)

## Problem Summary & Core Pattern
- **Problem**: Given a string $S$ of length $N$ and $Q$ range operations, each defined by an interval $[L, R]$ and a direction (`'R'` to roll cyclically forward `'a' \to 'b' \dots 'z' \to 'a'`, or `'L'` to roll cyclically backward `'b' \to 'a' \dots 'a' \to 'z'`), determine the final string after all $Q$ operations are executed.
- **Core Pattern**: **Difference Array (Offline Range Updates in $\mathcal{O}(1)$) + Prefix Sum Accumulation**.
  - Direct simulation applies shifts character by character in $\mathcal{O}(R - L + 1)$ per query $\to \mathcal{O}(Q \times N)$ worst case (Time Limit Exceeded for $N, Q \le 10^5$).
  - **Difference Array Technique**:
    - For `'R'` (forward shift $+1$ on $[L, R]$): `diff[L] += 1`, `diff[R + 1] -= 1`.
    - For `'L'` (backward shift $-1$ on $[L, R]$): `diff[L] -= 1`, `diff[R + 1] += 1`.
  - Running a single prefix sum sweep computes the cumulative shift for each index $i$ in $\mathcal{O}(N)$ total time.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Dynamic Route Delay Tier Interval Adjustments)**: "Uber's routing engine stores traffic delay tiers for sequential road segments as characters `'a'` through `'z'`. Multiple municipal reports submit interval adjustments $[L_k, R_k]$ with status updates (escalate tier `'R'` or de-escalate `'L'`). Calculate the final calibrated delay tier of every road segment after batch processing all incident updates."
- 🏢 **Meta (Feed Privacy / Post Visibility Token Rotation)**: "Meta's privacy infra manages an access permission cipher string for sequential user data fields. Batch privacy policy updates apply cyclic forward/backward shifts across index ranges $[L, R]$. Determine the final state of all access permission tokens after applying all policy updates in the queue."
- 🔍 **Google (Distributed Log Cipher Key Rolling)**: "Google Cloud KMS performs multi-tenant range-based cipher rotation across contiguous blocks of an encrypted stream buffer. Each operation rotates characters in $[L, R]$ forward or backward by 1 position. Output the final decrypted state after all range rotations are applied."
- 📦 **Amazon (Warehouse Aisle Re-categorization Shifts)**: "Amazon Kiva robotic system partitions warehouse shelving aisles into sequential category letters `'a'`-`'z'`. Reorganization jobs roll aisle product types forward or backward over given aisle intervals $[L, R]$. Calculate the resulting category distribution across all aisles."

---

## Key Edge Cases to Speak Out Loud
- **Right Boundary ($R = N - 1$)**: When $R = N - 1$, $R + 1 = N$. Allocating a difference array of size $N + 1$ prevents out-of-bounds array access at `diff[R + 1]`.
- **Negative Modulo in C++**: In C++, `(-1) % 26 = -1`. To prevent negative character shifts and indexing errors, normalize using `((shift % 26) + 26) % 26`.
- **Zero Operations ($Q = 0$)**: The difference array remains zero; the string output is identical to the original string.
- **Full Range Shifts ($L = 0, R = N - 1$)**: Validates that all elements receive uniform shifts.
- **Overlapping Opposite Shifts**: A forward shift `'R'` and backward shift `'L'` on the same interval cleanly cancel out to net 0 change.
- **Large Shift Sums**: Cumulative shifts across $10^5$ operations can reach $\pm 10^5$. Modulo 26 handles large positive/negative numbers safely.

---

## Follow-up Questions (Round 2)
1. **What if updates and character queries are interleaved in real-time (Online scenario)?**
   - *Answer*: A static Difference Array requires all updates upfront. If updates and queries interleave dynamically, use a **Binary Indexed Tree (Fenwick Tree)** or **Segment Tree with Lazy Propagation** to support $\mathcal{O}(\log N)$ range updates and $\mathcal{O}(\log N)$ point/range queries.
2. **What if each operation specifies an arbitrary shift step $K$ ($[L, R, \text{dir}, K]$)?**
   - *Answer*: Difference array naturally supports arbitrary values: add $+K$ at $L$ and $-K$ at $R+1$ for forward shifts (or $-K$ / $+K$ for backward). Time complexity remains $\mathcal{O}(N + Q)$.
3. **What if the alphabet size $\Sigma$ is dynamic (e.g. ASCII 256 or general integer IDs)?**
   - *Answer*: Replace modulo 26 with modulo $\Sigma$. The difference array and prefix sum logic remain identical.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is Difference Array preferable over Segment Tree for this specific problem?**
  - *A*: All queries are offline (the result is required only after all operations complete). Difference Array achieves optimal $\mathcal{O}(N + Q)$ time and $\mathcal{O}(N)$ memory, whereas a Segment Tree takes $\mathcal{O}(Q \log N + N)$ time and $\mathcal{O}(4N)$ memory with higher constant overhead.
- **Q: How does C++ modulo behavior differ from mathematical modulo for negative numbers?**
  - *A*: In C++ (and Java), the `%` operator computes truncated remainder, meaning `-5 % 26 = -5`. In mathematics (and Python), modulo always returns non-negative values in $[0, \text{MOD}-1]$ (e.g., `-5 % 26 = 21`). To ensure mathematical modulo in C++, use `((val % MOD) + MOD) % MOD`.
- **Q: Can we compute the result in-place without allocating a separate prefix sum array?**
  - *A*: Yes. A single `running_shift` accumulator variable can sweep through `diff[i]` from $0$ to $N - 1$, updating `S[i]` in-place without needing a separate `prefix` array.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Difference Array with Single Accumulator Sweep ($\mathcal{O}(N + Q)$ Time, $\mathcal{O}(N)$ Space - Optimal)
```cpp
string shiftingLettersOptimal(string s, const vector<tuple<int, int, char>>& queries) {
    int n = s.length();
    vector<int> diff(n + 1, 0);

    for (const auto& [l, r, type] : queries) {
        int shift = (type == 'R' ? 1 : -1);
        diff[l] += shift;
        diff[r + 1] -= shift;
    }

    int running = 0;
    for (int i = 0; i < n; i++) {
        running += diff[i];
        int net_shift = ((running % 26) + 26) % 26;
        s[i] = 'a' + (s[i] - 'a' + net_shift) % 26;
    }
    return s;
}
```

### Approach 2: Binary Indexed Tree / Fenwick Tree ($\mathcal{O}(Q \log N + N \log N)$ Time, $\mathcal{O}(N)$ Space - Online Interleaved)
```cpp
struct FenwickTree {
    int n;
    vector<int> tree;
    FenwickTree(int n) : n(n), tree(n + 2, 0) {}
    void add(int i, int delta) {
        for (++i; i <= n + 1; i += i & -i) tree[i] += delta;
    }
    int query(int i) {
        int sum = 0;
        for (++i; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }
    void rangeAdd(int l, int r, int delta) {
        add(l, delta);
        add(r + 1, -delta);
    }
};
```

### Approach 3: Naive Simulation ($\mathcal{O}(Q \times N)$ Time, $\mathcal{O}(1)$ Space - TLE for large inputs)
```cpp
string shiftingLettersNaive(string s, const vector<tuple<int, int, char>>& queries) {
    for (const auto& [l, r, type] : queries) {
        int delta = (type == 'R' ? 1 : 25);
        for (int i = l; i <= r; i++) {
            s[i] = 'a' + (s[i] - 'a' + delta) % 26;
        }
    }
    return s;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Query Support | Best Use Case |
|---|---|---|---|---|
| **Difference Array (Prefix Sum)** | $\mathcal{O}(N + Q)$ | $\mathcal{O}(N)$ | Offline (Batch only) | **FAANG Standard**: Optimal runtime & simple code |
| **Fenwick Tree (BIT)** | $\mathcal{O}((N + Q) \log N)$ | $\mathcal{O}(N)$ | Online (Interleaved) | Dynamic range updates with point queries |
| **Segment Tree (Lazy)** | $\mathcal{O}(N + Q \log N)$ | $\mathcal{O}(4N)$ | Online (Range Queries) | Dynamic range updates with range sum/min queries |
| **Naive Simulation** | $\mathcal{O}(Q \times N)$ | $\mathcal{O}(1)$ | Offline | Small constraints ($N, Q \le 1000$) |

---

## Pitfalls & Code Bugs to Avoid
1. **Out-of-Bounds on $R + 1$**: Writing to `diff[R + 1]` on a size-$N$ array when $R = N - 1$ causes out-of-bounds memory errors. Use `vector<int> diff(N + 1, 0)`.
2. **C++ Negative Modulo Trap**: Doing `(s[i] - 'a' + shift) % 26` when `shift < 0` produces negative characters (`char` before `'a'`). Always use `((shift % 26) + 26) % 26`.
3. **1-Indexed vs 0-Indexed Queries**: Ensure whether input query indices are 0-based or 1-based before applying to the difference array.
4. **Re-calculating Prefix Sums Inefficiently**: Storing all prefix sums in a vector and sweeping a second time is unnecessary; single pass with `running += diff[i]` saves memory and cache overhead.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N + Q)$ total time:
  - $\mathcal{O}(1)$ per range update query $\to \mathcal{O}(Q)$ for $Q$ queries.
  - $\mathcal{O}(N)$ to compute the prefix sum sweep and transform characters in the string.
- **Space Complexity**: $\mathcal{O}(N)$ Auxiliary Space for the difference array of size $N + 1$.
