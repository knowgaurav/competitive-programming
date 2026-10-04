# 🔗 Intersection of Two Linked Lists — The Switcheroo Dance

**Difficulty:** Medium · **Pattern:** Two-Pointer Path Equalization, Reference Equality, Phase Cancellation.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are **hypothetical teaching analogies to build intuition, not claims about internal system implementations**.

**Contract:** `getIntersectionNode(headA, headB)` returns the pointer to the **very first node** where list A and list B merge into a shared tail, or `nullptr` if the lists are completely disjoint. The lists are guaranteed to be singly-linked and acyclic.

---

## 1. The Switcheroo — The "Aha!" Moment

![Diagram 1: Core Mental Leap](./assets/diagram1_the_switcheroo_mental_leap.svg)

Let's break this down together. Stand with me at the whiteboard for a moment.

When two linked lists merge into a "Y" shape, they share a common suffix of length $c$. But their independent prefixes before the merge can have wildly different lengths: say List A has $a$ unique nodes and List B has $b$ unique nodes.

If you place a runner at `headA` and another at `headB` and tell them to march forward at the exact same speed:
- Runner A reaches the merge node after $a$ steps.
- Runner B reaches the merge node after $b$ steps.

Because $a \neq b$, **they cross the intersection at different times!** They miss each other like two ships passing in the night.

So, how do we make them arrive at the intersection gate at the **exact same tick** without pre-counting the lengths?

### The Mental Leap: The Swap Trick
Think of two friends walking two uneven running tracks:
1. Friend A runs Track A ($a + c$ nodes), hits the end (`nullptr`), and immediately **jumps to the starting line of Track B**.
2. Friend B runs Track B ($b + c$ nodes), hits the end (`nullptr`), and immediately **jumps to the starting line of Track A**.

Now let's check their pedometers when they meet at the shared tail:
- **Friend A's total distance:** $a + c + b$
- **Friend B's total distance:** $b + c + a$

Look at the symmetry: $a + c + b \equiv b + c + a$!

By swapping tracks when they fall off the end, **each pointer traverses both prefixes**. The length disparity $|a - b|$ is completely neutralized. They are guaranteed to step onto the intersection node together in lockstep!

> **Mental Hook:** *"You walk my path, I'll walk yours — when we finish each other's tracks, we meet at the finish line."*

---

## 2. Pointer Trace — Step by Step

![Diagram 2: Two-Pointer Traversal Synchronization](./assets/diagram2_pointer_trace_synchronization.svg)

Let's walk through the exact trace from the diagram with concrete values:
- **List A:** `[4] → [1] → [8] → [4] → [5] → nullptr` ($a = 2, c = 3$, total length = 5)
- **List B:** `[5] → [6] → [1] → [8] → [4] → [5] → nullptr` ($b = 3, c = 3$, total length = 6)
- **Shared Tail:** `[8] → [4] → [5]`

Watch the pointers `pA` and `pB` tick by tick:

| Tick | `pA` Location | `pB` Location | What Happened Behind the Scenes |
| :---: | :--- | :--- | :--- |
| **0** | Node `4` (List A) | Node `5` (List B) | Both start at their respective heads. `pA != pB`. |
| **1** | Node `1` (List A) | Node `6` (List B) | Both step forward by 1 hop. |
| **2** | Node `8` (Shared Tail) | Node `1` (List B) | `pA` enters shared tail; `pB` is still in prefix B. |
| **3** | Node `4` (Shared Tail) | Node `8` (Shared Tail) | `pB` enters shared tail; `pA` is 1 step ahead. |
| **4** | Node `5` (Shared Tail) | Node `4` (Shared Tail) | `pA` hits last node of tail; `pB` is at node 4. |
| **5** | **`nullptr` ➔ Jumps to `headB` (`5`)** | Node `5` (Shared Tail) | `pA` falls off end! Instantly redirected to `headB`. |
| **6** | Node `6` (List B) | **`nullptr` ➔ Jumps to `headA` (`4`)** | `pB` falls off end! Instantly redirected to `headA`. |
| **7** | Node `1` (List B) | Node `1` (List A) | **Lengths aligned!** Both are exactly 1 hop before node `8`. |
| **8** | **Node `8` (Shared Tail)** | **Node `8` (Shared Tail)** | **COLLISION! `pA == pB`! Return Node `8`.** |

### Notice What Happened at Ticks 5 and 6
At Tick 5, `pA` hit `nullptr` and jumped to `headB`, while `pB` still had 1 hop remaining in its own list. 

That 1-tick delay for `pB` **absorbed the exact 1-node length disparity** ($3 - 2 = 1$). By Tick 7, the phase shift was gone, and at Tick 8, both pointers stepped onto `[8]` simultaneously!

```cpp
// The entire traversal engine in 4 lines:
while (a != b) {
    a = (a == nullptr) ? headB : a->next;
    b = (b == nullptr) ? headA : b->next;
}
return a; // Either the meeting node, or nullptr if disjoint!
```

---

## 3. The Interview Traps: Why Naive Checks & Negation Fail

![Diagram 3: Why Value Negation & Naive Checks Fail](./assets/diagram3_why_naive_and_negation_fail.svg)

Let's slow down and look at three landmines that trip up candidates in Big Tech interviews:

### Trap 1: Confusing Value Equality with Reference Equality
A common beginner instinct is:
```cpp
while (a->val != b->val) // ❌ DEADLY BUG
```
Two distinct nodes in separate lists can easily share the same value (e.g. Node A has `val = 1` at address `0x108`, and Node B has `val = 1` at address `0x950`). 

Comparing values produces an immediate **false positive**! In DSA and production systems, "intersection" strictly means **sharing the same physical node in memory** (`a == b`), not having the same number written on the door.

### Trap 2: The Value Negation Trick (`curr->val *= -1`)
Some candidates try to avoid extra space by flipping the sign of values in List A, then walking List B looking for the first negative number.

Here is why this fails Big Tech code review instantly:
1. **The Zero Bug:** If a node holds `0`, `0 * -1 = 0`. The node is never marked! If node `0` is the merge point, the algorithm walks right past it.
2. **The Negative Numbers Bug:** If a node already contains `-5`, multiplying by `-1` produces `+5`. It turns positive, so List B ignores it.
3. **Destructive Input Mutation:** You permanently mutate and corrupt the caller's data structure. In any multi-threaded server (e.g. Uber dispatch, Meta newsfeed), mutating a shared read-only list causes catastrophic race conditions.

### Trap 3: The HashSet Fallback (`unordered_set<ListNode*>`)
Inserting all node pointers of List A into a hash set and checking membership with List B is logically correct, but:
- It costs $\mathcal{O}(N)$ extra heap memory.
- In C++, `std::unordered_set` incurs 24–32 bytes of node bucket overhead per entry and causes CPU cache thrashing.
- The very first follow-up from Google or Meta is always: *"Can you optimize this to $\mathcal{O}(1)$ auxiliary memory?"*

The two-pointer switcheroo uses exactly two pointer variables (16 bytes on a 64-bit architecture) and zero heap allocations.

---

## 4. Mathematical Synchronization & The Disjoint Termination Guarantee

![Diagram 4: Mathematical Synchronization & Length Difference Alignment](./assets/diagram4_mathematical_proof_and_disjoint_case.svg)

### The Candidate's Fear: "Will it loop forever if lists never meet?"
This is the number one question interviewers ask to test your depth:
> *"What if List A and List B are completely disjoint parallel lists? Doesn't swapping them cause an infinite ping-pong loop?"*

Let's prove why it **never** loops infinitely.

Suppose List A has length $m$ and List B has length $n$, and they **never intersect** ($c = 0$):
- Runner `pA` visits $m$ nodes of List A $\to$ hits `nullptr` $\to$ jumps to `headB` $\to$ visits $n$ nodes of List B $\to$ **hits `nullptr`**.
  - Total steps taken by `pA`: $m + n$.
- Runner `pB` visits $n$ nodes of List B $\to$ hits `nullptr` $\to$ jumps to `headA` $\to$ visits $m$ nodes of List A $\to$ **hits `nullptr`**.
  - Total steps taken by `pB`: $n + m$.

At step $m + n$:
$$\texttt{pA} == \texttt{nullptr} \quad \text{AND} \quad \texttt{pB} == \texttt{nullptr}$$

Because both pointers equal `nullptr` at the exact same tick, the condition `while (a != b)` evaluates to `while (nullptr != nullptr)`, which is **FALSE**!

The loop terminates cleanly, exits, and returns `a` (which is `nullptr`). It makes at most one swap per pointer and terminates in exactly $m + n$ hops.

---

## 5. Alternative: Length-Difference Counting

Before you write the 5-line switcheroo, mention the two-pass length-difference approach to your interviewer:
1. Walk List A to find length $L_A$. Walk List B to find length $L_B$.
2. Compute the difference $\Delta = |L_A - L_B|$.
3. Fast-forward the pointer on the longer list by $\Delta$ steps so both pointers are equidistant from the end.
4. Walk both in lockstep until `a == b`.

### Trade-Off Matrix

| Dimension | Two-Pointer Switcheroo | Length-Difference Counting | HashSet Approach |
| :--- | :--- | :--- | :--- |
| **Time Complexity** | $\mathcal{O}(N + M)$ | $\mathcal{O}(N + M)$ | $\mathcal{O}(N + M)$ |
| **Space Complexity** | $\mathcal{O}(1)$ (16 bytes) | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ heap memory |
| **Passes over Data** | 1 logical interleaved pass | 2 explicit passes | 1 pass A + 1 pass B |
| **Code Length** | ~5 lines | ~25 lines | ~12 lines |
| **Code Simplicity** | ⭐⭐⭐ Highly elegant | ⭐⭐ Moderate boilerplate | ⭐⭐ Extra container |
| **Input Mutation** | Zero (ReadOnly safe) | Zero (ReadOnly safe) | Zero (ReadOnly safe) |

---

## 6. Interview Flashcard & Complete Production Code

![Flashcard: 30-Second Rapid Interview Pitch](./assets/diagram5_interview_flashcard.svg)

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :---: | :--- | :--- | :--- |
| **1** | Empty Input Guard | Early exit on null lists | *"If either head is null, an intersection is impossible; return null immediately."* |
| **2** | Two Runner Pointers | Pointers start at respective heads | *"Initialize pointer a at headA and pointer b at headB using O(1) extra space."* |
| **3** | Pointer Identity Check | Reference equality, never value | *"Loop while `a != b` — comparing memory addresses to guarantee true object identity."* |
| **4** | The Switcheroo Ternary | Swapping heads cancels length delta | *"Advance each pointer; if one hits null, redirect it to the OTHER list's head."* |
| **5** | Simultaneous Collision | Meet at merge node or both hit null | *"Both traverse `a + b + c` steps. They meet at the intersection node or both hit null if disjoint."* |

**One-Breath Interview Pitch:**
> *"I use two runner pointers starting at `headA` and `headB`. In each tick, each pointer advances one node. When a pointer reaches the end (`nullptr`), it restarts at the head of the opposite list. Because both pointers traverse exactly $L_A + L_B$ steps, the length difference is neutralized, and they collide at the first shared node in lockstep. If the lists never meet, both reach `nullptr` simultaneously after $m + n$ hops. This runs in $\mathcal{O}(N + M)$ time with $\mathcal{O}(1)$ memory and zero input mutation."*

---

### Complete Clean Production Implementation

```cpp
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

/**
 * @brief Finds the first intersection node between two singly-linked lists.
 * 
 * Time Complexity:  O(N + M) - each pointer traverses at most N + M steps.
 * Space Complexity: O(1)     - only two pointer variables (16 bytes).
 * 
 * Invariant: 
 * Runner A traverses: (prefixA) + (sharedTail) + (prefixB)
 * Runner B traverses: (prefixB) + (sharedTail) + (prefixA)
 * Since both path lengths are identical, they meet at the merge node.
 * If disjoint, both hit nullptr simultaneously after N + M hops.
 */
ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
    // Edge case: if either list is empty, no intersection can exist.
    if (!headA || !headB) return nullptr;

    ListNode *a = headA;
    ListNode *b = headB;

    // Loop until the pointers meet (reference equality).
    while (a != b) {
        // When pointer 'a' reaches the end, redirect it to headB.
        // Otherwise, move to the next node.
        a = (a == nullptr) ? headB : a->next;

        // When pointer 'b' reaches the end, redirect it to headA.
        // Otherwise, move to the next node.
        b = (b == nullptr) ? headA : b->next;
    }

    // 'a' is either the intersection node or nullptr (if disjoint).
    return a;
}

// Helper to construct a singly-linked list from vector values
ListNode* buildList(const vector<int> &nums) {
    if (nums.empty()) return nullptr;
    ListNode* head = new ListNode(nums[0]);
    ListNode* curr = head;
    for (size_t i = 1; i < nums.size(); ++i) {
        curr->next = new ListNode(nums[i]);
        curr = curr->next;
    }
    return head;
}

// Helper to construct intersecting test lists
pair<ListNode*, ListNode*> buildIntersectingLists(
    const vector<int> &listA, 
    const vector<int> &listB, 
    int skipA, 
    int skipB
) {
    ListNode* headA = buildList(listA);
    if (skipA == -1 && skipB == -1) {
        ListNode* headB = buildList(listB);
        return {headA, headB};
    }

    vector<int> bPrefix;
    for (int i = 0; i < skipB; ++i) {
        bPrefix.push_back(listB[i]);
    }
    ListNode* headB = buildList(bPrefix);

    ListNode* joinA = headA;
    for (int i = 0; i < skipA && joinA; ++i) {
        joinA = joinA->next;
    }

    if (!headB) {
        headB = joinA;
    } else {
        ListNode* currB = headB;
        while (currB->next) {
            currB = currB->next;
        }
        currB->next = joinA;
    }

    return {headA, headB};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> listA(n);
    for (int i = 0; i < n; ++i) cin >> listA[i];

    int m;
    if (!(cin >> m)) return 0;
    vector<int> listB(m);
    for (int i = 0; i < m; ++i) cin >> listB[i];

    int skipA, skipB;
    if (!(cin >> skipA >> skipB)) return 0;

    auto [headA, headB] = buildIntersectingLists(listA, listB, skipA, skipB);

    ListNode* intersection = getIntersectionNode(headA, headB);

    if (intersection) {
        cout << intersection->val << "\n";
    } else {
        cout << "-1\n";
    }

    return 0;
}
```

**Example Input:**
```text
5
4 1 8 4 5
6
5 6 1 8 4 5
2 3
```

**Example Output:**
```text
8
```
