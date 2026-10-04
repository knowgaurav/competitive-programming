# 🔗 Intersection of Two Linked Lists

---

## 1. Problem Summary & The "Aha!" Moment

**Quick Pitch (say this before you code):**
> "I'll walk both pointers to the end to get the lengths, align them, then march in lockstep — the first node they share *is* the intersection."

**Problem in Plain English:**
You're given two singly linked lists that may — or may not — converge into a shared tail at some node onward. Find the **node** (not just the value) where the two lists first merge, or return `null` if they never meet.

**The Interviewer's Trap — Why the Naïve Ideas Fail:**

🗣️ *Interviewer:* "Can't you just compare values?"

🧑‍💻 *Candidate:* "No — two nodes can have the same value but be completely different objects in memory. The question asks about **reference equality**, not value equality. Hashing values would give false positives."

🗣️ *Interviewer:* "Okay, what about a HashSet of node addresses?"

🧑‍💻 *Candidate:* "That works — $\mathcal{O}(N+M)$ time — but it costs $\mathcal{O}(N)$ extra space. We can do constant space."

**The Core Mental Leap:**
If list A has length `a` and list B has length `b`, and they share a common tail of length `c`, then:

- Pointer starting at A travels `a + (b - c)` steps to reach the intersection.
- Pointer starting at B travels `b + (a - c)` steps to reach the intersection.

Since `a + b - c == b + a - c`, if we let each pointer **jump to the head of the other list** when it hits null, they will meet at the intersection node after at most `a + b` steps. If there's no intersection, they both reach null simultaneously. Elegant, zero extra space.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

### 🚗 Uber — Merging Route Segments
> "Two drivers are following different initial roads but eventually merge onto the same highway for the last stretch to the airport. Given the GPS trace as a linked list of road segments for each driver, find the **first shared segment** where they join the same road. This helps us deduplicate routing data and calculate correct shared-ride fare splits."

### 🏢 Meta (Facebook) — Shared Ancestor in a Notification Chain
> "Two different notification pipelines eventually converge into the same downstream delivery queue. Given the processing chain as a linked list, find the **first shared processor node**. That's where we insert a deduplication gate so users don't get double-notified."

### 🔍 Google — Merging Document Pipelines
> "Two independent web crawlers produce chains of parsed document processing stages. At some point they converge into the same indexing pipeline. Find the **first shared stage** so we can avoid running duplicate indexing jobs and wasting cluster resources."

### 📦 Amazon — Converging Conveyor Belt Lines
> "In a Kiva warehouse, two conveyor lines from different intake docks merge into a single packing line at some junction point. Given the sequence of stations as a linked list, find the **merge junction station** so we can manage throughput and prevent bottleneck collisions."

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

- 🔲 **No intersection at all:** The lists are entirely disjoint. Both pointers reach null simultaneously → return `null`. *"I'll mention up front that I handle the no-intersection case — both pointers will naturally become null at the same step."*

- 📏 **One list is empty:** If `headA` or `headB` is `null`, there can't be an intersection → return `null` immediately. *"I'm guarding against empty inputs at the top."*

- 🎯 **Intersection at the very first node:** Both heads point to the same node. The two-pointer approach catches this instantly on the first comparison. *"Edge case: the heads themselves may be the intersection point."*

- 📐 **Wildly different lengths:** List A has 10,000 nodes, list B has 3. The pointer-swap technique naturally absorbs the length difference — no explicit length-counting needed. *"I don't need to pre-compute lengths; the swap handles length disparity automatically."*

- 🔁 **Entire list is shared:** `headA == headB`. The loop body returns on the very first iteration.

---

## 4. Common Cross-Questions & Probing Q&A

### Q1: Modifying Node Values?

🗣️ **Interviewer:** "Your submitted solution negates node values to mark visited nodes. What's wrong with that?"

🧑‍💻 **Candidate:** "Three big problems:
1. It **mutates the input** — the caller's data is corrupted after the call.
2. It **breaks on zero-valued nodes** — `0 * -1 == 0`, so a node with value 0 is never 'marked'.
3. It **breaks on negative values** — a node that's already negative gets flipped to positive and is *missed*.

The two-pointer swap approach avoids all of this with zero mutation."

### Q2: Why Not Use a Visited Set?

🗣️ **Interviewer:** "Why not insert every node of list A into a `HashSet`, then walk list B checking membership?"

🧑‍💻 **Candidate:** "That's perfectly correct — $\mathcal{O}(N+M)$ time, $\mathcal{O}(N)$ space. But the follow-up is always 'Can you do it in $\mathcal{O}(1)$ space?' The two-pointer technique gives us that for free."

### Q3: How Do You Know They'll Meet?

🗣️ **Interviewer:** "Prove to me the two pointers converge."

🧑‍💻 **Candidate:** "After one full pass, pointer A has traveled `a` nodes plus restarted at B's head. Pointer B has traveled `b` nodes plus restarted at A's head. Both have now traveled exactly `a + b - c` steps to reach the intersection. If there's no intersection (`c == 0`), both will have traveled `a + b` steps to reach null. Either way, they synchronize."

### Q4: Can There Be a Cycle?

🗣️ **Interviewer:** "What if one of the lists has a cycle?"

🧑‍💻 **Candidate:** "The classic problem statement guarantees no cycles. If cycles are possible, I'd first run Floyd's tortoise-and-hare to detect and handle cycles before attempting intersection detection. I'd mention this constraint clarification at the start."

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🔥 Curveball 1: "Find the Intersection of K Sorted Linked Lists"
> "Now you have K lists that may pairwise intersect. Find **all** unique intersection points."
> **Approach:** Merge pairwise using the two-pointer technique in a tournament-style bracket — $\mathcal{O}(K \cdot N)$ total work. Alternatively, collect all node addresses in a frequency map; any node appearing in more than one list is an intersection.

### 🔥 Curveball 2: "What if the Lists Have Cycles?"
> "Both lists may contain cycles (ρ-shaped). Do they share any part of the cycle?"
> **Approach:** Use Floyd's algorithm to find the cycle entry point in each list. If both cycles share a node, the lists intersect within the cycle. Otherwise check the non-cyclic prefix for a shared tail leading into different cycle entry points.

### 🔥 Curveball 3: "Find Intersection in $\mathcal{O}(\log N)$ Space with Random Access"
> "The lists are stored in arrays (random access). Can you exploit that?"
> **Approach:** Binary-search the suffix: check if the last node is shared, then binary-search on suffix length to find the earliest shared node. $\mathcal{O}(N + \log(\min(N,M)))$ time.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended: Two-Pointer Swap (Optimal)

```cpp
ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode *a = headA, *b = headB;
    while (a != b) {
        a = a ? a->next : headB;
        b = b ? b->next : headA;
    }
    return a; // null if no intersection
}
```

### Comparison Table

| Approach | Time | Space | Mental Complexity | When to Pick |
|---|---|---|---|---|
| **Two-Pointer Swap** | $\mathcal{O}(N+M)$ | $\mathcal{O}(1)$ | ⭐ Low | ✅ Default choice — clean, elegant, optimal |
| HashSet of Nodes | $\mathcal{O}(N+M)$ | $\mathcal{O}(N)$ | ⭐ Low | When you need a quick correct answer and space isn't a constraint |
| Length-Difference Align | $\mathcal{O}(N+M)$ | $\mathcal{O}(1)$ | ⭐⭐ Medium | Explicit two-pass; easier to explain but more code |
| Negate Values (submitted) | $\mathcal{O}(N+M)$ | $\mathcal{O}(1)$ | ⭐⭐ Medium | ❌ Never — mutates input, breaks on 0s and negatives |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

- 🐛 **Negating values to "mark" nodes (your current approach):** Fails silently on `val == 0` (sign flip is a no-op) and on already-negative values (double negation marks them as "unvisited"). Also **corrupts the input** for the caller. Always prefer pointer-identity techniques.

- 🐛 **Forgetting the null check in the swap:** Writing `a = a->next ? a->next : headB` instead of `a = a ? a->next : headB`. The first version skips the swap when `a` itself is null, causing a null-pointer dereference.

- 🐛 **Comparing values instead of pointers:** `while (a->val != b->val)` finds value matches, not structural intersections. Two distinct nodes can share the same value.

- 🐛 **Not handling disjoint lists:** If you don't account for the no-intersection case, the two-pointer loop runs forever. The swap technique naturally terminates because both pointers reach null simultaneously after `a + b` steps.

---

## 8. Complexity in Plain English

**Time Complexity: $\mathcal{O}(N + M)$**
Each pointer traverses at most `N + M` nodes total (one full pass of its own list, then a partial/full pass of the other). For max constraints of $N = M = 50{,}000$, that's 100,000 pointer hops — **under 1 ms** on any modern machine.

**Space Complexity: $\mathcal{O}(1)$**
Only two pointer variables are used. No hash sets, no arrays, no recursion stack. Literally **16 bytes** of auxiliary memory regardless of input size.
