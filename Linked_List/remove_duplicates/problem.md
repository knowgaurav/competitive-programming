# Remove Duplicates from Sorted List (LeetCode 83)

## 1. Problem Summary & The "Aha!" Moment

- **Quick Pitch**: *"Since the list is already sorted, all duplicates are strictly adjacent; inspect `curr->val == curr->next->val`, and if equal, snip out `curr->next` without advancing `curr` until the duplicate streak ends."*
- **Problem in Plain English**: You are given the `head` of a sorted singly-linked list. Delete all duplicate nodes so that every distinct value appears exactly once, keeping the list in sorted order.
- **The Interviewer's Trap**:
  - *The Premature Advance Bug*: Inexperienced candidates write:
    ```cpp
    if (curr->val == curr->next->val) {
        curr->next = curr->next->next;
        curr = curr->next; // ❌ BUG! Premature advancement!
    }
    ```
    If an input has three or more identical values (e.g. `[1, 1, 1, 2]`), moving `curr` forward immediately skips inspecting the subsequent duplicates, outputting `[1, 1, 2]` instead of `[1, 2]`.
- **The Core Mental Leap**: **Conditional Pointer Advancement**.
  - If a duplicate is detected: **advance the link, NOT the pointer** (`curr->next = curr->next->next`). `curr` must stay parked on the anchor node to test the *next* incoming element.
  - If the next element is distinct: **advance the pointer** (`curr = curr->next`).

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

- 🚗 **Uber (GPS Breadcrumb Ping Debouncing)**:
  *"Uber driver mobile apps stream chronological telemetry pings (timestamp, lat, long, speed). When a vehicle sits at a red light or in gridlock traffic, consecutive pings emit the exact same stationary GPS coordinates. Prune adjacent duplicate coordinate records in the in-memory ingest queue before flushing to the database."*
- 🏢 **Meta (Activity Feed Notification Collapsing)**:
  *"On Facebook/Instagram, multiple rapid 'likes' or reaction websockets on the same story can generate back-to-back duplicate event nodes in a user's chronological notification stream. Deduplicate consecutive events in real time to show a single collapsed notification."*
- 🔍 **Google (Search Crawler URL Redirect Collapse)**:
  *"Googlebot's web crawling pipeline receives sorted URL redirection chains. When consecutive HTTP 301/302 redirects ping identical canonical host identifiers, deduplicate consecutive redirect hops in memory before persisting to Bigtable SSTables."*
- 📦 **Amazon (Warehouse Conveyor RFID Sorter Scans)**:
  *"In automated fulfillment centers, packages passing under high-speed RFID overhead scanners trigger 3 to 5 duplicate scans within milliseconds for the same tote ID. Deduplicate consecutive scanner events in the live dispatch chain to prevent multi-picking errors."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

*Speak these out loud in the first 60 seconds before typing code:*

1. **Empty List (`head == nullptr`)**:
   - *"If the list is empty, there are no duplicates to remove. I will return `nullptr` immediately to prevent dereferencing a null pointer."*
2. **Single-Node List (`head->next == nullptr`)**:
   - *"A list with 1 node cannot contain duplicates. Returning `head` directly avoids any loop overhead."*
3. **All Nodes Identical (`[1, 1, 1, 1, 1]`)**:
   - *"All elements share the same value. The anchor node `1` remains stationary while its `next` pointer repeatedly cuts out duplicate after duplicate until reaching `nullptr`. The output is simply `[1]`."*
4. **No Duplicates Present (`[1, 2, 3, 4, 5]`)**:
   - *"Every comparison `curr->val == curr->next->val` evaluates to false. `curr` steps forward linearly without altering any links, cleanly verifying that no unnecessary mutations occur."*
5. **Duplicates Clustered at the Tail (`[1, 2, 3, 3, 3]`)**:
   - *"Ensures the loop boundary condition `curr && curr->next` terminates cleanly when the last duplicate is severed and `curr->next` becomes `nullptr`."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Interviewer Asks:
*"In 'Remove Nth Node' and 'Rotate List', we used a dummy sentinel node. Why don't we need a dummy node here?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Because in this problem, the **first occurrence** of every value is guaranteed to survive! In particular, the very first node `head` will NEVER be deleted—even if its value is duplicated down the line. Since the identity of `head` is immutable and always valid, we don't need a dummy node to guard against head deletion. (However, in the follow-up problem **LeetCode 82**, where ALL nodes with duplicate values must be eradicated, a dummy sentinel node becomes mandatory)."*

---

### 🗣️ Interviewer Asks:
*"What is the difference between a single while-loop versus a nested while-loop (e.g. `while(next_node && next_node->val == curr->val)`)?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"Both achieve identical $\mathcal{O}(N)$ aggregate amortized time. In the nested approach, the inner loop drains the entire streak of duplicates at once. In the single while-loop:
```cpp
while (curr && curr->next) {
    if (curr->val == curr->next->val) { ... }
    else { curr = curr->next; }
}
```
The state machine is cleaner, branch predictability is higher, and the code is half the length with fewer local tracking pointers."*

---

### 🗣️ Interviewer Asks:
*"What if the linked list was NOT sorted? How would your solution change?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"If the list is unsorted, duplicate values are no longer contiguous. We have three architectural trade-offs:
1. **Hash Table (`std::unordered_set<int>`)**: Traverse once, inserting values into the set. If seen, delete node. Runs in $\mathcal{O}(N)$ time and $\mathcal{O}(N)$ auxiliary space.
2. **Merge Sort + Dedup**: Sort the linked list in $\mathcal{O}(N \log N)$ time and $\mathcal{O}(\log N)$ stack space, then apply this $\mathcal{O}(N)$ sorted dedup.
3. **Two-Pointer Runner Technique (Space-Constrained Embedded System)**: For every node `curr`, run a secondary pointer `runner` from `curr` to the end of the list. Runs in $\mathcal{O}(N^2)$ time but strictly $\mathcal{O}(1)$ space."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: LeetCode 82 — Remove ALL Nodes That Have Duplicates
- **Prompt**: *"What if we want to delete ALL nodes that have duplicate numbers, leaving ONLY distinct numbers from the original list? (e.g., `1 -> 2 -> 3 -> 3 -> 4 -> 4 -> 5` $\implies$ `1 -> 2 -> 5`)"*
- **Solution**:
  - We MUST introduce a `dummy` sentinel node: `ListNode dummy(0, head); ListNode* prev = &dummy;`.
  - While traversing, if `curr->next && curr->val == curr->next->val`, run a while-loop to skip *all* nodes with that value.
  - Link `prev->next = curr->next` (completely bypassing the duplicated value).
  - Only advance `prev = prev->next` when no duplicates occurred.

### Curveball 2: Retain at Most $K$ Occurrences of Each Value
- **Prompt**: *"What if each element is allowed to appear at most $K$ times (e.g., $K = 2$)? If an element appears 4 times, keep only 2."*
- **Solution**:
  - Maintain a counter `count = 1`.
  - While `curr->next && curr->val == curr->next->val`:
    - Increment `count++`.
    - If `count > K`, delete `curr->next` and rewire `curr->next = curr->next->next`.
    - Else, advance `curr = curr->next`.
  - When `curr->val != curr->next->val`, reset `count = 1` and advance `curr = curr->next`.

### Curveball 3: Streaming Deduplication with Large Payloads
- **Prompt**: *"What if each node contains a 1 MB binary payload and data streams continuously from a socket? How do you optimize memory cache throughput?"*
- **Solution**:
  - Immediately call `delete duplicate` to release the 1 MB heap buffer rather than letting disconnected nodes linger.
  - Avoid copying values: rewire the pointers directly so the 1 MB memory buffer never moves in RAM.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (Lookahead Without Advance)

```cpp
ListNode* deleteDuplicates(ListNode* head) {
    ListNode* curr = head;

    while (curr != nullptr && curr->next != nullptr) {
        if (curr->val == curr->next->val) {
            ListNode* dup = curr->next;
            curr->next = curr->next->next;
            delete dup; // Free heap memory in C++
        } else {
            curr = curr->next;
        }
    }

    return head;
}
```

### Trade-off Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Code Lines | Memory Cleanup | Interview Pick |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **In-Place Lookahead (Recommended)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ~10 lines | Explicit `delete` | **FAANG Standard** |
| **Nested Skip Loop** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | ~15 lines | Explicit `delete` | Good, but more verbose |
| **Hash Set (`unordered_set`)** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | ~12 lines | Explicit `delete` | ❌ Wasteful for sorted list |
| **Recursion** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ stack | ~6 lines | Hard to clean memory | ❌ Risk of stack overflow |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Unconditional Advancement (`curr = curr->next`)**:
   - The single most common bug. If you advance `curr` on a duplicate match, input `[1, 1, 1]` outputs `[1, 1]`. Only advance `curr` in the `else` branch!
2. **Missing `curr->next != nullptr` in While-Loop Condition**:
   - Evaluating `curr->val == curr->next->val` when `curr->next` is `nullptr` causes an immediate null-pointer dereference (`SIGSEGV`). Always check `while (curr && curr->next)`.
3. **C++ Memory Leak (Dangling Unlinked Nodes)**:
   - Severing `curr->next = curr->next->next;` unlinks the node from the chain, but its heap memory remains allocated. In C++, always save `ListNode* dup = curr->next;` and execute `delete dup;`.
4. **Deleting the Anchor Instead of the Duplicate**:
   - Trying to delete `curr` requires updating the preceding node, which a singly-linked list cannot easily do. Always keep `curr` as the anchor and delete `curr->next`.

---

## 8. Complexity in Plain English

- **Time Complexity**: $\mathcal{O}(N)$
  - In each step of the while-loop, we either delete a node (`curr->next`) or advance `curr` to the next distinct node.
  - No node is inspected more than twice.
  - Total pointer operations $\le 2N \implies \mathcal{O}(N)$.
  - For $N = 300$, runs in **$< 0.001\text{ ms}$** in C++.
- **Space Complexity**: $\mathcal{O}(1)$
  - Uses only 1 tracking pointer (`curr`) and 1 temporary pointer (`dup`).
  - Total auxiliary memory footprint is **16 bytes** on a 64-bit architecture.
