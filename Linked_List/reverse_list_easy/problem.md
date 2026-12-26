# Reverse Linked List (LeetCode 206)

## 1. Problem Summary & The "Aha!" Moment

- **Quick Pitch**: *"Maintain three pointers (`prev`, `curr`, `next_node`) to invert each forward link backward one by one in $\mathcal{O}(1)$ memory, or recurse to the tail and link `head->next->next = head` during stack unwinding."*
- **Problem in Plain English**: Given the `head` of a singly-linked list, invert the direction of all links so that the original tail becomes the new head, and every node points to its original predecessor.
- **The Interviewer's Trap**:
  - *The Orphaned Suffix Bug*: In the iterative approach, candidates frequently write:
    ```cpp
    curr->next = prev; // ❌ Pointer severed!
    curr = curr->next; // ❌ Moves curr backwards to prev!
    ```
    Once you overwrite `curr->next`, the rest of the unreversed list is lost forever in memory! You must cache `ListNode* next_node = curr->next;` **before** pointing `curr->next` backward.
  - *The 2-Node Circular Loop Trap (Recursive)*: In the recursive approach, forgetting `head->next = nullptr;` leaves the original head and its successor pointing at each other (`1 <-> 2`), causing an instant infinite loop and memory crash when traversing the reversed list.
  - *The Space Complexity Bluff*: Candidates often claim recursion takes $\mathcal{O}(1)$ space because *"I didn't allocate any new nodes!"* Big Tech interviewers immediately dock points: every recursive call adds a stack frame to memory, consuming $\mathcal{O}(N)$ auxiliary space!

- **The Core Mental Leap**:
  - **Iteratively**: Imagine a train track where each switch is flipped one car at a time. Keep `prev` behind you, stand on `curr`, save the road ahead in `next_node`, flip the track (`curr->next = prev`), and take one step forward.
  - **Recursively**: Trust that `reverseList(head->next)` has already reversed the entire suffix into a clean chain. All you have to do is make your immediate neighbor point back at you: `head->next->next = head`, then cut your own forward tether: `head->next = nullptr`.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

- 🚗 **Uber (Driver Return-Corridor Route Trace)**:
  *"An Uber Freight driver completes a long-haul multi-stop delivery route logged as a singly-linked list of geographic waypoints ($W_1 \to W_2 \to \dots \to W_n$). For the return trip, the dispatch engine must invert the itinerary into reverse order ($W_n \to \dots \to W_1$) to schedule return pickups without making additional routing API calls."*
- 🏢 **Meta (Messenger Chronological Scrollback Inversion)**:
  *"Facebook Messenger pipes incoming chat messages forward in chronological order ($M_1 \to M_2 \to M_3$). However, the client infinite-scroll UI requests messages in reverse-chronological order (newest to oldest). Invert the in-memory linked chunk in-place with $\mathcal{O}(1)$ memory before rendering."*
- 🔍 **Google (Chrome Session History & Undo Buffer Navigation)**:
  *"Google Chrome manages tab navigation history as a linear state chain. When building a session recovery snapshot or reversing an undo-redo command chain, the browser inverts the pointer chain in memory without reallocating state objects."*
- 📦 **Amazon (Warehouse Delivery Route Return Truck Scheduling)**:
  *"An Amazon delivery van delivers packages in drop order $P_1 \to P_2 \to \dots \to P_n$. On the return leg, it picks up empty plastic totes in the exact reverse sequence $P_n \to \dots \to P_1$. Invert the delivery manifest chain directly in warehouse edge memory."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

*Speak these out loud in the first 60 seconds before typing code:*

1. **Empty List (`head == nullptr`)**:
   - *"If the list is null, there is nothing to reverse. The iterative loop condition `while (curr)` never executes and safely returns `prev` (`nullptr`)."*
2. **Single-Node List (`head->next == nullptr`)**:
   - *"A 1-node list reversed is identical to itself. The iterative loop runs once: `prev` becomes `head`, `head->next` becomes `nullptr`, and `head` is returned."*
3. **Two-Node Boundary (`[1, 2]`)**:
   - *"Verifying link severance: `1->next` points to `nullptr`, `2->next` points to `1`. Returns node `2` with no dangling circular cycles."*
4. **Large Scale Input ($N \ge 10^5$)**:
   - *"If the list contains $100,000$ nodes, a recursive solution will trigger a `StackOverflowError` because typical thread stacks are bounded to 1–8 MB. I will implement the iterative 3-pointer solution for $\mathcal{O}(1)$ space safety."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Interviewer Asks:
*"Why do you recommend the iterative solution over the recursive solution for production code?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Because iterative is **bulletproof against stack exhaustion**:
1. **Auxiliary Space**: Iterative is strictly $\mathcal{O}(1)$ space (3 pointer variables in CPU registers). Recursive consumes $\mathcal{O}(N)$ memory on the execution call stack.
2. **Crash Resilience**: If $N = 10^5$, recursion consumes 100,000 stack frames. Standard thread stack limits (typically 1 MB in C++ or 8 MB in JVM) will crash with a fatal segmentation fault. Iterative handles $10^7$ nodes effortlessly."*

---

### 🗣️ Interviewer Asks:
*"In the recursive solution, explain the exact mechanics of `head->next->next = head; head->next = nullptr;`."*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Suppose we have `1 -> 2 -> 3 -> null`.
When recursion reaches node `3`, it returns `3` as `new_head`.
Now the stack unwinds back to node `2`:
- `head` is `2`.
- `head->next` is `3`.
- Therefore, `head->next->next = head` means `3->next = 2`! We just flipped node 3's pointer backward to node 2.
- Then, `head->next = nullptr` severs node 2's old forward pointer to prevent a 2-node cycle (`2 <-> 3`).
When the stack unwinds back to node `1`, node 2's pointer is flipped to node 1, and node 1's pointer becomes `nullptr`, completing the reversal."*

---

### 🗣️ Interviewer Asks:
*"Can we just swap the node values (`curr->val`) instead of rewiring the pointer links?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Swapping values is an **anti-pattern** in linked list design:
1. **Complexity & Memory**: You would have to extract values into an array, reverse the array, and write them back—costing $\mathcal{O}(N)$ extra memory and $2N$ memory writes.
2. **Pointer Stability Violation**: In production architectures, other services or hash maps may store direct pointers/references to specific `ListNode*` memory addresses. Mutating payloads alters data out from underneath other subscribers, whereas rewiring `next` pointers preserves node identity."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: LeetCode 92 — Reverse Linked List II (Between Left and Right)
- **Prompt**: *"What if you are given `left` and `right` indices and must reverse ONLY the subsegment from position `left` to `right` in a single pass?"*
- **Solution**:
  - Use a `dummy` sentinel node pointing to `head`.
  - Advance a pointer `pre` to index `left - 1` (the node right before the reversal window).
  - Use the **head-insertion** technique: repeatedly move `curr->next` to the front of the sublist:
    ```cpp
    ListNode* curr = pre->next;
    for (int i = 0; i < right - left; i++) {
        ListNode* temp = curr->next;
        curr->next = temp->next;
        temp->next = pre->next;
        pre->next = temp;
    }
    ```
  - Runs in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space in a single pass.

### Curveball 2: LeetCode 25 — Reverse Nodes in k-Group
- **Prompt**: *"Reverse the nodes of a linked list $k$ at a time and return its modified list. If the number of nodes is not a multiple of $k$, left-out nodes at the end should remain as-is."*
- **Solution**:
  - For each group, first look ahead $k$ nodes. If fewer than $k$ nodes remain, do not reverse.
  - Otherwise, detach the $k$-length subsegment, reverse it using the standard 3-pointer logic, and splice it back into the master chain.

### Curveball 3: Palindrome Linked List (LeetCode 234)
- **Prompt**: *"How do you determine if a singly-linked list is a palindrome in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space?"*
- **Solution**:
  1. Find the midpoint using Fast & Slow pointers (`slow` moves 1 step, `fast` moves 2 steps).
  2. Reverse the second half of the list in-place using `reverseList(slow)`.
  3. Compare the first half and the reversed second half node-by-node.
  4. (Optional best practice): Reverse the second half again to restore the original list.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (Iterative 3-Pointer)

```cpp
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* next_node = curr->next; // 1. Save forward road
        curr->next = prev;               // 2. Invert link backward
        prev = curr;                     // 3. Step prev forward
        curr = next_node;                // 4. Step curr forward
    }

    return prev; // Sits on original tail (new head)
}
```

### Trade-off Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Stack Overflow Risk? | Code Simplicity | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Iterative 3-Pointer (Recommended)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ❌ None | Very High (8 lines) | **Always first choice in FAANG** |
| **Recursive Unwinding** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ stack | ⚠️ Yes ($N > 10^5$) | High (5 lines) | When interviewer specifically asks for recursion |
| **Stack of Node Pointers** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ❌ None | Medium | Avoid (wasteful heap memory) |
| **Value Swapping via Vector** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ❌ None | Low | ❌ Anti-pattern; destroys pointer identity |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Returning `curr` Instead of `prev`**:
   - The loop terminates when `curr == nullptr`. If you return `curr`, you return `nullptr`! `prev` is the pointer that holds the new head (the old tail).
2. **Missing `head->next = nullptr` in Recursion**:
   - In recursive reversal, if you omit `head->next = nullptr`, the original head node and node 2 point to each other forever, creating a cycle.
3. **Severing the Pointer Before Caching Next**:
   - Executing `curr->next = prev;` before saving `ListNode* next_node = curr->next;` instantly loses access to the rest of the list.
4. **Incorrect Base Case in Recursion**:
   - Checking only `if (!head) return head;` without `if (!head->next) return head;` causes `reverseList(head->next)` to crash when evaluating `head->next->next` on the tail node.

---

## 8. Complexity in Plain English

- **Time Complexity**: $\mathcal{O}(N)$
  - Exactly $N$ iterations in the while loop.
  - In each iteration, exactly 4 pointer assignments execute.
  - For $N = 5000$, executes in under **$0.01\text{ ms}$** in C++.
- **Space Complexity**:
  - **Iterative**: $\mathcal{O}(1)$ auxiliary space. Only 3 pointers (`prev`, `curr`, `next_node`) residing in CPU registers (24 bytes total).
  - **Recursive**: $\mathcal{O}(N)$ auxiliary space. $N$ stack frames on the call stack (approx. 32–48 bytes per frame $\implies \approx 4.8\text{ MB}$ for $N = 10^5$).
