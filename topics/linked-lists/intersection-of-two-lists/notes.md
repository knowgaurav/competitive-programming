---
type: support
title: Intersection of Two Lists — Notes
parent_problem: '[[topics/linked-lists/intersection-of-two-lists/problem]]'
topic: linked_list
---

# 🔗 Intersection of Two Linked Lists — The Switcheroo Dance

[Intersection of Two Lists](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** Two-Pointer Path Equalization, Reference Equality, Phase Cancellation.

**Interview practice:** Uber, Meta, Google, Amazon. Company stories below are **hypothetical teaching analogies to build intuition, not claims about internal system implementations**.

**Contract:** `getIntersectionNode(headA, headB)` returns the pointer to the **very first node** where list A and list B merge into a shared tail, or `nullptr` if the lists are completely disjoint. The lists are guaranteed to be singly-linked and acyclic.

---

## 1. The Switcheroo — The "Aha!" Moment

![Diagram 1: Core Mental Leap](assets/diagram1_the_switcheroo_mental_leap.svg)

Let's break this down together. Stand with me at the whiteboard for a moment.

When two linked lists merge into a "Y" shape, they share a common suffix of length $c$. But their independent prefixes before the merge can have wildly different lengths: say List A has $a$ unique nodes and List B has $b$ unique nodes.

If you place a runner at `headA` and another at `headB` and tell them to march forward at the exact same speed:
- Runner A reaches the merge node after $a$ steps.
- Runner B reaches the merge node after $b$ steps.

When $a \neq b$, **they cross the intersection at different times!** They miss each other like two ships passing in the night.

So, how do we make them arrive at the intersection gate at the **exact same tick** without pre-counting the lengths?

### The Mental Leap: The Swap Trick
Think of two friends walking two uneven running tracks:
1. Friend A runs Track A ($a + c$ nodes), reaches `nullptr`, and **jumps to the starting line of Track B on the next loop update**.
2. Friend B runs Track B ($b + c$ nodes), reaches `nullptr`, and **jumps to the starting line of Track A on the next loop update**.

Now let's check their pedometers when they meet at the shared tail:
- **Friend A's loop updates:** $a + c + 1 + b$
- **Friend B's loop updates:** $b + c + 1 + a$

Look at the symmetry: $a + c + 1 + b = b + c + 1 + a$! The extra $1$ counts the update from `nullptr` to the other head; reaching null and switching heads are separate ticks.

This count applies when the prefixes have different lengths. If $a = b$, the pointers already align and meet after $a$ updates on the first pass. If both heads are the same node, they meet at tick 0.

By swapping tracks when they fall off the end, **each pointer traverses both prefixes**. The length disparity $|a - b|$ is completely neutralized. They are guaranteed to step onto the intersection node together in lockstep!

> **Mental Hook:** *"You walk my path, I'll walk yours — when we finish each other's tracks, we meet at the finish line."*

---

## 2. Pointer Trace — Step by Step

![Diagram 2: Two-Pointer Traversal Synchronization](assets/diagram2_pointer_trace_synchronization.svg)

Let's walk through the exact trace from the diagram with concrete values:
- **List A:** `[4] → [1] → [8] → [4] → [5] → nullptr` ($a = 2, c = 3$, total length = 5)
- **List B:** `[5] → [6] → [1] → [8] → [4] → [5] → nullptr` ($b = 3, c = 3$, total length = 6)
- **Shared Tail:** `[8] → [4] → [5]`

The diagram gives each node an identity: `A1(4), A2(1)`, `B1(5), B2(6), B3(1)`, and shared nodes `C1(8), C2(4), C3(5)`. The number in parentheses is its value. `A2` and `B3` both hold `1`, but they are different objects.

Watch the pointers `pA` and `pB` tick by tick:

| Tick | `pA` Location | `pB` Location | What Happened Behind the Scenes |
| :---: | :--- | :--- | :--- |
| **0** | Node `4` (List A) | Node `5` (List B) | Both start at their respective heads. `pA != pB`. |
| **1** | Node `1` (List A) | Node `6` (List B) | Both step forward by 1 hop. |
| **2** | Node `8` (Shared Tail) | Node `1` (List B) | `pA` enters shared tail; `pB` is still in prefix B. |
| **3** | Node `4` (Shared Tail) | Node `8` (Shared Tail) | `pB` enters shared tail; `pA` is 1 step ahead. |
| **4** | Node `5` (Shared Tail) | Node `4` (Shared Tail) | `pA` hits last node of tail; `pB` is at node 4. |
| **5** | **`nullptr`** | Node `5` (Shared Tail) | `pA` reaches null. It has not switched yet. |
| **6** | Node `5` (`B1`, `headB`) | **`nullptr`** | `pA` switches to `headB`; `pB` reaches null. |
| **7** | Node `6` (`B2`) | Node `4` (`A1`, `headA`) | `pB` switches to `headA`. Both are 2 hops before `C1`. |
| **8** | Node `1` (`B3`) | Node `1` (`A2`) | Both are 1 hop before `C1`. Equal values, different pointers! |
| **9** | **Node `8` (`C1`)** | **Node `8` (`C1`)** | **`pA == pB`! Return the first shared node, `C1`.** |

### Notice What Happened at Ticks 5, 6, and 7
At tick 5, `pA` becomes `nullptr`. At tick 6, it switches to `headB`, while `pB` becomes `nullptr`. At tick 7, `pB` switches to `headA`.

Each pointer spends one update switching heads. Their paths now cancel the 1-node prefix difference ($3 - 2 = 1$). At tick 8, they stand on two distinct nodes holding `1`; at tick 9, they reach the **same object**, `C1`, together.

> **Tick convention:** Tick 0 is initialization. Each later tick records the state after one execution of both assignments inside the loop. Equality is checked before the next update.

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

![Diagram 3: Why Value Negation & Naive Checks Fail](assets/diagram3_why_naive_and_negation_fail.svg)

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
- The hash set stores additional pointer entries and bookkeeping.
- A useful interview follow-up is: *"Can you optimize this to $\mathcal{O}(1)$ auxiliary memory?"*

The two-pointer switcheroo uses exactly two pointer variables (16 bytes on a 64-bit architecture) and zero heap allocations.

---

## 4. Mathematical Synchronization & The Disjoint Termination Guarantee

![Diagram 4: Mathematical Synchronization & Length Difference Alignment](assets/diagram4_mathematical_proof_and_disjoint_case.svg)

### The Candidate's Fear: "Will it loop forever if lists never meet?"
This is the number one question interviewers ask to test your depth:
> *"What if List A and List B are completely disjoint parallel lists? Doesn't swapping them cause an infinite ping-pong loop?"*

Let's prove why it **never** loops infinitely.

Suppose the lists are nonempty, have lengths $m \neq n$, and **never intersect** ($c = 0$):
- Runner `pA` takes $m$ next-pointer updates to reach `nullptr`, **one update to switch to `headB`**, then $n$ next-pointer updates to reach `nullptr` again.
  - Total loop updates for `pA`: $m + 1 + n$.
- Runner `pB` takes $n$ next-pointer updates to reach `nullptr`, **one update to switch to `headA`**, then $m$ next-pointer updates to reach `nullptr` again.
  - Total loop updates for `pB`: $n + 1 + m$.

At tick $m + n + 1$ (tick 6 for the diagram's $m = 3, n = 2$):
$$\texttt{pA} == \texttt{nullptr} \quad \text{AND} \quad \texttt{pB} == \texttt{nullptr}$$

Because both pointers equal `nullptr` at the exact same tick, the condition `while (a != b)` evaluates to `while (nullptr != nullptr)`, which is **FALSE**!

The loop terminates cleanly and returns `a` (which is `nullptr`) before either pointer switches again. Each pointer switches heads at most once.

If the disjoint lists have equal lengths ($m = n$), both pointers reach null on the first pass, at tick $m$, and exit without switching. If either head is null, the implementation's early guard returns immediately. The worst-case bound is $m + n + 1$ updates per pointer, so the time complexity remains $\mathcal{O}(m + n)$.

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

![Flashcard: 30-Second Rapid Interview Pitch](assets/diagram5_interview_flashcard.svg)

### 30-Second Rapid Revision Flashcard

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
| :---: | :--- | :--- | :--- |
| **1** | Empty Input Guard | Early exit on null lists | *"If either head is null, an intersection is impossible; return null immediately."* |
| **2** | Two Runner Pointers | Pointers start at respective heads | *"Initialize pointer a at headA and pointer b at headB using O(1) extra space."* |
| **3** | Pointer Identity Check | Reference equality, never value | *"Loop while `a != b` — comparing memory addresses to guarantee true object identity."* |
| **4** | The Switcheroo Ternary | Swapping heads cancels length delta | *"Advance each non-null pointer; if it is already null, redirect it to the OTHER list's head."* |
| **5** | Simultaneous Collision | Meet at merge node or both hit null | *"Swapping heads equalizes the two paths. Stop when the pointers identify the same node or both equal null."* |

**One-Breath Interview Pitch:**
> *"I start two pointers at the two heads and compare their identities. In each loop update, a non-null pointer advances; a null pointer switches to the other head. Swapping heads equalizes the paths, so the pointers meet at the first shared node or both become null. The loop then stops. This takes $\mathcal{O}(N + M)$ time, $\mathcal{O}(1)$ extra space, and leaves the lists unchanged."*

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
 * Time Complexity:  O(N + M) - at most N + M + 1 updates per pointer.
 * Space Complexity: O(1)     - only two pointer variables (16 bytes).
 * 
 * Invariant: 
 * Runner A traverses: (prefixA) + (sharedTail) + (prefixB)
 * Runner B traverses: (prefixB) + (sharedTail) + (prefixA)
 * With unequal prefixes, each also makes one null-to-head update.
 * Their equal update counts bring them to the first shared node together.
 * Equal prefixes meet on the first pass. Unequal disjoint lists reach
 * nullptr together after N + M + 1 updates; equal lengths stop earlier.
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
