# Two Unique Numbers (Single Number III)

## 1. Problem Summary & Core Pattern

Given an array of $2N + 2$ integers where every element appears exactly twice except for two unique numbers which appear exactly once, find the two unique numbers. **Core pattern: Bit Manipulation (XOR Partitioning)** — XOR-ing all elements yields $A \oplus B$. Any set bit in $A \oplus B$ indicates a bit where $A$ and $B$ differ. Partitioning the array into two subsets based on this differentiating bit isolates each unique number.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"In a ride-dispatch log, every completed trip creates two paired events (Pickup and Dropoff). Due to an active network partition, exactly two trips are left with only a single event logged. Identify the two unmatched trip IDs in $O(N)$ time and $O(1)$ memory."*
- 🏢 **Meta**: *"A stream of user interaction events logs paired 'enter' and 'exit' actions for rooms. Find the two users who entered but haven't exited yet without storing all user IDs in memory."*
- 🔍 **Google**: *"Given a dataset of sensor reading pairs where two distinct anomalies occurred only once, isolate both anomaly IDs. Ensure $O(1)$ auxiliary space and handle signed 32-bit integer edge cases (e.g. `INT_MIN`)."*
- 📦 **Amazon**: *"An inventory reconciliation system scans barcodes twice for verification. Two damaged items were scanned only once. Find both missing item IDs."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$N = 0$ (Array of size 2)**: Both elements are unique, return them directly sorted.
- **One positive, one negative number (e.g., `[-1, 2, 2, 3, 3, 4]`)**: Ensure signed bit shifts and two's complement do not cause undefined behavior.
- **Presence of `0` (e.g., `[0, 1, 2, 2]`)**: XOR with 0 preserves identity ($0 \oplus X = X$); partitioning must handle `0 & (1 << bit) == 0`.
- **Numbers differing only at the most significant bit (MSB) / Sign Bit**: Differentiating bit is at index 31; shifting `1 << 31` on signed 32-bit integer causes undefined behavior (use `1LL << 31` or `unsigned int`).
- **Return order**: Problems often ask for the answer in ascending order (sort or `swap(num_1, num_2)` if `num_1 > num_2`).

---

## 4. Follow-up Questions (Round 2)

1. **Three unique numbers**: *"What if every number appears twice except three unique numbers?"* (Requires system of equations with XOR and sum/product, or linear algebra over GF(2) / Gauss-Jordan elimination).
2. **Every element appears 3 times except one**: *"How do you find the unique element if duplicates appear 3 times instead of 2?"* (Count set bits modulo 3 for each of the 32 bit positions, or use two bitmasks `ones` and `twos`).
3. **External memory stream**: *"The stream contains $10^{10}$ integers and cannot fit in memory. How do you process it in 2 passes?"* (Pass 1 computes $A \oplus B$ and lowest set bit. Pass 2 computes $A$ and $B$ in parallel buckets with $O(1)$ RAM).

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why does XOR cancel duplicate pairs?**
> XOR is both commutative ($x \oplus y = y \oplus x$) and associative ($x \oplus (y \oplus z) = (x \oplus y) \oplus z$). Furthermore, $x \oplus x = 0$ and $x \oplus 0 = x$. Thus, all paired duplicates cancel out to 0, leaving $A \oplus B$.

**Q: Why are we guaranteed to find at least one set bit in $A \oplus B$?**
> Since $A \neq B$, their values differ in at least one bit position. Therefore, $A \oplus B \neq 0$, guaranteeing at least one bit equals 1.

**Q: How can we isolate the lowest set bit in $O(1)$ without a 32-iteration loop?**
> Use two's complement: `lowest_set_bit = xor_res & (-xor_res)`. In two's complement, `-x = ~x + 1`, which inverts all bits up to the lowest set bit and preserves the lowest set bit, zeroing out everything else.

**Q: What happens if `xor_res == INT_MIN` when computing `xor_res & -xor_res`?**
> In C++, `-INT_MIN` causes signed integer 32-bit overflow (UB). Cast to unsigned: `unsigned int diff = xor_res; diff = diff & -diff;` or use `long long`.

---

## 6. Alternative Solutions & Trade-off Table

### A. Two's Complement Lowest Set Bit (Optimal & Cleanest)

```cpp
vector<int> FindRepeated(vector<int>& a) {
    long long xor_sum = 0;
    for (int x : a) xor_sum ^= x;
    
    // Isolate rightmost set bit using two's complement safely
    long long diff = xor_sum & (-xor_sum);
    
    int num1 = 0, num2 = 0;
    for (int x : a) {
        if (x & diff) num1 ^= x;
        else num2 ^= x;
    }
    if (num1 > num2) swap(num1, num2);
    return {num1, num2};
}
```

### B. Hash Map / Frequency Counting

```cpp
vector<int> FindRepeatedHash(vector<int>& a) {
    unordered_map<int, int> freq;
    for (int x : a) freq[x]++;
    vector<int> ans;
    for (auto& p : freq) {
        if (p.second == 1) ans.push_back(p.first);
    }
    if (ans[0] > ans[1]) swap(ans[0], ans[1]);
    return ans;
}
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Handles Streaming? | Best Use Case |
|---|---|---|---|---|
| Bit Manipulation (XOR Partition) | $O(N)$ | $O(1)$ | Yes (2 passes) | Industry standard, optimal interview solution |
| Hash Map Frequency Count | $O(N)$ | $O(N)$ | No (memory limit) | Quick prototyping, not memory constrained |
| In-Place Sorting ($O(N \log N)$) | $O(N \log N)$ | $O(1)$ | No | When array can be mutated and no extra space allowed |

---

## 7. Bugs & Pitfalls to Avoid

- **Bitwise Operator Precedence**: `ele & (1 << one_bit)` requires parentheses because `&` has lower precedence than `==` or `!=`. Writing `if (ele & 1 << one_bit != 0)` evaluates as `ele & (1 << (one_bit != 0))`.
- **Signed Integer Overflow with `1 << 31`**: Shifting a 32-bit signed `1` by 31 bits causes signed integer overflow. Use `1LL << i` or `1U << i`.
- **Negation of `INT_MIN`**: Computing `-xor_res` directly on a signed 32-bit integer when `xor_res = INT_MIN` leads to undefined behavior. Use unsigned types or `long long`.

---

## 8. Time & Space Complexity

- **Time Complexity**: $O(N)$ — Exactly two passes over the array (Pass 1 for total XOR, Pass 2 for partitioned XORs).
- **Auxiliary Space**: $O(1)$ — Only a constant number of integer variables are used.
