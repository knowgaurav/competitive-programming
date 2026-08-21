# Longest Subarray with Sum Divisible by K (K-Sum)

## 1. Problem Summary & Core Pattern

Given an array `nums` of $N$ integers and an integer $K$, find the length of the longest contiguous subarray whose sum is evenly divisible by $K$ (i.e., $\text{subarray sum} \equiv 0 \pmod K$). If no such subarray exists, return `0`. **Core pattern: Prefix Sums + Modular Remainder Index Tracking (Pigeonhole Principle)** — if two prefix sums share the same remainder modulo $K$, the subarray between them is divisible by $K$. Storing only the earliest index of each remainder maximizes the subarray length.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"Trip fares or trip durations are logged continuously during a driver's shift. A promotional bonus activates for any contiguous shift segment whose total revenue is evenly divisible by standard billing block size $K$. Find the maximum number of consecutive trips that can be bundled into a valid bonus segment."*
- 🏢 **Meta**: *"Engagement interaction deltas (reactions, shares, comments) are tracked on a feed item over time. When cumulative engagement delta reaches an exact multiple of cache block size $K$, the stream flushes. Find the longest sequence of feed interactions between flush intervals."*
- 🔍 **Google**: *"A network packet monitor receives $N$ packets of varying payload sizes (with possible negative offset adjustments). A hardware framing engine requires payload bursts to align to $K$-byte boundaries. Find the longest burst of consecutive packets whose net sum is divisible by $K$ in $O(N)$ time and robust against negative numbers."*
- 📦 **Amazon**: *"A conveyor belt scans package weight deviations relative to standard bins. A robot palletizer groups items into a pallet only when the sum of deviations is a multiple of $K$. Return the maximum number of consecutive packages that can be bundled onto one pallet."*

---

## 3. Key Edge Cases to Speak Out Loud

- **Negative Numbers**: In C++ / Java, `-7 % 3 = -1`. Modulo operations on negative numbers yield negative remainders. Always normalize via `((sum % K) + K) % K` to guarantee a non-negative remainder in $[0, K-1]$.
- **Prefix from Index 0 Divisible by $K$**: If the entire prefix `nums[0..i]` is divisible by $K$, remainder is `0`. Initializing `first_seen[0] = -1` allows `i - (-1) = i + 1` to yield the correct full length without special branching.
- **No Subarray Divisible by $K$**: When no duplicate remainders occur and no prefix sum is divisible by $K$, return `0`.
- **$K = 1$**: Every integer is divisible by $1 \to$ the entire array of length $N$ is always valid.
- **Array of All Zeros**: $0 \pmod K = 0$ for any $K \to$ returns full array length $N$.
- **Integer Overflow**: Prefix sums can exceed 32-bit signed limits ($N \cdot 10^9 \approx 10^{14}$). Use `long long` / 64-bit integers for running sums.

---

## 4. Follow-up Questions (Round 2)

1. **Count of Subarrays Divisible by $K$ (LeetCode 974)**: *"Instead of finding the maximum length, how many total subarrays have sum divisible by $K$?"*
   > Instead of storing only the *first* index, maintain a frequency count map/array `count[rem]`. For each prefix remainder `rem`, add `count[rem]` to answer, then increment `count[rem]++` (with base case `count[0] = 1`).
2. **Direct Array vs Hash Map Optimization**: *"What if $K \le 10^6$ and we want zero hash collisions and fastest runtime?"*
   > Allocate a flat `vector<int> first_seen(K, -2)` with `first_seen[0] = -1`. This gives pure $O(1)$ worst-case index access, superior CPU cache locality, and avoids all hash overhead.
3. **Exact Target Sum $S$ vs Divisible by $K$**: *"What if the problem asked for subarray sum equal to exact value $T$ rather than a multiple of $K$?"*
   > Use prefix sum difference: check if `prefix_sum - T` exists in the hash map.
4. **Shortest Subarray with Sum Divisible by $K$**: *"How to find the shortest non-empty subarray divisible by $K$?"*
   > Store the *most recent* index for each remainder instead of the *earliest* index, updating `last_seen[rem] = i` on every encounter.

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why does $(prefix[i] \pmod K) == (prefix[j] \pmod K)$ guarantee the subarray between them is divisible by $K$?**
> Let $prefix[i] = q_1 K + r$ and $prefix[j] = q_2 K + r$ (where $j < i$). The subarray sum from index $j+1$ to $i$ is:
> $$\sum_{m=j+1}^{i} nums[m] = prefix[i] - prefix[j] = (q_1 - q_2) K + (r - r) = (q_1 - q_2) K$$
> Since the remainder cancels out completely, the subarray sum is an exact multiple of $K$.

**Q: Why do we only record the first occurrence of each remainder?**
> Subarray length for matching remainders is $i - j$. To maximize $i - j$ for any later index $i$, we must minimize $j$. Hence, storing only the earliest index $j$ where each remainder was observed guarantees the longest possible window.

**Q: How does `((total_sum % K) + K) % K` work mathematically for negative numbers?**
> If `total_sum % K` is negative (in range $[-(K-1), -1]$), adding $K$ shifts it to $[1, K-1]$. The outer `% K` ensures that if `total_sum % K` was $0$ (which $+ K$ becomes $K$), it wraps back to $0$.

**Q: When should you use `vector<int>` over `unordered_map`?**
> If $K$ is small ($K \le 10^6$), use `vector<int>` for $O(K)$ space, faster execution, and zero hash collision risk. If $K$ is very large (e.g., $K = 10^9$) but $N \le 10^5$, `unordered_map` uses only $O(\min(N, K))$ space, preventing memory overflow.

---

## 6. Alternative Solutions & Trade-off Table

### A. Prefix Sum + Hash Map (Optimal — Current Approach)

```cpp
unordered_map<long long, int> first_seen;
first_seen[0] = -1;
long long sum = 0;
int max_len = 0;
for (int i = 0; i < N; i++) {
    sum += nums[i];
    long long rem = ((sum % K) + K) % K;
    if (first_seen.count(rem)) max_len = max(max_len, i - first_seen[rem]);
    else first_seen[rem] = i;
}
return max_len;
```

### B. Prefix Sum + Vector Table (For small $K \le 10^6$)

```cpp
vector<int> first_seen(K, -2);
first_seen[0] = -1;
long long sum = 0;
int max_len = 0;
for (int i = 0; i < N; i++) {
    sum += nums[i];
    int rem = (int)(((sum % K) + K) % K);
    if (first_seen[rem] != -2) max_len = max(max_len, i - first_seen[rem]);
    else first_seen[rem] = i;
}
return max_len;
```

### C. Brute Force (All Subarrays)

```cpp
int max_len = 0;
for (int i = 0; i < N; i++) {
    long long sum = 0;
    for (int j = i; j < N; j++) {
        sum += nums[j];
        if (sum % K == 0) max_len = max(max_len, j - i + 1);
    }
}
return max_len;
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Hash Overhead | Best Use Case |
|---|---|---|---|---|
| **Prefix Sum + Hash Map** | $O(N)$ avg, $O(N^2)$ worst | $O(\min(N, K))$ | Yes | Large $K$ ($K > 10^6$), moderate $N$ |
| **Prefix Sum + Array** | $O(N)$ guaranteed | $O(K)$ | No (pure direct index) | Small/medium $K \le 10^6$, maximum speed |
| **Brute Force ($O(N^2)$)** | $O(N^2)$ | $O(1)$ | No | $N \le 1000$ or strictly zero extra memory |

---

## 7. Bugs & Pitfalls to Avoid

- **Overwriting First Occurrence**: Updating `first_seen[rem] = i` even when `rem` was previously recorded destroys the earliest index, resulting in shorter (incorrect) subarray lengths.
- **Negative Modulo Truncation**: Writing `total_sum % K` without `+ K` wrap-around fails whenever prefix sums drop below zero.
- **Missing `first_seen[0] = -1`**: Forgetting this initialization causes valid subarrays starting from index 0 (e.g. `[6, 3]` with $K=3$) to be calculated with wrong lengths or ignored.
- **32-Bit Integer Overflow**: Accumulating large array elements ($10^9$) into a standard 32-bit `int` causes undefined overflow behavior before modulo is taken.

---

## 8. Time & Space Complexity

- **Time Complexity**: **$O(N)$** — Single pass of $N$ iterations. Each hash map / vector lookup and insertion is $O(1)$ average time.
- **Auxiliary Space**: **$O(\min(N, K))$** with hash map, or **$O(K)$** with direct array table — at most $\min(N, K)$ distinct remainders are stored.
