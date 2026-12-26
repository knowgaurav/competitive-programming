# 🔗 Intersection of K Linked Lists

**Visual revision guides:** [Length alignment and lockstep scan](./length_alignment.md) · [Recursive divide-and-conquer and two-pointer swapping](./recursive_divide_and_conquer.md).

**Saved-code reality:** the first implementation stores K lengths, mutates the caller's head entries, compares values, and lacks an empty-vector guard. Its value comparison relies on `GetList` treating values as unique object IDs. The second compares pointers and preserves heads, but has no null-result pruning. The file contains two complete programs with duplicate definitions; select or separate them before compiling. The guides explain each independently without changing the source.

---

## 1. Problem Summary & The "Aha!" Moment

**Quick Pitch (say this before you code):**
> *"Since singly-linked list intersection is associative and tail-preserving, finding the common node across $K$ lists reduces to a tournament-style divide-and-conquer or sequential fold over our $\mathcal{O}(1)$-space two-pointer primitive."*

**Problem in Plain English:**
You are given an array of $K$ singly-linked lists. These lists may start independently but converge at some shared node and share the exact same tail from that point onwards. Your goal is to find the **first node shared by all $K$ lists**, or return `nullptr` / `-1` if no single node belongs to all $K$ lists.

**The Interviewer's Trap — Why Naïve Ideas Fail:**

🗣️ *Interviewer:* "Can't we just find the intersection of List 0 and List 1, and assume whatever node that is must be the answer if it exists?"

🧑‍💻 *Candidate:* "That's the **Pairwise Trap**! List 0 and List 1 might merge at Node $X$, but List 2 might join downstream at Node $Y$, or List 2 might be completely disconnected and never merge with them at all. Finding a confluence between a subset of lists tells you nothing about whether all $K$ lists share that node. Every list must participate."

🗣️ *Interviewer:* "What if we just check node values with a frequency counter `map<int, int>`?"

🧑‍💻 *Candidate:* "That fails because of **value collisions vs memory identity**. Two entirely distinct nodes in separate lists can have the same integer value `val = 42`. Intersection is strictly about **pointer reference identity** (`Node*`), not integer value equality."

**The Core Mental Leap:**
In a singly-linked list, every node has **exactly one** `next` pointer. This fundamental invariant means:
$$\text{If two lists intersect at node } X \implies \text{they share the exact same suffix from } X \text{ to the end.}$$

Because set intersection of identical suffix tails is both **associative** and **monotonic** (the shared tail can only shrink or remain identical as more lists are intersected):
$$\bigcap_{i=1}^{K} \text{List}_i = \left(\dots \left(\text{List}_1 \cap \text{List}_2\right) \cap \text{List}_3 \dots \cap \text{List}_K\right)$$

This means we can leverage our two-pointer $\mathcal{O}(1)$ space swap primitive `getTwoIntersectionNode(A, B)` and evaluate all $K$ lists either **sequentially** (linear accumulator) or via **Divide-and-Conquer** (binary tournament reduction tree).

---

## 2. Big Tech Interviewer Phrasings (Real-World Stories)

### 🚗 Uber — Shared Pool Drop-off Corridor Confluence
> *"Imagine $K$ different UberX drivers picking up riders across suburban neighborhoods. Eventually, all trips are headed toward downtown and must merge onto a single highway transit corridor leading to the airport terminal. Given each trip's route as a linked list of road checkpoints, find the **very first checkpoint where all $K$ trips have merged into the common transit corridor**. This allows our dispatch engine to compute shared toll charges and dynamic lane reservations."*

### 🏢 Meta (Facebook) — Distributed Notification Fan-In Pipeline
> *"Multiple asynchronous notification triggers (likes, comments, group tags, friend requests) travel through distinct microservice ingestion chains. Downstream, they all converge into a single unified rate-limiting and push-dispatch pipeline. Given $K$ processing chains as linked lists, locate the **first shared processing node** where all streams coalesce so we can attach a global deduplication interceptor."*

### 🔍 Google — Multi-Crawler Pipeline Convergence
> *"Googlebot runs $K$ parallel distributed web crawlers exploring different domain sub-paths. Eventually, documents pass into a canonical document cleaning, snippet extraction, and index-posting pipeline. Identify the **earliest common processing stage shared by all $K$ crawlers** so that shared index caches can be warmed without redundant computation."*

### 📦 Amazon — Kiva Warehouse Intake Confluence
> *"In a fulfillment center, $K$ distinct feeder conveyor belts transport totes from intake stations toward automated bagging bays. At some confluence point, all tote streams merge into the single high-speed sorting spine. Find the **initial junction node shared across all $K$ conveyors** to calibrate optical scanners and prevent package collisions."*

---

## 3. Critical Edge Cases (Say These Out Loud to Your Interviewer!)

- 🔲 **$K = 0$ or Empty Vector:** If the input vector has size 0, immediately return `nullptr`. *"I'll guard against an empty list collection at the top."*

- 📏 **$K = 1$ (Single List):** When only 1 list is provided, does it intersect with itself? By definition, the head of that list is trivially the intersection point. *"For $K = 1$, the list trivially intersects itself at its head node."*

- 🛑 **A Single Disjoint Rogue List:** Lists $0, 1, \dots, K-2$ all merge at node $X$, but list $K-1$ is entirely separate. The result must be `nullptr`. *"If even one list fails to intersect, the entire common intersection collapses to null."*

- 🎯 **All Lists Start at the Same Head:** All $K$ lists share the identical head pointer `head[0] == head[1] == ... == head[K-1]`. The algorithm must terminate on the head node immediately.

- 📐 **Staggered Merging Points:** List 0 and List 1 merge at node $A$, but List 2 merges with them downstream at node $B$. The true intersection of all three is node $B$ (the latest confluence). The two-pointer primitive handles this naturally because the shared tail of $(0 \cap 1)$ begins at $A$, and the intersection of that tail with List 2 identifies $B$.

- ⏳ **Drastically Unequal Lengths:** One list has $10^5$ nodes while another has only 2 nodes. The two-pointer swap absorbs length differences in at most two list passes without manual padding.

---

## 4. Common Cross-Questions & Probing Q&A

### Q1: Divide-and-Conquer vs Linear Accumulator — Which is Better?

🗣️ **Interviewer:** *"You implemented Divide-and-Conquer (`mergeLists`). Why choose that over a simple loop `for (int i = 1; i < K; ++i) common = getTwoIntersection(common, lists[i]);`?"*

🧑‍💻 **Candidate:** *"In single-threaded execution, the linear accumulator actually has two big advantages:
1. **$\mathcal{O}(1)$ Auxiliary Space** (no recursion stack).
2. **Best-case early exit:** If List 0 and List 1 do not intersect, `common` becomes `nullptr` immediately and we abort in $\mathcal{O}(N)$ without inspecting the remaining $K-2$ lists!

However, **Divide-and-Conquer** shines in **distributed and multi-threaded systems**. The recursion tree has depth $\mathcal{O}(\log K)$, allowing $K/2$ independent pairs to be evaluated simultaneously across worker threads on a multi-core CPU. In an interview, I prefer implementing D&C to showcase familiarity with tournament trees, while highlighting the linear accumulator's early-exit property."*

---

### Q2: Why Does the Two-Pointer Swap Work Without Counting Lengths?

🗣️ **Interviewer:** *"In `getTwoIntersectionNode`, explain mathematically why swapping heads guarantees they meet."*

🧑‍💻 **Candidate:** *"Let List A have non-shared length $a$, List B have non-shared length $b$, and their shared confluence tail have length $c$.
- Pointer A travels $a + c$ nodes to reach `nullptr`, then restarts at `headB` and travels $b$ nodes $\to$ total steps: $a + c + b$.
- Pointer B travels $b + c$ nodes to reach `nullptr`, then restarts at `headA` and travels $a$ nodes $\to$ total steps: $b + c + a$.

Because $(a + c + b) = (b + c + a)$, switching routes cancels the private-prefix length difference. For the actual ternary updates, null-to-head switching adds one loop update: if $a \ne b$, both reach $X$ after $a+b+c+1$ updates; if $a=b$, they meet on the first traversal after $a$ updates.
For disjoint lists of unequal lengths $A$ and $B$, both reach null after $A+B+1$ updates. Equal-length disjoint lists reach null together after $A$ updates. The bound is still linear in the two lengths."*

---

### Q3: What If Downstream Merges Happen in Different Orders?

🗣️ **Interviewer:** *"Suppose List 0 and List 1 merge at node 10. List 2 merges with them at node 20 (where 20 is downstream of 10). Does the order in which we pair up lists alter the result?"*

🧑‍💻 **Candidate:** *"Not at all! Because singly linked lists have only one outgoing pointer per node, the path from any node to the tail is unique. The nodes reachable from 10 form a superset containing the nodes reachable from 20.
When we intersect the chain starting at 10 with List 2, our two-pointer search will identify node 20 as their first meeting point. Singly-linked list intersection is both commutative and associative."*

---

### Q4: Can We Use an `unordered_set<ListNode*>`?

🗣️ **Interviewer:** *"Why not just put every node address from List 0 into a hash set, and test membership?"*

🧑‍💻 **Candidate:** *"You can, but it requires $\mathcal{O}(N)$ auxiliary space for the set. Furthermore, for $K$ lists, a node is only valid if it appears in **all** $K$ lists. Sequential filtering can retain only first-list candidates in $\mathcal{O}(N)$ storage; a frequency map over every distinct node can require up to $\mathcal{O}(K \cdot N)$ storage.
The two-pointer technique uses **$\mathcal{O}(1)$ space**, avoiding dynamic heap allocations, hash collisions, and cache misses."*

---

## 5. Follow-Up Escalations (Round 2 Curveballs)

### 🔥 Curveball 1: "Streaming $K$ Confluent Logs with Millions of Nodes"
> **Scenario:** The lists are too long to fit in RAM all at once, but you can stream node IDs sequentially.
> **Approach:** 
> 1. Compute the lengths of all $K$ lists in a single streaming pass (or query their metadata).
> 2. Compare the terminal (tail) node IDs, obtained during that pass or from metadata. If any list has a different tail identity, return `nullptr`. Without metadata, obtaining these IDs still requires traversing the streams.
> 3. Stream the heads forward to equalize their remaining lengths to $\min(L_1, \dots, L_K)$, then step all $K$ streams in lockstep until all $K$ node IDs match simultaneously.

---

### 🔥 Curveball 2: "What If Lists Contain Cycles (Rho $\rho$ Shapes)?"
> **Scenario:** Any of the $K$ lists may loop back into itself.
> **Approach:**
> 1. Use Floyd's Cycle-Finding Algorithm (Tortoise & Hare) on all $K$ lists.
> 2. If some lists have cycles and others do not, a common intersection is impossible $\to$ return `nullptr`.
> 3. If all have cycles, check whether their cycle entry nodes lie on the same circular loop. If so, any node on the shared cycle can serve as an intersection. If the cycle entry points match, run standard intersection on the acyclic stems before the loop.

---

### 🔥 Curveball 3: "DAG / Multiple Confluences Instead of Singly-Linked Lists"
> **Scenario:** Nodes can have multiple outgoing edges (general Directed Acyclic Graph).
> **Approach:**
> Singly-linked list invariants no longer hold because paths can diverge after meeting. Clarify what “first” means: a DAG may have multiple incomparable common reachable nodes. One straightforward alternative computes the reachable set from each head, intersects those sets, and then applies the agreed ordering rule. Separate traversals cost up to $\mathcal{O}(K(V+E))$; a general linear-time or unique-LCA claim needs additional structure.

---

## 6. Alternative Solutions & Trade-off Matrix

### Recommended: Two-Pointer Swap Primitive + Divide-and-Conquer

This excerpt matches the saved second implementation's algorithm. It does not include optional null-result pruning; [the visual guide](./recursive_divide_and_conquer.md) shows the resulting work.

```cpp
ListNode* getTwoIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode *l1 = headA, *l2 = headB;
    while (l1 != l2) {
        l1 = (l1 == nullptr) ? headB : l1->next;
        l2 = (l2 == nullptr) ? headA : l2->next;
    }
    return l1;
}

ListNode* mergeLists(vector<ListNode*>& lists, int l, int r) {
    if (l == r) return lists[l];
    int mid = (l + r) / 2;
    ListNode* left = mergeLists(lists, l, mid);
    ListNode* right = mergeLists(lists, mid + 1, r);
    return getTwoIntersectionNode(left, right);
}
```

### Comparison Table

| Approach | Time Complexity | Auxiliary Space | Mental Complexity | When to Pick in an Interview |
|---|---|---|---|---|
| **Divide & Conquer (D&C)** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(\log K)$ stack | ⭐⭐ Medium | **Default choice** when asked for elegant modular or parallelizable solution |
| **Linear Accumulator (Fold)** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(1)$ strictly | ⭐ Low | Best for memory-constrained systems or early-exit optimization |
| **Implemented Length Alignment** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(K)$ length vector | ⭐⭐ Medium | Aligns suffix distances; saved version consumes head entries and compares values |
| **Hash Set / Address Map** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(N)$ heap | ⭐ Low | Good for rapid prototyping; rejected if interviewer demands $\mathcal{O}(1)$ space |
| **Value Matching (Flawed)** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(N)$ | ❌ Broken | **Never** — fails on duplicate integer values in distinct nodes |

---

## 7. Pitfalls & Easy Code Bugs to Avoid

- 🐛 **Pitfall 1: Swapping at `curr->next == nullptr` instead of `curr == nullptr`:**
  Writing:
  ```cpp
  l1 = (l1->next == nullptr) ? headB : l1->next; // BUG!
  ```
  If lists are disjoint and of equal length, neither pointer ever hits `nullptr`, creating an infinite loop. Always swap when `l1 == nullptr`.

- 🐛 **Pitfall 2: Claiming Pruning That the Code Does Not Perform:**
  The saved version evaluates both subtrees and passes even null results into the helper. A null check before the helper can skip that traversal. A check immediately after the left recursive call, before evaluating the right, can additionally skip the right subtree. These are optional improvements, not correctness requirements or existing behavior.

- 🐛 **Pitfall 3: Returning the First Pair's Answer as the Global Answer:**
  For finite, nonempty, acyclic singly linked lists, full pairwise intersection does imply a shared terminal node and therefore a global common suffix. It does not identify the earliest node shared by all lists: the first pair may meet at P while another list joins only at X downstream. Intersect the resulting suffix representatives to locate X.

- 🐛 **Pitfall 4: Mutating List Nodes or Pointers:**
  Reversing lists or altering node pointers destroys the caller's graph structure and breaks other lists that share those nodes downstream.
  Advancing entries in a caller-owned head vector is a separate side effect: the saved length-alignment version does this without changing any `next` link. State that behavior explicitly.

---

## 8. Complexity in Plain English

### ⏱️ Time Complexity: $\mathcal{O}(K \cdot N)$
- Let $K$ be the number of linked lists and $N$ be the maximum length of any individual list.
- In Divide-and-Conquer, the reduction tree has $\log_2 K$ levels.
  - Level 0 performs $K/2$ intersections of lists of length $\le N \implies \frac{K}{2} \cdot 2N = K \cdot N$ operations.
  - Level 1 performs $K/4$ intersections of lists of length $\le N \implies \frac{K}{4} \cdot 2N = \frac{K}{2} \cdot N$ operations.
  - Total operations sum to $K \cdot N \left(1 + \frac{1}{2} + \frac{1}{4} + \dots\right) = \mathcal{O}(K \cdot N)$.
- Runtime in milliseconds requires an actual benchmark and depends on allocations, locality, hardware, and input shape. No benchmark is claimed here. More precisely, tree overhead gives $\mathcal{O}(K(N+1))$, covering the all-null case with $N=0$.

### 💾 Space Complexity: $\mathcal{O}(\log K)$ (D&C) or $\mathcal{O}(1)$ (Iterative)
- **Divide-and-Conquer**: For $K \ge 1$, the longest descent has at most $\lceil \log_2 K \rceil + 1$ live `mergeLists` frames, including the leaf. For $K = 1024$, that is 11 such frames; entry/helper frames add constant depth. Byte usage depends on compiler and build settings.
- **Implemented Length Alignment**: Stores K integer lengths, using $\mathcal{O}(K)$ auxiliary space, and reuses the caller's head vector for frontiers.
- **Sequential Accumulator**: Uses strictly $\mathcal{O}(1)$ auxiliary space (a single pointer variable `common`), utilizing zero heap memory.
