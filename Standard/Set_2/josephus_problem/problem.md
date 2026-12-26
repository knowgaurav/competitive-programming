# Josephus Problem

## 1. Problem Summary & Core Pattern

Given `N` people standing in a circle numbered 1 to N, every K-th person is eliminated until one remains. Find the position of the survivor. **Core pattern: Mathematical recurrence / Simulation** — the classic `J(n,k) = (J(n-1,k) + k) % n` reduction eliminates one person per step, collapsing an O(N·K) simulation into O(N) time.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"N drivers are in a circular dispatch queue. Every K-th driver gets assigned a ride and leaves the queue. Which driver position gets the last ride?"*
- 🏢 **Meta**: *"A group of N users are in a round-robin content moderation review. Every K-th reviewer is rotated out. Find the last reviewer standing. Solve it in O(N) — no simulation."*
- 🔍 **Google**: *"Model the Josephus problem. First give the O(N) recurrence, then discuss how you'd handle N = 10⁹ with large K using the O(K log N) variant."*
- 📦 **Amazon**: *"N packages are on a circular conveyor belt. A robot picks every K-th package. What's the index of the last package remaining?"*

---

## 3. Key Edge Cases to Speak Out Loud

- **N = 1**: Only one person — the survivor is always position **1**, regardless of K.
- **K = 1**: Every person is eliminated in order → survivor is the **last** person, position N.
- **K = N**: First round eliminates person K (wraps around). Equivalent to removing person at index `(K-1) % N`.
- **K > N**: The counting wraps around the circle multiple times before the first elimination.
- **1-indexed vs 0-indexed**: The recurrence is 0-indexed; the final answer needs `+1` for 1-based output.

---

## 4. Follow-up Questions (Round 2)

1. **O(K log N) for large N**: *"If N = 10⁹ and K is small, can you do better than O(N)?"* — Yes, when more than one full cycle passes without skipping anyone, you can batch-eliminate and jump ahead using binary search.
2. **Find the last M survivors**: *"Instead of the last person, return the last M people eliminated, in order."* — Run the simulation or recurrence, recording the last M positions.
3. **Simulate and print the elimination order**: *"Output every person in the order they are eliminated."* — Use a circular linked list or BIT/Fenwick tree for O(N log N) simulation.

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Walk me through the recurrence `J(n,k) = (J(n-1,k) + k) % n`.**
> After eliminating the K-th person from a circle of N, the remaining N-1 people form a new circle. The survivor's position in this smaller circle is `J(n-1,k)`. Shifting back by K positions (because elimination started K steps in) and wrapping with `% n` gives the position in the original circle.

**Q: Why is your base case `J(0) = 1` instead of `J(1) = 0`?**
> Both work. With `J(1,k) = 0` (0-indexed), you add 1 at the end. With `J(0,k) = 1` (as in this code), the recurrence `(J(n-1,k) + k) % n` still converges correctly but the base case absorbs the +1. Either convention is fine — just be consistent.

**Q: Can this be done iteratively?**
> Absolutely — replace the recursion with a loop. Start `pos = 0`, iterate `i` from 2 to N: `pos = (pos + k) % i`. Return `pos + 1`. Same O(N) time, O(1) space, no stack risk.

**Q: What about the O(K log N) approach?**
> When K is small relative to N, many rounds of counting wrap the circle without finding anyone new to skip. You can compute how many full cycles fit before the next elimination, jump ahead, and use a balanced BST or BIT to track remaining positions. This brings it to O(K log N), critical when N is in the billions.

---

## 6. Alternative Solutions & Trade-off Table

### A. Iterative Recurrence (Space-Optimized)

```cpp
int josephus_iter(int n, int k) {
    int pos = 0;
    for (int i = 2; i <= n; i++)
        pos = (pos + k) % i;
    return pos + 1; // 1-indexed
}
```

### B. Simulation with Circular List

```cpp
int josephus_sim(int n, int k) {
    list<int> circle;
    for (int i = 1; i <= n; i++) circle.push_back(i);
    auto it = circle.begin();
    while (circle.size() > 1) {
        for (int i = 1; i < k; i++) {
            ++it;
            if (it == circle.end()) it = circle.begin();
        }
        it = circle.erase(it);
        if (it == circle.end()) it = circle.begin();
    }
    return circle.front();
}
```

### C. BIT / Fenwick Tree Simulation (for printing elimination order)

```cpp
// Use a BIT to find the k-th alive person in O(log N) per query
// Total: O(N log N) — good for outputting the full elimination sequence
```

### Trade-off Table

| Approach | Time | Space | Stack Risk | Best Use Case |
|---|---|---|---|---|
| Recursive recurrence | O(N) | O(N) stack | Yes, for large N | Interview whiteboard |
| Iterative recurrence | O(N) | O(1) | None | Production / large N |
| Circular list simulation | O(N·K) | O(N) | None | Print elimination order (small N·K) |
| BIT simulation | O(N log N) | O(N) | None | Print elimination order (large N) |
| O(K log N) math | O(K log N) | O(1) | None | N ≫ K (e.g., N = 10⁹, K = 3) |

---

## 7. Bugs & Pitfalls to Avoid

- **0-indexed vs 1-indexed confusion**: The recurrence produces a 0-indexed result. Forgetting `+1` at the end gives the wrong answer for 1-based problems.
- **Wrong base case**: `J(0, k)` vs `J(1, k)` — using `n == 0` as base with return `1` works but is unconventional. The standard base is `J(1, k) = 0` (0-indexed). Mixing conventions silently gives off-by-one.
- **Modulo with wrong `n`**: The formula is `(J(n-1,k) + k) % n`, NOT `% (n-1)`. Using the wrong divisor shifts everything.
- **Stack overflow for large N**: The recursive version crashes for N > ~10⁵ on typical stack sizes. Switch to iterative.

---

## 8. Time & Space Complexity

- **Time**: O(N) — one constant-time operation per person eliminated.
- **Auxiliary Space**: O(N) recursion stack for the recursive version; O(1) for the iterative version.
