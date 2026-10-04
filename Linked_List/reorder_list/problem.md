# 🔀 Reorder List

---

## 1. Problem Summary & The "Aha!" Moment

**Quick Pitch (Say this out loud before you write a single line of code):**
> "We can decompose this problem into three classic, battle-tested primitives: find the middle with fast & slow pointers, reverse the second half in-place, and zip-merge the two halves together in $\mathcal{O}(1)$ auxiliary space."

**Problem in Plain English:**
You are given the head of a singly linked list $L_0 \to L_1 \to L_2 \to \dots \to L_{n-1} \to L_n$. You need to reorder the nodes in-place such that they alternate from the front and back:
$L_0 \to L_n \to L_1 \to L_{n-1} \to L_2 \to L_{n-2} \to \dots$
You may not alter the node values themselves; only the pointer links may be redirected.

**The Interviewer's Trap — Why Naive Ideas Waste Time & Space:**

🗣️ **Interviewer:** *"Can we just jump back and forth using pointers?"*

🧑‍💻 **Candidate:** *"In an array, that's trivial with two pointers `i` and `j` because of $\mathcal{O}(1)$ random access. But a singly linked list is unidirectional. If we are at the tail $L_n$, we have no backward link to get to $L_{n-1}$. If we scan from the head to the end for every single pair, we degrade to a brutal $\mathcal{O}(N^2)$ brute force."*

🗣️ **Interviewer:** *"What if we dump the node pointers into a `vector<ListNode*>` or run a recursion stack?"*

🧑‍💻 **Candidate:** *"That gives $\mathcal{O}(N)$ time, but it charges us $\mathcal{O}(N)$ extra heap/stack memory. In high-throughput memory-constrained environments, paying extra memory allocations when we already own the pointers is unnecessary. We can do it in $\mathcal{O}(1)$ auxiliary space."*

**The Core Mental Leap:**
Look at what the target structure actually represents:
- First half: $L_0 \to L_1 \to L_2 \dots$ (remains forward).
- Second half: $L_n \to L_{n-1} \to L_{n-2} \dots$ (the original second half, but **completely reversed**!).
- Final list: A clean zipper merge (interleaving) of these two sublists:
  $$L_0 \to (L_n) \to L_1 \to (L_{n-1}) \to L_2 \to \dots$$

Once you see that the back half is simply reversed, the problem reduces to three standard $\mathcal{O}(N)$ steps executed sequentially.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

### 🚗 Uber — Driver-Passenger Round-Trip Dispatch Interleaving
> *"At peak airport drop-off hours, our dispatch system queues incoming drop-off cars arriving from downtown alongside outgoing pickup riders waiting at the curbside terminal. To minimize idle curb dwell time and prevent lane congestion, we interleave the earliest waiting passenger with the latest arriving high-capacity vehicle in a zig-zag queue order. Reorder the active trip dispatch chain in-place without copying large state objects."*

### 🏢 Meta (Facebook) — Feed Pagination: Freshness vs. Evergreen Anchors
> *"In feed ranking, user drop-off increases if users see exclusively ultra-recent fast updates or exclusively older high-engagement evergreen content. The feed blender takes an incoming batch sorted chronologically and zig-zag interleaves the freshest post ($L_0$), the oldest baseline anchor ($L_n$), the second freshest ($L_1$), and so on. Reorganize this doubly bounded stream with zero buffer allocation."*

### 🔍 Google — Distributed Pipeline Load Balancing (Dual-Ended Priority Interleaving)
> *"A worker daemon pulls pipeline tasks where short latency-sensitive probes ($L_0, L_1, \dots$) and heavy compute-intensive batch jobs ($L_n, L_{n-1}, \dots$) sit in a single execution list. To avoid starving CPU cores or blocking memory buses, the scheduler weaves one light probe with one heavy batch job. Transform the linked dependency DAG segment in-place."*

### 📦 Amazon — Kiva Warehouse Dual-End Conveyor Balancing
> *"In an automated fulfillment center, packages flow along an accumulation conveyor from bin 0 to bin N. To distribute physical weight evenly across the loading dock rollers and prevent motor burnout on one side, robotic arms grab packages alternating from the front bin and the rear bin ($0, N, 1, N-1, \dots$). Compute the transfer sequence in-place."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

- 🔲 **Empty list or single node ($N \le 1$):** `head == nullptr` or `head->next == nullptr`. Nothing to reorder; return immediately. *"I check early if the list has fewer than 3 nodes, since reordering requires at least 3 nodes to make any structural change."*
- 👥 **Two nodes ($N = 2$):** $L_0 \to L_1$. Reordering $L_0 \to L_1$ yields the identical sequence. No pointer manipulations are required.
- ⚖️ **Odd length list (e.g., $N = 5$):** $1 \to 2 \to 3 \to 4 \to 5$.
  - First half: $1 \to 2 \to 3$
  - Second half: $4 \to 5$ (reversed: $5 \to 4$)
  - Result: $1 \to 5 \to 2 \to 4 \to 3$.
  *"Because the first half has one extra node, our merge loop naturally stops when the second list runs out, leaving the lone middle node properly attached at the tail."*
- ⏸️ **Even length list (e.g., $N = 4$):** $1 \to 2 \to 3 \to 4$.
  - First half: $1 \to 2$
  - Second half: $3 \to 4$ (reversed: $4 \to 3$)
  - Result: $1 \to 4 \to 2 \to 3$.
  *"Both halves have equal size, and both terminate cleanly with null pointers."*
- ♾️ **Disconnecting the tail cleanly:** *"I explicitly set `slow->next = nullptr` before reversing the second half; otherwise, an accidental cycle forms between the two halves during merging."*

---

## 4. Common Cross-Questions & Probing Q&A

### Q1: Why Split at `fast->next && fast->next->next` instead of `fast && fast->next`?

🗣️ **Interviewer:** *"Most people write `while (fast && fast->next)` to find the middle. Why did you use `while (fast->next && fast->next->next)` here?"*

🧑‍💻 **Candidate:** *"For Reorder List, we want `slow` to land on the **first middle** for even lengths so the first half is equal to or longer than the second half.
For example, in `[1, 2, 3, 4]`:
- `fast && fast->next` lands `slow` on `3`. Splitting there gives first half `[1, 2, 3]` and second half `[4]`.
- `fast->next && fast->next->next` lands `slow` on `2`. Splitting there gives first half `[1, 2]` and second half `[3, 4]`.
When we reverse `[3, 4]` to `[4, 3]`, both halves have exactly 2 nodes. If the list is odd like `[1, 2, 3, 4, 5]`, `slow` lands on `3`, giving `[1, 2, 3]` and `[4, 5]`. In both cases, the first half has $\lceil N/2 \rceil$ nodes and the second half has $\lfloor N/2 \rfloor$ nodes. This makes the termination condition in the merge loop trivial: we simply loop `while (second != nullptr)`."*

### Q2: What Happens if We Don't Disconnect the Halves?

🗣️ **Interviewer:** *"What if you forget `slow->next = nullptr`?"*

🧑‍💻 **Candidate:** *"A cycle is guaranteed to form! Node `slow` would still point to the original start of the second half. When the second half is reversed and we start weaving pointers, node `slow` or one of the trailing nodes will create a loop back into the visited sequence, resulting in an infinite loop or `HeapUseAfterFree / MemoryLimitExceeded` in production."*

### Q3: Why Not Use Recursion?

🗣️ **Interviewer:** *"Can't we solve this recursively by returning a pointer from the end while advancing the head forward?"*

🧑‍💻 **Candidate:** *"Yes, with a post-order recursion where the unwinding call stack gives you nodes from right-to-left while maintaining a global or reference pointer walking left-to-right. However, recursion uses $\mathcal{O}(N)$ call stack frames. For $N = 10^5$, this risks a fatal stack overflow (SIGSEGV). The iterative 3-step solution uses strictly $\mathcal{O}(1)$ auxiliary space and has zero stack frame overhead."*

### Q4: Is This Safe Under Concurrent Reads?

🗣️ **Interviewer:** *"Is in-place pointer mutation thread-safe if another service is reading the list?"*

🧑‍💻 **Candidate:** *"No. While the algorithm is reversing and weaving, readers will observe broken chains, reversed fragments, or temporary cycles. If concurrent reads are required, we must either hold an exclusive write lock (e.g. `std::unique_lock`) over the list head or use copy-on-write (generating a new reordered list while leaving the original intact)."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🔥 Curveball 1: "Reorder in Groups of K from Both Ends"
> *"Instead of alternating 1 node from front and 1 from back, alternate chunks of $K$ nodes: first $K$ from front, last $K$ from back, next $K$ from front, etc."*
> **Approach:** Generalize the 3-step pattern: split the list into $N/K$ blocks, reverse the block ordering of the second half, and perform a $K$-stride zipper merge.

### 🔥 Curveball 2: "Palindrome Linked List Verification"
> *"Notice that Steps 1 & 2 (find middle, reverse second half) are identical to checking if a linked list is a palindrome. Can we adapt this code to test if a list is a palindrome in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space, and then restore the original list before returning?"*
> **Approach:** Find middle $\to$ reverse second half $\to$ compare values node-by-node $\to$ re-reverse the second half back to original state $\to$ reconnect `slow->next`. Preserves non-destructive caller semantics!

### 🔥 Curveball 3: "Reorder an Immutable or Read-Only Stream"
> *"Suppose nodes are stored in an append-only distributed log where you cannot mutate `next` pointers. You must return an iterator that yields values in the reordered sequence."*
> **Approach:** Use a two-pointer index generator or a small circular buffer of block offsets: compute total count $N$, then map logical index $k$ to source index: if $k$ is even $\to k/2$; if $k$ is odd $\to N - 1 - (k-1)/2$.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended: In-Place 3-Step Pipeline ($\mathcal{O}(1)$ Space)

```cpp
void reorderList(ListNode* head) {
    if (!head || !head->next || !head->next->next) return;

    // 1. Find middle (slow lands on first middle for even lengths)
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // 2. Reverse second half
    ListNode* prev = nullptr;
    ListNode* curr = slow->next;
    slow->next = nullptr; // Crucial: break list into two separate chains

    while (curr) {
        ListNode* nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }

    // 3. Interleave first half (head) and reversed second half (prev)
    ListNode* first = head;
    ListNode* second = prev;
    while (second) {
        ListNode* temp1 = first->next;
        ListNode* temp2 = second->next;

        first->next = second;
        second->next = temp1;

        first = temp1;
        second = temp2;
    }
}
```

### Comparison Table

| Approach | Time | Space | Mental Complexity | When to Pick in an Interview |
|---|---|---|---|---|
| **In-Place 3-Step (Optimal)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ⭐⭐ Medium | ✅ **The FAANG Gold Standard.** Always aim for this. |
| **Vector / Array of Pointers** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ⭐ Low | ⚠️ Great starter pitch: code in 2 mins if nervous, then offer $\mathcal{O}(1)$ upgrade. |
| **Recursion with Head Reference** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ stack | ⭐⭐⭐ High | ❌ Avoid: tricky base cases, high stack overflow risk on $N > 10^4$. |
| **Brute Force (Repeated Tail Finding)** | $\mathcal{O}(N^2)$ | $\mathcal{O}(1)$ | ⭐ Low | ❌ Immediate rejection for $N \ge 10^4$ (TLE). |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

- 🐛 **Forgetting `slow->next = nullptr`:** If you fail to disconnect the tail of the first half, the first half still points into the nodes being reversed. The merge creates a cyclical pointer loop that causes an infinite loop during subsequent list traversals.
- 🐛 **Losing the `next` reference during pointer rewiring:**
  ```cpp
  // WRONG:
  first->next = second;
  second->next = first->next; // BUG: first->next was just overwritten!
  ```
  Always save both advance pointers upfront:
  ```cpp
  ListNode* temp1 = first->next;
  ListNode* temp2 = second->next;
  first->next = second;
  second->next = temp1;
  ```
- 🐛 **Choosing the wrong loop condition for the middle:** Using `while (fast && fast->next)` on even-length lists like `[1, 2, 3, 4]` places `slow` at `3`. Then the first half has 3 nodes `[1, 2, 3]` and the second half has 1 node `[4]`. When you interleave, `1 -> 4 -> 2 -> 3`, you need special case logic. Using `while (fast->next && fast->next->next)` ensures the first half is always $\ge$ the second half, making `while (second)` the only check needed.
- 🐛 **Memory Leaks with Dummy Nodes:** Creating dynamic sentinel nodes like `new ListNode()` without a matching `delete` leaks heap memory. Either use stack-allocated dummy nodes (`ListNode dummy(0);`) or do direct pointer rewiring.

---

## 8. Complexity in Plain English

- **Time Complexity:** $\mathcal{O}(N)$
  - Step 1 (Find Middle): Traverses $N/2$ steps $\to \mathcal{O}(N)$.
  - Step 2 (Reverse Second Half): Traverses $N/2$ nodes $\to \mathcal{O}(N)$.
  - Step 3 (Zipper Merge): Traverses $N/2$ iterations, each doing 4 pointer swaps $\to \mathcal{O}(N)$.
  - Total Time: $\approx \frac{N}{2} + \frac{N}{2} + \frac{N}{2} = 1.5N \approx \mathcal{O}(N)$. For $N = 5 \times 10^4$, this executes in $< 5 \text{ ms}$.
- **Space Complexity:** $\mathcal{O}(1)$ Auxiliary Space
  - Uses only 5 pointer variables (`slow`, `fast`, `prev`, `curr`, `first`, `second`).
  - Total extra memory overhead: $5 \times 8 \text{ bytes} = 40 \text{ bytes}$, well within strict embedded or kernel cache budgets.
