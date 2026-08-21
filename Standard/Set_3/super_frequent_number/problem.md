# Super Frequent Number (Majority Element)

## 1. Problem Summary & Core Pattern

Given an array of $N$ integers, find the element that appears strictly more than $\lfloor N / 2 \rfloor$ times (the super frequent / majority element). If no such element exists, return `-1`. **Core pattern: Boyer-Moore Voting Algorithm (Pairwise Elimination)** — cancel distinct elements in pairs to find the dominant candidate in $O(N)$ time and $O(1)$ space, followed by a second verification pass.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"In a high-density ride dispatch zone during peak hours, batch requests contain destination hub IDs. If a single destination hub accounts for strictly more than 50% of all requests in the batch, dispatch a high-capacity shuttle van there. Identify if such a majority hub exists in $O(N)$ time and $O(1)$ memory."*
- 🏢 **Meta**: *"In a live stream or group event with $N$ reactions/polls, determine if there is a dominant sentiment or emoji that received strictly more than half of all votes. Write clean, memory-efficient code that runs without extra heap allocations."*
- 🔍 **Google**: *"Given a large array or stream of $N$ error log codes from data center machines, identify if a single root fault code causes the majority (> $N/2$) of failures. Memory is constrained to $O(1)$ auxiliary space and the input array is read-only."*
- 📦 **Amazon**: *"A warehouse sorting system scans package destination zip codes along a conveyor belt. If more than half of the packages in a shipment container belong to the same postal hub, bulk-palletize them. Return the hub ID or -1 if no majority exists."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$N = 1$**: Single element `[x]` $\to$ frequency is $1 > 1/2 = 0 \to$ returns `x`.
- **No Majority Element**: e.g., `[1, 2, 3, 4]` or `[1, 1, 2, 2]` $\to$ Boyer-Moore finds a residual candidate, but the 2nd pass verification catches count $\le N/2 \to$ returns `-1`.
- **Exact Half ($N/2$) Frequency on Even Length**: e.g., `[1, 1, 2, 3]` with $N=4$ where `1` appears $2$ times ($2 \ngtr 4/2 = 2$) $\to$ must return `-1` (strictly $> \lfloor N/2 \rfloor$ is required).
- **All Elements Identical**: e.g., `[7, 7, 7, 7]` $\to$ count reaches $N > N/2 \to$ returns `7`.
- **Negative Numbers & Large Values**: Elements can be negative, zero, or large integers. Since algorithm uses equality checks (`==`), value ranges do not affect logic.

---

## 4. Follow-up Questions (Round 2)

1. **Majority Element II ($> \lfloor N/3 \rfloor$ or $> \lfloor N/k \rfloor$)**: *"How would you find all elements appearing strictly more than $\lfloor N/3 \rfloor$ times (or $> \lfloor N/k \rfloor$)?"*
   > Maintain at most $k-1$ candidates and counters simultaneously (e.g., 2 candidates for $> N/3$). If a new element does not match any candidate, decrement all active counters. Perform a 2nd pass over the array to verify only those candidates that exceed $\lfloor N/k \rfloor$.
2. **Infinite Data Stream (Single Pass with No Second Pass)**: *"What if the input is an infinite read-only stream where you cannot perform a second pass?"*
   > If guaranteed that a majority element exists, Boyer-Moore output at stream end is exact. If existence is not guaranteed, exact single-pass verification is mathematically impossible in $O(1)$ space; you must use either a hash map ($O(U)$ space for $U$ unique items) or probabilistic frequency sketches (Misra-Gries / Count-Min Sketch).
3. **Distributed / Map-Reduce Scale**: *"How do you find the majority element across $M$ machines storing partitions of a massive dataset?"*
   > Map step: Each machine runs local Boyer-Moore and emits `(candidate, count)`. Reduce step: Merge local candidates into a small candidate pool (at most $M$ items) and do a distributed second pass to aggregate true global counts.

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why is the second pass strictly necessary?**
> Boyer-Moore candidate selection only guarantees that *if* a majority element exists, it will be the chosen candidate. If no element exceeds $N/2$, it still leaves a residual candidate (e.g., on `[1, 2, 3]`, it outputs `3`). The second pass verifies if $\text{count} > \lfloor N / 2 \rfloor$.

**Q: Why does Boyer-Moore pairwise cancellation guarantee correctness?**
> Let majority element count be $M > N/2$. All other elements combined count $N - M < N/2$. In the worst case where every non-majority element cancels out one majority element occurrence, the majority element still retains a positive surplus: $M - (N - M) = 2M - N \ge 1$. Thus, it can never be permanently eliminated.

**Q: Can we sort the array and check `v[N/2]`?**
> Yes, sorting takes $O(N \log N)$ time. If a majority element exists, it must cover index $\lfloor N/2 \rfloor$. However, sorting mutates the input array (or costs $O(N)$ memory) and is slower than Boyer-Moore's linear $O(N)$ time with $O(1)$ space.

**Q: What is the drawback of using a Hash Map?**
> Hash maps require $O(N)$ auxiliary memory (or $O(U)$ for $U$ unique elements) and introduce hashing overhead/cache misses. Boyer-Moore runs in pure $O(1)$ auxiliary space with optimal cache locality.

---

## 6. Alternative Solutions & Trade-off Table

### A. Boyer-Moore Voting Algorithm (Optimal — Current Approach)

```cpp
int num = v[0], count = 1;
for (int i = 1; i < N; i++) {
    if (v[i] == num) count++;
    else if (--count == 0) { num = v[i]; count = 1; }
}
count = 0;
for (int x : v) if (x == num) count++;
return (count > N / 2) ? num : -1;
```

### B. Hash Map Frequency Counting

```cpp
unordered_map<int, int> freq;
for (int x : v) {
    if (++freq[x] > N / 2) return x;
}
return -1;
```

### C. Sorting + Median Check

```cpp
sort(v.begin(), v.end());
int candidate = v[N / 2];
int count = count_if(v.begin(), v.end(), [&](int x) { return x == candidate; });
return (count > N / 2) ? candidate : -1;
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Modifies Input | Best Use Case |
|---|---|---|---|---|
| **Boyer-Moore (Optimal)** | $O(N)$ | $O(1)$ | No | Production / High-performance / Memory-constrained |
| **Hash Map Counting** | $O(N)$ average | $O(N)$ | No | Small $N$, early return on first $> N/2$ hit |
| **Sorting + Median** | $O(N \log N)$ | $O(1)$ or $O(N)$ | Yes (if in-place) | Quick implementation if array is already sorted |
| **Bit Manipulation** | $O(32 \cdot N)$ | $O(1)$ | No | When Boyer-Moore is not allowed and space must be $O(1)$ |

---

## 7. Bugs & Pitfalls to Avoid

- **Returning Candidate Without 2nd Pass**: Skipping the verification pass will return a false positive on arrays with no majority element (e.g., returning `3` on `[1, 2, 3]`).
- **Using `>=` Instead of `>`**: Checking `count >= N / 2` instead of `count > N / 2`. For $N = 4$, count of $2$ is not a majority element.
- **Off-by-One Counter Reset**: When `count` drops to 0, forgetting to reset both `num = v[i]` and `count = 1` properly.
- **Empty Array Handling**: Forgetting `v.empty()` guard before accessing `v[0]`.

---

## 8. Time & Space Complexity

- **Time Complexity**: **$O(N)$** — Phase 1 (candidate selection) performs $N-1$ iterations. Phase 2 (count verification) performs $N$ iterations. Total operations $= 2N - 1 = O(N)$.
- **Auxiliary Space**: **$O(1)$** — Only two scalar variables (`num` and `count`) are stored, requiring constant extra memory.
