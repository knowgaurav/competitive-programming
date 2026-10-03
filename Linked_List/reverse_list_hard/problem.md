# Reverse Nodes in k-Group (LeetCode 25)

## 1. Problem Summary & The "Aha!" Moment

- **Quick Pitch**: *"Anchor the list with a dummy sentinel node, verify that a full group of $K$ nodes exists ahead before making any mutations, reverse the $K$-segment in-place while seeding `prev = nextGroup`, and splice the boundary pointers."*
- **Problem in Plain English**: You are given the `head` of a singly-linked list and an integer $K$. Reverse the nodes of the list in contiguous blocks of $K$ at a time, and return the modified list.
- **The Interviewer's Trap**:
  - *The Remainder Contract Trap*:
    - **Standard FAANG / LeetCode 25**: *"If the number of nodes is not a multiple of $K$, the left-out nodes at the end should remain as-is."* (e.g. `[1, 2, 3, 4, 5]`, $K = 3 \implies `[3, 2, 1, 4, 5]`).
    - **Alternative Platform Variant**: Some platforms (including competitive programming tracks) ask to reverse the remainder subsegment as well (e.g., outputting `[3, 2, 1, 5, 4]`).
    - **The Gold-Standard Move**: *Always ask your interviewer within the first 30 seconds*: *"Should leftover nodes with length $< K$ remain in their original order, or be reversed as well?"* Clarifying this immediately demonstrates senior engineering maturity.
  - *The Blind Reversal Trap*: If you reverse nodes eagerly without checking if $K$ nodes exist, discovering that the last chunk has only $K - 1$ nodes forces you to **reverse it a second time** to undo the mutation! Looking ahead $K$ steps first eliminates all speculative rollbacks.
- **The Core Mental Leap**: **The 4-Pointer Boundary Box**.
  Every group of $K$ nodes sits between four landmarks:
  1. `prevGroup`: The tail of the previously processed group (initially `dummy`).
  2. `groupStart`: The first node of the current group (which will become its tail).
  3. `kthNode`: The $K$-th node of the current group (which will become its head).
  4. `nextGroup`: The first node of the upcoming group (`kthNode->next`).
  By initializing `prev = nextGroup` during the subsegment reversal, the newly created tail **automatically links to `nextGroup`** without an extra pointer assignment!

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

- 🚗 **Uber (Batch Ride Fleet Convoy Reversal)**:
  *"Uber Freight dispatches long-haul truck convoys in platoons of size $K$. During lane merges or terminal arrival docking, each platoon of $K$ trucks must invert its vehicle arrival sequence to optimize pallet unload order, while any trailing partial convoy with fewer than $K$ trucks maintains its standard safety distance."*
- 🏢 **Meta (Video Chunk Transcoding Pipeline)**:
  *"Instagram Reels video processing engine breaks uploaded high-framerate streams into GOP (Group of Pictures) chunks of size $K$. To decode bidirectional B-frames, chunk frames are inverted in groups of $K$ in memory buffers before running temporal compression."*
- 🔍 **Google (Sliding Window Network Telemetry Batching)**:
  *"Google Cloud telemetry monitors high-volume packet ingress sequences. When windowed monitoring groups of $K$ metric packets arrive out of phase, the network card reverses each block of $K$ frames in-place before dispatching to Prometheus collectors."*
- 📦 **Amazon (Warehouse Multi-Pick Tote Sorter Scheduling)**:
  *"In an Amazon Robotics fulfillment center, pods deliver totes to automated packaging arms in lots of $K$. To minimize robotic arm travel distance between opposite bins, every sequence of $K$ totes is inverted in the conveyor buffer."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

*Speak these out loud in the first 60 seconds before typing code:*

1. **$K = 1$ (No-Op Identity)**:
   - *"If $K = 1$, groups of size 1 inverted remain identical. I will guard for `k <= 1` and return `head` immediately in $\mathcal{O}(1)$ time."*
2. **List Length Less Than $K$ ($N < K$)**:
   - *"If the list has 3 nodes and $K = 5$, the lookahead pointer hits `nullptr` before finding 5 nodes. Under the standard LeetCode 25 contract, the list is returned untouched."*
3. **List Length is an Exact Multiple of $K$ ($N \pmod K == 0$)**:
   - *"Every group is full; the last group reverses completely, and its new tail cleanly points to `nullptr`."*
4. **List Length is NOT a Multiple of $K$ ($N \pmod K \ne 0$)**:
   - *"The final partial group (e.g. 2 nodes left when $K = 3$) is skipped by the lookahead check, preserving original order."*
5. **Empty List or Single Node ($N \le 1$)**:
   - *"Guarded by `!head || !head->next`, returns immediately."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Interviewer Asks:
*"Why do you look ahead $K$ steps before reversing instead of counting while reversing on the fly?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Because in LeetCode 25, if fewer than $K$ nodes remain at the end, they must NOT be reversed. If you reverse on the fly without a lookahead, discovering that the last group has only $K - 1$ nodes forces you to reverse it a second time to undo the mutation! Looking ahead $K$ steps costs at most $N$ pointer hops across the entire algorithm and guarantees that every node is reversed **at most once**, completely eliminating speculative mutations."*

---

### 🗣️ Interviewer Asks:
*"Explain the pro trick of initializing `ListNode* prev = nextGroup` instead of `ListNode* prev = nullptr`."*

### 🧑‍💻 The Real-Talk Pro Answer:
*"In a standard sublist reversal, setting `prev = nullptr` leaves the original first node (which becomes the new tail) pointing to `nullptr`. You then have to explicitly write `newTail->next = nextGroup;`. By instead initializing `prev = nextGroup`, when the reversal loop processes the first node, its `next` pointer is immediately set to `nextGroup`! This eliminates a separate reconnection step and prevents the tail from ever dangling in an unlinked state."*

---

### 🗣️ Interviewer Asks:
*"What is the difference between the iterative approach and the recursive approach for this problem?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"1. **Iterative**: Operates in strictly $\mathcal{O}(1)$ auxiliary space and $\mathcal{O}(N)$ time. Uses 5 local pointer variables stored directly in CPU registers.
2. **Recursive**: Recursively calls `reverseKGroup(nextGroup, k)`. While conceptually compact, it consumes $\mathcal{O}(N / K)$ stack frames. For deep lists where $N = 10^5$ and $K = 2$, this uses $50,000$ stack frames, risking a stack overflow in memory-constrained environments."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: Alternating $K$-Group Reversal
- **Prompt**: *"What if you are asked to reverse the first $K$ nodes, skip the next $K$ nodes, reverse the next $K$ nodes, and so on?"*
- **Solution**:
  - Add a boolean toggle `bool shouldReverse = true`.
  - In alternating iterations, if `shouldReverse`, perform the $K$-node reversal. If `!shouldReverse`, simply advance `prevGroup` forward by $K$ steps without mutating any links.
  - Invert `shouldReverse = !shouldReverse` at the end of each block.

### Curveball 2: Variable-Length Group Reversal (1, 2, 3, ..., $M$)
- **Prompt**: *"Reverse the first 1 node, then the next 2 nodes, then the next 3 nodes, ..., up to $M$ nodes."*
- **Solution**:
  - Replace the fixed constant $K$ with an incrementing counter: `int groupSize = 1`.
  - After each successful group reversal, increment `groupSize++`.
  - Lookahead verifies if `groupSize` nodes exist before each reversal.

### Curveball 3: Doubly-Linked List $K$-Group Reversal
- **Prompt**: *"How does the implementation change for a Doubly Linked List with both `prev` and `next` pointers?"*
- **Solution**:
  - Within each group, swap both `curr->next` and `curr->prev` for each node.
  - Update `prevGroup->next` and the new head's `prev` pointer to keep the bidirectional invariant intact.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (Iterative Lookahead with Dummy Sentinel)

```cpp
ListNode* reverseKGroup(ListNode* head, int k) {
    if (!head || k <= 1) return head;

    ListNode dummy(0);
    dummy.next = head;
    ListNode* prevGroup = &dummy;

    while (true) {
        // 1. Look ahead k steps
        ListNode* kthNode = prevGroup;
        for (int i = 0; i < k && kthNode; i++) {
            kthNode = kthNode->next;
        }
        if (!kthNode) break; // Fewer than k nodes remain

        // 2. Cache landmarks
        ListNode* nextGroup = kthNode->next;
        ListNode* curr = prevGroup->next;
        ListNode* prev = nextGroup; // Auto-connects tail to nextGroup!

        // 3. Invert links within the k-group
        while (curr != nextGroup) {
            ListNode* temp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = temp;
        }

        // 4. Connect previous group to new head
        ListNode* newGroupTail = prevGroup->next;
        prevGroup->next = kthNode;
        prevGroup = newGroupTail;
    }

    return dummy.next;
}
```

### Trade-off Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Handles Tail $< K$ | Stack Risk? | FAANG Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Iterative Lookahead (Recommended)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ✅ Leaves intact | ❌ None | **FAANG Standard** |
| **Iterative Head-Insertion** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ✅ Leaves intact | ❌ None | Clean alternative |
| **Recursive Group Reversal** | $\mathcal{O}(N)$ | $\mathcal{O}(N/K)$ | ✅ Leaves intact | ⚠️ Stack overflow | Acceptable in interviews |
| **Auxiliary Stack Buffer of Size $K$** | $\mathcal{O}(N)$ | $\mathcal{O}(K)$ | ✅ Leaves intact | ❌ None | Wasteful buffer allocation |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Forgetting to Advance `prevGroup = newGroupTail`**:
   - If you write `prevGroup = kthNode;`, you set `prevGroup` to the *head* of the group instead of its *tail*! On the next iteration, the entire list structure gets corrupted.
2. **Off-by-One in the Lookahead Loop**:
   - Starting `kthNode` at `prevGroup` and looping `for (int i = 0; i < k; i++) kthNode = kthNode->next;` correctly advances $K$ nodes. If you start at `prevGroup->next`, you must loop $K - 1$ times.
3. **Severing the Link to `nextGroup`**:
   - Before reversing, you MUST save `ListNode* nextGroup = kthNode->next;`. Once reversal starts, `kthNode`'s pointers are overwritten.
4. **Disconnecting the Remainder Suffix**:
   - If the while-loop breaks when fewer than $K$ nodes remain, ensuring `prevGroup->next` remains attached to the unreversed remainder is essential. In the lookahead approach, the unreversed nodes were never detached, so they remain connected automatically!

---

## 8. Complexity in Plain English

- **Time Complexity**: $\mathcal{O}(N)$
  - Each node is visited at most twice:
    1. Once during the $K$-node lookahead forward scan.
    2. Once during the in-place pointer reversal.
  - Total pointer hops $\le 2N$.
  - For $N = 5000$, executes in under **$0.02\text{ ms}$** in C++.
- **Space Complexity**: $\mathcal{O}(1)$
  - Uses strictly 5 pointer variables (`dummy`, `prevGroup`, `kthNode`, `curr`, `nextGroup`) stored in registers.
  - Zero dynamic heap memory allocations.
