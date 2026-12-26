---
type: support
title: Cycle in Linked List — Notes
parent_problem: '[[topics/linked-lists/cycle-in-linked-list/problem]]'
topic: linked_list
---

# 🔄 Cycle in a Linked List — Meet, Reset, Walk a Lap

[Cycle in Linked List](problem.md) · [Study home](../../../Study_Home.md)

**Difficulty:** Medium · **Pattern:** Floyd's slow/fast pointers, modular distance, three phases.

**Interview practice:** Uber, Meta, Google, Amazon. Company examples here are hypothetical teaching analogies.

**Our exact task:** Return `{cycle entry pointer, cycle length}`. If there is no cycle, return `{nullptr, -1}`. Detection alone is only the first part.

Assume a finite list of live nodes whose `next` links stay unchanged while we inspect it. Compare node **addresses**, and leave values and links intact.

The supplied driver reads `n`, then `n` values, then `lastLink`. `lastLink = 0` means no cycle; otherwise it is the **1-based position** of the node to which the final node links. Valid cyclic inputs have `1 <= lastLink <= n`.

Our diagram labels A–F name distinct nodes. For values `[10, 20, 30, 40, 50, 60]` and `lastLink = 3`, the final node links to C; the driver prints `30 4`.

---

## 1. The Core Mental Leap: Two Friends on a Running Track

![Diagram 1: A two-link prefix leads into a four-node loop; two pointer speeds force a meeting.](assets/diagram1_runners_on_a_loop.svg)

Let's break this down together. One pointer walking until it reaches null sounds sensible. But a cycle has no finish line, so that walk never tells you when to stop.

A set of visited **addresses** works: the first address seen twice is the cycle entry. The cost is remembering every node you pass. Can we replace that growing notebook with two runners?

Think of it this way: slow walks one link per tick, fast walks two. On a straight path, fast reaches the end. On a loop, fast gains one link on slow every tick, measured around the track. That relative offset visits every position in the cycle, including zero. When the offset is zero, both point to the same node.

**Read the drawing step by step:**

1. Blue A and B are the prefix: two links take us from head A to entry C. Call this distance **μ = 2**.
2. Orange C is the entry. C, D, E and F form the loop: **λ = 4** nodes, or four links for one complete lap.
3. Purple arrows keep returning to C. After four detection ticks, both runners land on green E.
4. E is the **meeting node**, while C is the **entry node**. Those are different jobs; finding E does not finish the task.

Once slow reaches the loop, fast is already on it. With speeds 1 and 2, their relative gain is one link per tick, so they meet within at most one further lap. We never need to mark a node or change a link.

> **Mental hook:** A faster friend on a circular track eventually laps you. Their meeting proves a loop; the reset reveals its entrance.

## 2. Three Phases: Watch the Pointers Together

![Diagram 2: Detection ticks, equal-speed entry search, and one full lap for length.](assets/diagram2_three_phase_trace.svg)

Each detection row records the pointers **after both have moved**. Tick 0 shows their starting positions; it is not evidence of a cycle.

### Phase 1 — Detect

Start `slow = head` and `fast = head`. Before each iteration, require `fast && fast->next`. Then move slow once, fast twice, and compare their addresses.

| Completed tick | slow | fast | What happened? |
|---|---|---|---|
| 0 | A | A | Initial equality; do not report a collision. |
| 1 | B | C | Fast enters the cycle. |
| 2 | C | E | Both are now inside it. |
| 3 | D | C | Fast wraps through F back to C. |
| 4 | E | E | Address equality after movement proves a cycle. |

### Phase 2 — Find the Entry

Reset **only slow** to head A. Leave fast at meeting node E. Now both walk **one** link per tick.

| Entry-search tick | slow | fast |
|---|---|---|
| 0 | A | E |
| 1 | B | F |
| 2 | C | C |

Notice what happened? Slow crossed the two-link prefix, while fast covered the two remaining links from E back to C. They meet at the entrance. Section 4 explains why this still works when the prefix spans many loop lengths.

### Phase 3 — Count One Lap

Freeze slow at entry C. Start `len = 1` and move fast once to D: we have already travelled one link.

Then fast visits E with length 2, F with length 3, and C with length 4. Stop on the return to C and return `{C, 4}`.

The count path at the bottom draws C twice to show the beginning and end of **one lap**. It is the same node, not two different C nodes.

### The Collision Rule and Guard Shield

Here, a collision means **pointer equality**: `slow == fast`. Two nodes containing the same integer do not count.

The guard uses C++ short-circuit evaluation. If `fast` is null, `fast->next` is never evaluated. If `fast->next` is null, we cannot safely take the two-link hop. The hop may itself produce null; the next guard handles that.

`-1` is the returned **no-cycle length**, not a value we write into a node. This problem needs neither DP memoization nor an additive sentinel.

## 3. The Traps: Identity, Initialization and Null Safety

![Diagram 3: Equal values in distinct nodes do not form a cycle; a self-link does.](assets/diagram3_identity_and_guards.svg)

Let's look at the left example: A and B both contain 7, but their illustrative addresses differ. The list terminates at null. A value-based check could wrongly call this a cycle.

On the right, one node containing 7 points back to **itself**. Its address repeats after following a link. That is a real cycle with entry `head` and length 1. The value 7 tells us nothing about whether either example loops.

The bottom half shows our guard shield. We check that fast exists before asking about its successor. And we move the pointers before testing equality, because both initially point to head even in an acyclic list.

| Tempting approach | Concrete problem | Better choice |
|---|---|---|
| Walk until null | A loop never reaches null. | Compare two pointer speeds. |
| Compare `slow->val == fast->val` | Two separate nodes can both contain 7. | Compare `slow == fast`. |
| Overwrite values with a marker | The marker may be a valid value; the input gets changed. | Keep the list intact. |
| Store every visited address | Correct, but requires O(N) extra space. | Use Floyd when memory must stay constant. |
| Compare before the first move | Both pointers already equal head. | Compare after each completed tick. |

**A useful follow-up: why not fast +3?** With both pointers starting at head, speed 3 still eventually detects a cycle: at tick `t`, a meeting requires `2t` to be divisible by the loop length, and a sufficiently large multiple works. But the usual reset proof no longer follows.

For a concrete counterexample, take a one-link prefix A followed by the four-node cycle B, C, D, E. With slow +1 and fast +3, both first meet at C on tick 2. Reset slow to A and keep fast at C. After one equal-speed step they are at B and D, two positions apart inside the loop; that offset never changes. The reset loop would never finish. **The standard three-phase recipe relies on speeds 1 and 2.**

**Company analogies:** An Uber dispatch handoff chain could revisit the same driver object; two drivers with identical names would not prove a loop. Similarly, two Meta jobs sharing a label are distinct jobs, while a job reference eventually pointing back to itself indicates a cycle in a single-successor chain. These are practice stories, not claims about company implementations or a solution for arbitrary branching graphs.

## 4. Check Their Pedometers: Why the Reset Works

![Diagram 4: Fast travels one extra lap in the example; modular distance proves the reset in general.](assets/diagram4_reset_proof.svg)

Look at the two rulers. Slow takes four links from A to E. Fast takes eight links and ends at the same E: its extra four links are exactly one lap.

Their pedometers disagree by a whole number of laps. That is the key, even if slow has already made several laps before they meet.

### The Five-Second Proof

Let:

- **μ** be the number of links from head to the entry;
- **λ** be the cycle length;
- **t** be the positive number of detection ticks at the meeting;
- **r** be the forward distance from entry to meeting, with `0 <= r < λ`.

Slow travelled `t` links; fast travelled `2t`. Because both end at the same node inside the cycle, their travel difference is a whole number of laps:

`2t - t = mλ`, so **`t ≡ 0 (mod λ)`**.

Slow's own distance includes the prefix, the partial lap to the meeting point, and possibly complete laps: **`t = μ + r + qλ`**, where `q >= 0`.

Therefore **`μ + r ≡ 0 (mod λ)`**. Starting from offset r, fast reaches the entry after μ more links, perhaps making full laps along the way. Meanwhile, slow travels exactly μ links from head to entry. Their clocks line up there.

**Why is that their first reset meeting?** Before μ steps, slow is still in the prefix and fast is inside the cycle. Those are disjoint sets of nodes. They cannot meet earlier. If μ is zero, the initial detection meeting is already at head, so the entry-search loop runs zero times.

### No Growing Notebook

The detection phase takes at most `μ + λ` ticks; the reset takes μ steps; counting takes λ links. That gives **O(μ + λ) time**, or O(N) for N reachable distinct nodes, and **O(1) auxiliary space**.

For an acyclic list, fast reaches null in O(N) time. The existing driver's node storage is separate from the function's constant auxiliary memory. Runtime in milliseconds depends on hardware and memory layout; the useful guarantee is the linear bound.

## 5. Thirty-Second Rapid Revision

![Diagram 5: The three-phase interview pitch, failure return, guards and edge cases.](assets/diagram5_interview_flashcard.svg)

Follow the left spine: detect with unequal speeds, reset with equal speeds, then count a lap. The red branch is the acyclic exit. The right-hand reminders protect address identity and the two-link hop.

| # | Visual Anchor | Core Human Concept | 30-Second Interview Delivery |
|---|---|---|---|
| 1 | Two runners | Relative gain is one link per tick. | “I move slow once and fast twice; address equality after movement proves a cycle.” |
| 2 | Guard shield | Never dereference a missing pointer. | “If fast or its successor is null, I return `{nullptr, -1}`.” |
| 3 | Reset trace | Pedometers differ by whole laps. | “I reset slow to head and move both once until they meet at the entry.” |
| 4 | One-lap path | Count links until returning to the fixed node. | “I start length at one after the first hop, then count back to entry.” |
| 5 | Two rulers | No visited-address set is needed. | “The function is O(N) time and O(1) auxiliary space, with no input mutation.” |

**Say this out loud:** “I'll use Floyd's algorithm to detect a meeting. If fast reaches null, there is no cycle. Otherwise I reset slow to head, move both one link at a time to find the entry, then count one full lap. I return the entry pointer and length using linear time and constant extra space.”

### Edge Cases You Can Check in Your Head

| Input shape | Entry | Length | Why it works |
|---|---|---|---|
| Empty list | `nullptr` | -1 | Guard fails immediately. |
| One node ending at null | `nullptr` | -1 | No safe two-link hop. |
| One node pointing to itself | `head` | 1 | First detection tick meets; first count hop completes the lap. |
| Cycle starts at head | `head` | λ | Reset phase needs zero steps. |
| Long prefix, tiny cycle | First loop node | λ | The proof includes slow's complete laps. |
| Repeated values in an acyclic list | `nullptr` | -1 | Only addresses participate in equality. |

**Output nuance:** The driver prints the entry node's *value*, while the function returns its *pointer*. If an entry value is -1, the printed first number alone is ambiguous; the positive cycle length distinguishes it from the no-cycle output `-1 -1`.

## 6. Complete Clean Implementation

This is the same algorithm and function contract as [solution.cpp](solution.cpp), with comments that explain each phase. The existing solution file also contains the input builder and driver.

```cpp
#include <utility>

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

std::pair<ListNode*, int> cycleInLinkedList(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // Phase 1: move first, then compare node addresses.
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) break;
    }

    // The guard ended the walk without a collision.
    if (!fast || !fast->next) return {nullptr, -1};

    // Phase 2: equal-speed walks meet at the entry.
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }

    // Phase 3: the first hop already counts as one link.
    int len = 1;
    fast = fast->next;
    while (fast != slow) {
        fast = fast->next;
        ++len;
    }

    return {slow, len};
}
```

**Round 2 at the whiteboard:** To remove the cycle, first find its entry, walk to the cycle node whose `next` equals entry, and clear that link. That is a separate operation that changes the input. To find a duplicate in an array, a valid index-to-index mapping can turn array jumps into this same single-successor model. If links can change concurrently, first establish a stable snapshot or suitable synchronization; preventing node reclamation alone does not preserve the proof.
