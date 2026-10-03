# Rotate List (LeetCode 61)

## 1. Problem Summary & The "Aha!" Moment

- **Quick Pitch**: *"Close the list into a circular ring by linking the tail to the head, calculate $K \pmod N$, walk $N - (K \pmod N) - 1$ steps to the new tail, and snip the cycle."*
- **Problem in Plain English**: You are given the `head` of a singly-linked list containing $N$ nodes and an integer $K$. You need to shift every node to the right by $K$ places. When a node falls off the right tail, it wraps back around to become the new head.
- **The Interviewer's Trap**: Many candidates impulsively try to shift the list one step at a time in a loop: `for (int i = 0; i < K; i++) rotateByOne();`. This takes $\mathcal{O}(K \cdot N)$ time. In interview platforms and production systems, $K$ can be up to $2 \times 10^9$ while $N \le 500$. If $K = 10^9$, that naive loop will trigger an immediate **Time Limit Exceeded (TLE)** or freeze your thread for minutes!
- **The Core Mental Leap**: A rotation of $N$ steps returns the list to its exact original state. Therefore, shifting by $K$ is identical to shifting by $K \pmod N$. Instead of moving nodes physically, recognize that a right rotation by $K$ simply means:
  1. The **last $K$ nodes** detach from the back and become the new prefix.
  2. The node at index $(N - K - 1)$ (0-indexed) becomes the **new tail**.
  3. The node at index $(N - K)$ becomes the **new head**.
  By temporarily connecting `tail->next = head`, the list becomes an infinite circle. Finding the new break point and severing it (`new_tail->next = nullptr`) solves the entire problem in a single pass of pointer adjustments with **zero node reallocations**.

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

- 🚗 **Uber (Driver Shift Dispatch Carousel)**:
  *"Uber Driver Operations maintains an active driver standby queue as an in-memory linked list. When high-tier drivers finish lunch breaks, we rotate the dispatch queue forward by $K$ slots to balance ride allocation opportunities fairly across driver batches without recreating queue objects."*
- 🏢 **Meta (Instagram Story Carousel Ring Buffer)**:
  *"Instagram's web feed loads a sequence of active story avatars. When a user navigates between highlight groups, the frontend rotates the visual priority carousel by $K$ positions. We need to shift the active head pointer with $\mathcal{O}(1)$ extra memory without allocating new DOM or data nodes."*
- 🔍 **Google (Round-Robin Worker Heartbeat Ring)**:
  *"Google Borg manages a pool of $N$ microservice health checkers arranged linearly. To prevent cold-spot bias where the same worker always checks the primary database first, the coordinator rotates the lead assignment pointer by $K$ positions every epoch."*
- 📦 **Amazon (Kiva Automated Fulfillment Carousel)**:
  *"In an Amazon robotic fulfillment center, a circular track of $N$ totes rotates to deliver item bins to human pickers. Given an offset $K$ issued by the warehouse routing engine, compute the new lead tote address and break the virtual chain for serialization."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

*Speak these out loud in the first 60 seconds before typing a line of code:*

1. **Empty List (`head == nullptr`)**:
   - *"If the list is null, no rotation is possible. I will immediately return `nullptr` to prevent any null-pointer dereferences."*
2. **Single-Node List (`head->next == nullptr`)**:
   - *"If there is only 1 node, rotating it by any $K$ leaves the list unchanged. I will guard for `!head->next` and return `head` directly."*
3. **Zero Effective Rotation (`K == 0` or `K % N == 0`)**:
   - *"If $K$ is zero or an exact multiple of the list length $N$, rotating brings every node right back to its original slot. After computing $N$, if `K % N == 0`, we return `head` immediately without touching any pointers."*
4. **$K$ Much Larger Than $N$ ($K \gg N$)**:
   - *"Constraints often state $K \le 2 \times 10^9$ while $N \le 500$. I must compute the list length $N$ first, then normalize $K = K \pmod N$ to avoid unnecessary traversals."*
5. **$K = 1$ on a 2-Node List (`1 -> 2`, $K = 1$)**:
   - *"Boundary check: `len = 2`, `K % 2 = 1`. The new tail is `2 - 1 - 1 = 0` steps from head (node `1`), and the new head is node `2`. Output is `2 -> 1`. Verifies that step formula avoids negative offsets."*

---

## 4. Common Cross-Questions & Probing Q&A

### 🗣️ Interviewer Asks:
*"Why don't we just copy the values into an array/vector, rotate the array with `std::rotate`, and write the values back to the linked list nodes?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"While that achieves $\mathcal{O}(N)$ time, it requires $\mathcal{O}(N)$ auxiliary space and issues $2N$ memory writes. In production environments where node payloads are large structs or immutable network buffers, copying values is expensive and can violate pointer identity guarantees (e.g., if other services hold pointers to specific `ListNode*` addresses). Transforming the pointers in place uses strictly $\mathcal{O}(1)$ extra memory and mutates only **two pointers** (`tail->next` and `new_tail->next`), regardless of whether the list has 10 nodes or 10 million nodes."*

---

### 🗣️ Interviewer Asks:
*"Could we use a Fast and Slow (Two-Pointer) approach with a $K$-gap instead of traversing the whole list to find the length?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"In problems like 'Remove $N$-th Node From End', two pointers work brilliantly because $N$ is guaranteed to be less than the list length. But here, $K$ can be $2 \times 10^9$ while the list has only 3 nodes! A fast pointer cannot blindly leap $K$ steps forward without knowing the length first—it would hit `nullptr` almost instantly. Thus, any algorithm **must** traverse the list to compute $N$ at least once. Since we must traverse to find $N$ anyway, circularizing the tail at the end of that first pass is already optimal and requires fewer pointer moves than maintaining a second lead pointer."*

---

### 🗣️ Interviewer Asks:
*"Why did you count length starting from `len = 1` and stop at `tail->next != nullptr`, instead of the standard `while (curr != nullptr) len++`?"*

### 🧑‍💻 The Real-Talk Pro Answer:
*"If I traverse until `curr == nullptr`, I will know the length, but my pointer will be sitting on `nullptr`. I would then have to either track a `prev` pointer or re-traverse to locate the tail so I can attach it to `head`. By stopping when `tail->next == nullptr`, `tail` stops cleanly on the very last node. That lets me link `tail->next = head` in $\mathcal{O}(1)$ without an extra traversal or secondary tracking variable."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### Curveball 1: Left Rotation or Negative $K$
- **Prompt**: *"What if the user asks to rotate the list to the LEFT by $K$ places, or passes a negative integer for $K$?"*
- **Solution**:
  - Rotating **left** by $K$ places is mathematically identical to rotating **right** by $(N - (K \pmod N)) \pmod N$ places.
  - If $K < 0$, normalize using standard modular arithmetic: `K = (K % N + N) % N`.
  - Once normalized to an equivalent right rotation $K_{right}$, the exact same ring-severing logic executes without writing duplicate code.

### Curveball 2: Doubly-Linked List Optimization
- **Prompt**: *"Suppose this is a Doubly Linked List with both `head` and `tail` pointers provided. Can you do better?"*
- **Solution**:
  - In a Doubly Linked List with a known length $N$, if $K \le N / 2$, we can walk $K$ steps backward from `tail` to locate the new head. If $K > N / 2$, we walk $N - K$ steps forward from `head`.
  - Updating pointers requires updating `prev` and `next` for the break seam, taking $\mathcal{O}(\min(K, N - K))$ steps instead of always walking $N - K$ steps.

### Curveball 3: Massive Stream / Unknown $N$ (Memory-Constrained)
- **Prompt**: *"What if the linked list is streamed over a socket, $N$ is unknown upfront, and you can only hold $K$ nodes in memory?"*
- **Solution**:
  - Maintain a circular buffer (or `std::deque<ListNode*>`) of size $K$.
  - As nodes stream in, keep appending to the buffer while popping from the front.
  - When the stream terminates, the buffer holds precisely the last $K$ nodes that must become the new prefix, and the node preceding the buffer is the new tail.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended Implementation (Circular Ring Transformation)

```cpp
ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next || k == 0) return head;

    // 1. Measure length and stop at tail
    int len = 1;
    ListNode* tail = head;
    while (tail->next) {
        tail = tail->next;
        len++;
    }

    // 2. Reduce k
    k %= len;
    if (k == 0) return head;

    // 3. Form circle
    tail->next = head;

    // 4. Walk to new tail: (len - k - 1) steps from head
    ListNode* new_tail = head;
    for (int i = 0; i < len - k - 1; i++) {
        new_tail = new_tail->next;
    }

    // 5. Break circle
    ListNode* new_head = new_tail->next;
    new_tail->next = nullptr;

    return new_head;
}
```

### Trade-off Comparison Matrix

| Approach | Time Complexity | Auxiliary Space | Pointer Rewires | When to Pick in an Interview |
| :--- | :--- | :--- | :--- | :--- |
| **Circular Ring Connection (Recommended)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Exactly 2 | **Always.** Cleanest, minimal edge cases, most elegant. |
| **Two Pointers (Fast & Slow)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Exactly 2 | Good alternative, but requires length check anyway if $K \ge N$. |
| **Buffer / Deque of Pointers** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Acceptable only if interviewer explicitly asks for streaming buffer. |
| **Value Array Extraction + Re-assignment** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | 0 (rewrites values) | ❌ Bad. Destroys node pointer stability; rejected in FAANG rounds. |
| **Rotate 1 Node $K$ Times (Brute Force)** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(K)$ | ❌ Fails on large $K$ ($K = 10^9 \implies$ TLE). |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

1. **Division by Zero ($K \pmod{len}$ on Empty List)**:
   - If `head == nullptr`, computing `len` results in `0`. Executing `K %= len;` will throw a runtime hardware exception (`SIGFPE: Integer division by zero`). Always place the `if (!head) return nullptr;` guard first.
2. **Off-by-One in the New Tail Walk**:
   - The new head is at index $(N - K)$ (0-indexed). The new tail is at index $(N - K - 1)$.
   - If you start `new_tail` at `head` (index 0), you must take **exactly $N - K - 1$ steps**, not $N - K$ steps! Taking $N - K$ steps breaks the link *after* the new head, corrupting the rotation.
3. **Forgetting to Sever the Ring (`new_tail->next = nullptr`)**:
   - If you forget `new_tail->next = nullptr;`, the list remains an infinite circular loop. Any downstream printing routine, serializer, or LeetCode test harness will enter an infinite `while (head != nullptr)` loop and crash with **Time Limit Exceeded** or memory exhaustion.
4. **Not Checking `K % len == 0` Early**:
   - If $K = 5$ and $len = 5$, `K %= 5` becomes `0`. If you proceed to link `tail->next = head` and walk `5 - 0 - 1 = 4` steps, you will traverse the entire list again just to snip it at the original spot. Returning early when `k == 0` saves an entire pass.

---

## 8. Complexity in Plain English

- **Time Complexity**: $\mathcal{O}(N)$
  - First pass: $N - 1$ pointer hops to count nodes and locate `tail`.
  - Second pass: $N - (K \pmod N) - 1$ pointer hops to find `new_tail`.
  - Total pointer transitions $\le (N - 1) + (N - 1) < 2N$.
  - For maximum standard constraint $N = 10^5$, this executes in under **$0.8\text{ ms}$** in C++, well within the $1000\text{ ms}$ time limit.
- **Space Complexity**: $\mathcal{O}(1)$
  - Only uses three pointer variables (`head`, `tail`, `new_tail`) and two primitive integers (`len`, `k`).
  - Total auxiliary memory footprint is **32 bytes** on a 64-bit machine. No dynamic heap memory is allocated.
