# 🔄 Detect Cycle, Entry Point & Length in a Linked List

---

## 1. Problem Summary & The "Aha!" Moment

**Quick Pitch (say this before you code):**
> "I'll use Floyd's Tortoise and Hare algorithm: a slow pointer stepping by 1 and a fast pointer stepping by 2. If they collide, a cycle exists. Resetting one pointer to the head and moving both at speed 1 finds the exact entry node, and one full loop from there gives the exact cycle length — all in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space."

**Problem in Plain English:**
Given the head of a singly linked list, determine if the list contains a cycle (a loop where a node's `next` points back to a previous node). If a cycle exists, return a pointer to the **cycle entry node** and the **length of the cycle**. If no cycle exists, return `{nullptr, -1}`.

**The Interviewer's Trap — Why the Naïve Ideas Fail:**

🗣️ *Interviewer:* "Why not just mark nodes or alter `val` to a sentinel like `-10^9` as we traverse?"

🧑‍💻 *Candidate:* "That mutates the input data! In production, mutating shared read-only linked structures causes severe race conditions and corrupts caller data. Plus, if the list already contains that sentinel value, our algorithm yields a false positive."

🗣️ *Interviewer:* "What about storing visited node addresses in a `std::unordered_set<ListNode*>`?"

🧑‍💻 *Candidate:* "That works in $\mathcal{O}(N)$ time, but it eats $\mathcal{O}(N)$ auxiliary memory. In embedded routing hardware or low-memory gateway daemons processing millions of node references, that extra heap allocation causes unnecessary memory pressure and cache misses. Floyd's cycle-finding algorithm delivers the exact same result in $\mathcal{O}(1)$ space."

**The Core Mental Leap:**
Think of runners on a circular track.
1. **Detection**: Fast travels at $2\times$ the speed of Slow. Every step, the gap between Fast and Slow closes by exactly 1 node inside the cycle. Since the relative distance decreases by 1 each turn, Fast **cannot leap over** Slow; they must collide within one cycle lap.
2. **Finding the Entry Node**:
   - Let the distance from head to cycle entry be $L$.
   - Let the distance from cycle entry to the meeting point be $k$.
   - Let the cycle circumference be $C$.
   - When they meet:
     $$\text{Distance}(\text{slow}) = L + k$$
     $$\text{Distance}(\text{fast}) = L + k + m \cdot C \quad (m \ge 1)$$
   - Since Fast travels twice as far:
     $$2(L + k) = L + k + m \cdot C \implies L + k = m \cdot C \implies L = m \cdot C - k = (m - 1)C + (C - k)$$
   - Notice that $(C - k)$ is the exact remaining distance from the meeting point to complete the cycle back to the entry node!
   - Therefore, if we reset `slow` to `head` and keep `fast` at the meeting point, advancing both at **speed 1**, they will march $L$ steps and meet precisely at the **cycle entry node**.
3. **Cycle Length**: Once at the entry node, freeze `slow` and walk `fast` by 1 until it returns to `slow`, counting steps.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

### 🚗 Uber — Driver Reassignment Infinite Loop Detector
> "In Uber's ride-matching dispatch system, when an assigned driver cancels, the dispatch graph chains the trip request to the next nearest driver candidate. If bad concurrency or circular routing occurs, candidate A points to B, B points to C, and C points back to A, causing an infinite dispatch storm that locks matching threads. Given this singly linked delegation chain, detect if an infinite loop exists, locate the driver who initiated the cyclic handoff, and calculate how many drivers are trapped in the loop."

### 🏢 Meta (Facebook) — Async Job Graph Circular Dependency Detection
> "When cascading feed invalidate events across distributed cache invalidators, tasks register an upstream unblocker pointer. A rogue deployment can accidentally introduce a circular dependency ($A \to B \to C \to A$), deadlocking the async executor queue. Given a linked chain of downstream job dependencies, identify whether an execution deadlock loop has formed, locate the root circular dependency trigger, and count the blocked jobs in the loop."

### 🔍 Google — Network Packet Next-Hop Gateway Loop Hunter
> "Google's internal SDN (Software-Defined Network) maintains hop-by-hop forwarding tables for latency-sensitive traffic. Under BGP flap conditions, inconsistent routing tables can cause a packet to enter a forwarding loop between edge switches. You are given a hop trace as a linked list. You must determine if a forwarding loop exists, locate the misconfigured switch where the loop closes, and count the loop hop count — running in strict $\mathcal{O}(1)$ memory inside switch ASIC firmware."

### 📦 Amazon — Kiva AGV Waypoint Loop Validator
> "In Amazon fulfillment centers, automated Kiva drive units receive dynamic waypoint instruction paths. Before executing a path, the central fleet controller must verify whether an intentional continuous patrol loop was created or if the bot will terminate at a packing station. Find the start waypoint of the patrol loop and its total perimeter station count."

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

- 🔲 **Empty List (`head == nullptr`)**:
  - *"If the head is null, there is no list and no cycle. I'll guard against this immediately and return `{nullptr, -1}`."*
- 🎯 **Single Node with No Cycle (`head->next == nullptr`)**:
  - *"A single node pointing to null terminates immediately. The while loop condition `while (fast && fast->next)` naturally handles this without throwing null dereference errors."*
- 🔁 **Single Node Self-Cycle (`head->next == head`)**:
  - *"If a single node points to itself, `slow` moves to `head`, `fast` moves to `head` (2 steps wrap around to head), they collide immediately. Cycle entry is `head`, length is 1."*
- 🌀 **Pure Cycle (No straight tail, $L = 0$)**:
  - *"The cycle starts directly at `head`. `slow` meets `fast` somewhere in the cycle, then resetting `slow = head` and moving both forward meets immediately at `head`."*
- 🍭 **Lollipop Shape with Long Tail ($L \gg C$)**:
  - *"A list with 10,000 linear nodes and a tiny 2-node cycle at the end. The two pointers traverse the entire linear prefix before entering the loop. Floyd's algorithm handles this smoothly without integer overflow."*

---

## 4. Common Cross-Questions & Probing Q&A

### Q1: Can the Fast Pointer "Jump Over" the Slow Pointer?

🗣️ **Interviewer:** "Fast moves by 2 nodes, Slow moves by 1 node. What if Fast jumps over Slow in the cycle and they never land on the exact same node?"

🧑‍💻 **Candidate:** "They can never jump over each other. Let's look at the frame of reference of the Slow pointer:
- Slow moves 1 step per tick.
- Fast moves 2 steps per tick.
- The relative speed of Fast with respect to Slow is $2 - 1 = 1$ node per tick.
Because the relative distance between them decreases by **strictly 1 node** on every single iteration, the gap shrinks as $d, d-1, d-2, \dots, 2, 1, 0$. A discrete distance decreasing by 1 cannot skip 0. Therefore, a collision is mathematically guaranteed."

---

### Q2: Why Not Move Fast by 3 Nodes or $K$ Nodes?

🗣️ **Interviewer:** "If moving Fast by 2 catches Slow, wouldn't moving Fast by 3 or 4 catch Slow faster?"

🧑‍💻 **Candidate:** "Not necessarily, and it actually breaks the guaranteed collision!
- If Fast moves by 3, relative speed is $3 - 1 = 2$ nodes per tick. The gap decreases by 2 each turn ($d, d-2, d-4, \dots$). If the cycle length is even and the initial gap is odd, Fast could continuously leap over Slow, depending on modular congruence.
- Furthermore, stepping by 3 requires checking `fast->next`, `fast->next->next`, and `fast->next->next->next` for null safety on every iteration, introducing extra branch mispredictions. Speed 2 is optimal, simplest, and mathematically airtight."

---

### Q3: Why Does Resetting Slow to Head and Stepping by 1 Find the Entry Node?

🗣️ **Interviewer:** "Walk me through the algebra again. Why are you so confident `slow` and `fast` will meet at the cycle entry when moving at the same speed?"

🧑‍💻 **Candidate:** "Let $L$ be the distance before the cycle, $C$ be the cycle length, and $k$ be the distance from cycle start to the meeting node.
- $\text{dist}(slow) = L + k$.
- $\text{dist}(fast) = 2(L + k) = L + k + m \cdot C$.
- Simplifying gives $L + k = m \cdot C \implies L = m \cdot C - k = (m - 1)C + (C - k)$.
Notice what $(C - k)$ represents: it is the distance from the meeting point to finish the rest of the cycle back to the entry point!
So if one pointer starts at `head` (walking $L$ steps) and another starts at the meeting point (walking $(m - 1)$ full loops plus $(C - k)$ steps), they both arrive at the exact entry node at the same time after $L$ steps."

---

### Q4: How Do You Find the Cycle Length Once You Have the Entry?

🗣️ **Interviewer:** "Can you compute the cycle length directly from the initial collision point without finding the entry first?"

🧑‍💻 **Candidate:** "Yes! Any node inside the cycle belongs to the cycle. So at the very first meeting point where `slow == fast`, we could freeze `slow` and walk `fast` by 1 until it returns to `slow`, counting steps. That gives the exact cycle length.
In our implementation, we can do it either at the initial collision point or at the cycle entry node — both yield identical cycle lengths because every node in the loop traverses the exact same loop."

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🔥 Curveball 1: "Detect and Break/Remove the Cycle In-Place"
> "Senior Follow-up: Once you detect the cycle, sever the last pointer (`ptr->next = nullptr`) so the list becomes a standard linear linked list without breaking existing node values."

🧑‍💻 **Approach:**
Find the cycle entry node as usual. To break the cycle, you need the node whose `next` points to the entry node (the last node of the cycle).
- If the entry node is `head` ($L = 0$), walk `fast` around the cycle until `fast->next == head`, then set `fast->next = nullptr`.
- If the entry node is not `head`, during the second phase when walking `slow` from `head` and `fast` from the meeting point, check `while (slow->next != fast->next)`. When they stop, `fast->next` is the entry, and `fast` is the last node! Set `fast->next = nullptr`.

---

### 🔥 Curveball 2: "Find the Duplicate Number in an Array of Size $N+1$ (LeetCode 287)"
> "You have an array `nums` containing $n+1$ integers where each integer is in the range $[1, n]$. There is only one repeated number. Find it in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ extra space without modifying the array."

🧑‍💻 **Approach:**
Map this problem to a linked list cycle! Treat each index $i$ as a node pointing to `nums[i]`. Because values are in $[1, n]$, index 0 will never be pointed to by any value, acting as the list head. The duplicate number has multiple indices pointing to it, creating a cycle entry node. Running Floyd's Tortoise and Hare on `nums` finds the duplicate in $\mathcal{O}(1)$ space!

---

### 🔥 Curveball 3: "Concurrent Detection in a Lock-Free Linked List"
> "What happens if another thread concurrently deletes nodes or prepends nodes while your cycle detection algorithm runs?"

🧑‍💻 **Approach:**
In a concurrent environment, pointers can be invalidated mid-flight, causing use-after-free or dangling pointer crashes. We would require Hazard Pointers or Read-Copy-Update (RCU) epoch-based memory reclamation to ensure nodes cannot be physically freed while `slow` or `fast` hold active references.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended: Floyd's Tortoise & Hare (Optimal)

```cpp
pair<ListNode*, int> cycleInLinkedList(ListNode* head) {
    if (!head || !head->next) return {nullptr, -1};

    ListNode *slow = head, *fast = head;

    // Phase 1: Detect cycle
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) break;
    }

    if (!fast || !fast->next) return {nullptr, -1};

    // Phase 2: Find cycle entry
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }

    // Phase 3: Calculate cycle length
    int len = 1;
    fast = fast->next;
    while (fast != slow) {
        fast = fast->next;
        len++;
    }

    return {slow, len};
}
```

### Comparison Table

| Approach | Time | Space | Mental Complexity | When to Pick in an Interview |
|---|---|---|---|---|
| **Floyd's Tortoise & Hare** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ⭐⭐ Medium | ✅ **The FAANG Gold Standard** — optimal time & space, zero data mutation |
| **`std::unordered_set` Hashing** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ⭐ Low | Quick brute-force baseline when interviewer asks for initial working draft |
| **Node Value Mutation (Sentinel)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ⭐ Low | ❌ **Dangerous** — breaks with existing values, corrupts caller memory |
| **Reverse List Traversal** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ⭐⭐⭐ High | ❌ If a cycle exists, `reverseList` loops forever and destroys list structure |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

- 🐛 **Null-Dereference on Fast Pointer:**
  - Writing `while (fast->next != nullptr)` instead of `while (fast && fast->next)`. If `fast` becomes `nullptr` on an even-length acyclic list, `fast->next` immediately throws a segmentation fault (`SIGSEGV`).
- 🐛 **Premature Equality Check:**
  - Checking `while (slow != fast)` at the very beginning of Phase 1 before advancing the pointers. Since both start at `head`, the condition `slow == fast` is initially true, causing an immediate false positive on an acyclic list!
- 🐛 **Stepping Speed Mismatch in Phase 2:**
  - In Phase 2 (finding the entry node), candidates often forget to slow down `fast` to speed 1: `fast = fast->next->next` instead of `fast = fast->next`. They must **both move by 1 step** to synchronize at the entry node.
- 🐛 **Off-by-One in Cycle Length Counting:**
  - Initializing `int len = 0` and doing `while (fast != slow)` after already doing `fast = fast->next`. Start with `len = 1` and `fast = fast->next`, then loop until `fast == slow`.

---

## 8. Complexity in Plain English

- **Time Complexity**: $\mathcal{O}(N)$
  - **Phase 1 (Cycle Detection)**: If there is no cycle, `fast` reaches the end in $N / 2$ steps. If there is a cycle with non-cyclic prefix $L$ and cycle length $C$, `slow` enters the cycle in $L$ steps. Once inside, `fast` is at most $C$ steps behind and catches `slow` in $< C$ steps. Total Phase 1 steps $\le L + C = N$.
  - **Phase 2 (Entry Node)**: Takes exactly $L$ steps ($\le N$).
  - **Phase 3 (Cycle Length)**: Takes exactly $C$ steps ($\le N$).
  - **Total Steps**: $\le 3N \in \mathcal{O}(N)$. On a $10^5$-node list, this executes in $< 3$ ms in C++.
- **Space Complexity**: $\mathcal{O}(1)$
  - Exactly two pointer variables (`slow`, `fast`) and one integer counter (`len`). Total auxiliary RAM is $2 \times 8 + 4 = 20$ bytes. Zero dynamic heap allocations.
