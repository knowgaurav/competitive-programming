---
type: support
title: Copy List with Random Pointers — Interweaving
parent_problem: '[[topics/linked-lists/copy-list-with-random-pointers/problem]]'
topic: linked_list
---

# Copy List with Random Pointers — Three-Pass Interweaving

**Pattern:** use the list itself as an original-to-clone lookup.

**Difficulty:** Medium. **Interview practice:** Uber, Meta, Google, Amazon.

**Source:** [`copyRandomList` in solution.cpp](solution.cpp); this is the only approach implemented there.

**Cost:** O(N) time, O(1) auxiliary space, O(N) output space.

**Companion:** [mock interview and follow-ups](problem.md).

> **The implementation's ownership contract:** pass 3 calls `delete temp` on every original node. It produces a separate clone but consumes the input. It does **not** restore the original list. A caller that needs to retain its input cannot use this implementation as a non-destructive copy operation.

Let's break this down together. A random pointer can jump forward, backward, or back to its own node. The challenge isn't copying a number; it's finding the **new object corresponding to the old target**.

Think of each original as wearing an identity badge. Its clone gets the same information but a different badge. Two nodes with value `7` still need two different clones.

## 1. What does a deep copy actually preserve?

![Original and copied lists with separate identities, duplicate values, and translated random links](assets/interweaving_diagram1_deep_copy.svg)

Read the blue row first. The input has three distinct nodes: `A:7`, `B:7`, and `C:4`. Black arrows are `next`; purple arrows are `random`; `∅` means `nullptr`.

The green row contains fresh nodes `A′`, `B′`, and `C′`. The prime mark means “the clone of this exact object,” not “another node with the same value.”

| Original identity | Value | Original random target | Required clone random target |
| :--- | :--- | :--- | :--- |
| A | 7 | C | C′ |
| B | 7 | A | A′ |
| C | 4 | nullptr | nullptr |

Notice the revealing detail: `B′.random` must target `A′`. Looking up the number `7` cannot distinguish `A′` from `B′`.

The corresponding input for the existing driver is:

```text
3
7 2
7 0
4 -1
```

Each pair is `(value, zero-based random target index)`, with `-1` representing null. The driver prints:

```text
7 4
7 7
4 -1
```

That printout checks values, but it cannot prove pointer identity: both first and second nodes have value `7`. A true structural check must compare the clone target's position or address against the expected clone object.

## 2. Pass 1: attach a clone immediately after every original

![Before insertion, after inserting A prime, and the fully woven list](assets/interweaving_diagram2_insert.svg)

Here's the mental leap: instead of keeping a separate map, store the mapping in a pointer we already have. After pass 1, **every original's `next` is its clone**.

Walk through the first insertion in the diagram:

1. `curr` is `A`. `new ListNode(curr->val)` creates `A′`; the constructor initializes its two pointers to null.
2. `temp->next = curr->next` remembers the old successor `B` inside `A′`.
3. `curr->next = temp` inserts `A′` immediately after `A`.
4. `curr = temp->next` moves to `B`, the next original. It skips `A′`.

The exact source statements are:

```cpp
ListNode* temp = new ListNode(curr->val);
temp->next = curr->next;
curr->next = temp;
curr = temp->next;
```

**Order matters.** If you overwrite `curr->next` before saving its old value, the suffix can be lost or a self-loop can be created. The intermediate row makes the saved connection to `B` visible.

After all three insertions, there are three original/clone pairs. Original `random` pointers still refer to originals. Clone `random` pointers are still null; those links are omitted in this diagram so we can focus on insertion.

**Pass 1 invariant:** the processed prefix contains exactly one clone immediately after each original, and the next unprocessed original is still reachable. Therefore the insertion neither loses a suffix nor creates duplicate clones.

“Immediately after” describes **list order**. Separate `new` calls do not guarantee adjacent memory addresses or placement in the same cache line.

## 3. Pass 2: use random to find the old target, next to find its clone

![Random translation through an original target's next pointer, with null and self-pointer examples](assets/interweaving_diagram3_random_translation.svg)

Start with `curr = A` and `temp = A′`. Follow the numbered relationships in the top scene:

1. The purple arrow follows `curr->random` to original `C`.
2. `C->next` is `C′`, because pass 1 has finished for **every** original.
3. The new green arrow assigns `A′.random = C′`.

This is why the exact source line works:

```cpp
ListNode* temp = curr->next;
temp->random = curr->random ? curr->random->next : nullptr;
curr = curr->next->next;
```

Think of it as two questions: “Which original did you mean?” followed by “Where is that original's partner?” No searching is needed.

For the whole example, the assignments are:

| `curr` | `temp` | Expression used | Assignment |
| :--- | :--- | :--- | :--- |
| A | A′ | C.next | A′.random = C′ |
| B | B′ | A.next | B′.random = A′ |
| C | C′ | Null branch | C′.random = nullptr |

The bottom scenes isolate two edge cases; they show only the links needed for random translation.

- **Null:** for `C`, the conditional expression takes the null branch. It never evaluates `curr->random->next`.
- **Self-reference:** the separate one-node example `S:9` has `S.random = S`. Since `S.next = S′`, the translated pointer is `S′.random = S′`.

The traversal advances by two `next` hops because the list alternates originals and clones. Advancing one hop would process a clone as though it were an original; the meaning of `curr->next` would then be wrong.

**Pass 2 invariant:** every processed clone has the correctly translated random target, while the original-to-clone mapping remains intact throughout the pass. Forward targets work because all clones already exist. Backward targets and random cycles work because the algorithm only dereferences each random link; it never traverses a random cycle.

## 4. Pass 3: connect the copies and consume the input

![Save the next original, bypass it from the clone chain, delete the current original, and finish with the surviving clone list](assets/interweaving_diagram4_delete_originals.svg)

Before this loop, the source executes:

```cpp
curr = head;
head = curr->next;
```

`curr` retains original `A`; the function's local `head` now holds clone `A′`. Since `head` is passed by value, this reassignment does not update the caller's old head variable.

The loop is:

```cpp
while(curr){
    ListNode* temp = curr;
    ListNode* temp2 = curr->next->next;

    if(curr->next->next)
        curr->next->next = curr->next->next->next;

    curr = temp2;
    delete temp;
}
```

Let's slow down the first iteration:

1. `temp = A` saves the original that will be deleted.
2. `temp2 = A.next.next` saves `B`, the next original, **before** any rewiring.
3. The assignment changes **`A′.next`**, making it point to `B′`. The assignment's left side is `curr->next->next`; it does not restore `A.next`.
4. `curr = temp2` advances to live original `B`.
5. `delete temp` frees `A`.

The middle scene shows both routes into `B′`: the newly committed link from `A′`, and the still-woven link from original `B`. This is a valid intermediate state. Pass 3 has separated one more clone while the remaining suffix is still woven.

| Iteration | Saved `temp2` | Clone next after the step | Deleted original |
| :--- | :--- | :--- | :--- |
| A | B | A′.next = B′ | A |
| B | C | B′.next = C′ | B |
| C | nullptr | C′.next stays nullptr | C |

At `C`, `curr->next->next` is null, so the guard skips the four-hop expression. `C′.next` was already null from pass 1. `curr` becomes null, `C` is deleted, and the loop ends.

All clone `random` links already point to clones, so deleting the originals cannot invalidate those links. Some surviving originals may temporarily contain random pointers to freed originals; pass 3 never reads those random fields.

**Pass 3 invariant:** processed clones have their final `next` links; unprocessed originals still provide access to their paired clones and successors; every deleted original belongs to the processed prefix. Saving `temp2` is what keeps the rest of the work reachable.

## 5. Two traps: identity and ownership

![Wrong original-target alias versus correct clone-target translation, and caller pointers after the original is deleted](assets/interweaving_diagram5_identity_and_lifetime.svg)

In the left panel, `temp->random = curr->random` gives `B′` a pointer to original `A`. That is a shallow link. In this implementation, it also becomes a dangling link when pass 3 deletes `A`.

In the right panel, the additional `->next` translates `A` to `A′`. `A′` survives, so `B′` has the correct independent target. The panel's short expression assumes a non-null target; the actual function includes the conditional null guard shown in diagram 3.

The lower scene explains the caller contract. A variable holding the original head still holds a pointer to the freed original after the call. The same applies to any other saved original-node pointer. The caller must use the returned clone and must not dereference or delete those original pointers afterward.

This version assumes the function may take ownership of individually heap-allocated nodes compatible with `delete`. Nodes allocated on the stack, owned by another component, or shared with active readers do not meet that contract.

For the usual copy contract, a restoring interweaving variant would reconnect the original list during separation and omit the original-node deletion. **That variant is not implemented in `solution.cpp`.** The standard non-destructive copy problem requires the original to remain intact; this implementation does not meet that part of the contract.

### A useful interview analogy

Imagine an Uber dispatch simulation with ordered trip milestones and cross-references to other milestones. Copying the milestone labels is insufficient: a simulated dependency must target a simulated milestone. Consuming the original schedule would also require explicit ownership permission. This is a teaching analogy, not a claim about Uber's production implementation.

### Trade-offs worth remembering

| Approach | Time | Auxiliary space | Input behavior |
| :--- | :--- | :--- | :--- |
| Implemented interweaving + deletion | O(N) | O(1) | Mutates, then deletes all originals |
| Restoring interweaving, unimplemented | O(N) | O(1) | Mutates temporarily; restores original links |
| Pointer-keyed hash map, unimplemented in the solution file | O(N) expected | O(N) | Can preserve input without weaving |
| Repeated positional searches, unimplemented | O(N²) | O(1) | Can preserve input without weaving |

Every approach still allocates O(N) output nodes. A read-only input avoids weaving, but “read-only” alone does not guarantee thread safety against concurrent writers or deletion.

## Why the whole algorithm works

Use the paired nodes in diagram 2 as your proof anchor. They give a one-to-one correspondence: every original `X` has exactly one freshly allocated clone `X′` with the same value.

Pass 2 translates each random target through that correspondence, including null and self-targets. Pass 3 links each clone to the next original's clone, preserving the original list order. Thus both kinds of outgoing links end at the corresponding clone, and all originals can be deleted without breaking the returned graph.

This proof assumes an acyclic, null-terminated `next` chain, and every non-null `random` target belongs to that chain. Random links may contain cycles; `next` links may not. The driver additionally assumes valid target indices (`-1` or an index from `0` to `N-1`).

## What does it cost?

| Work | Count for N nodes | Count in the pictured example |
| :--- | :--- | :--- |
| Pass 1: allocate and insert a clone | N original visits, N allocations | 3 visits, 3 clones |
| Pass 2: assign a clone's random | N original visits | 3 visits |
| Pass 3: connect and delete | N original visits, N deletions | 3 visits, 3 deletions |

Three linear passes give O(N) time under the usual constant-cost allocation/deallocation model. The repeated pairs in the diagrams show why no node needs a search or a growing lookup table.

The function keeps only a constant number of pointer variables and has no recursion: **O(1) auxiliary space**. It still allocates N fresh nodes: **O(N) output space**. Immediately after weaving, 2N nodes are live, so total peak node storage is O(N).

Scope matters: `GetList` uses its own O(N) `vector<ListNode*>`, and `main` retains an O(N) input vector. O(1) auxiliary space describes `copyRandomList`, not the entire program. The current driver prints the returned list without deleting it, so cleanup of the returned nodes is still the caller's responsibility.

## Edge cases to rehearse

| Case | What the exact code does |
| :--- | :--- |
| Empty input | `if(!head) return head;` returns null before accessing any node |
| One node, null random | Creates one clone, keeps both clone pointers null, deletes the original |
| One node, self random | Clone random points to the clone itself; original is deleted |
| Duplicate values | Uses original pointer identity, so distinct equal-valued nodes remain distinct |
| All random pointers target the head | Every clone targets the same head clone after pass 2 |
| Forward/backward/cyclic random links | All clones exist before translation; no random traversal occurs |
| Tail separation | Null guard skips the nonexistent successor's clone |
| Caller retains input pointers | They dangle after pass 3; input preservation requires a different separation variant |

## 30-second rapid revision flashcard

| # | Visual anchor | Core human concept | 30-second interview delivery |
| :--- | :--- | :--- | :--- |
| 1 | Two nodes both labelled 7 | Value is not identity | “I create a fresh node for each original and translate links by object identity.” |
| 2 | Alternating blue/green pairs | The list stores the mapping | “I insert each clone after its original, so original.next is its clone.” |
| 3 | Purple jump, green next hop | Translate the target | “Clone.random is original.random.next, with a null guard.” |
| 4 | Green bypass and red crossed original | Save, connect, delete | “I save the next original before joining clones; this version deletes the originals.” |
| 5 | Three rows of work | Constant work per original | “Three linear passes: O(N) time, O(1) auxiliary space, and O(N) output storage.” |

Try saying this aloud:

> “I weave each new node immediately after its original. That makes each original's next pointer a lookup for its clone. I translate all random links, then join the clone chain. This implementation deletes the originals during separation, so it requires ownership transfer; a standard non-destructive copy must restore the originals instead. The copying function takes O(N) time and O(1) auxiliary space, excluding its N output nodes.”

## Source implementation

The complete existing implementation, including `ListNode`, `copyRandomList`, `GetList`, and the driver, is in [solution.cpp](solution.cpp). The excerpts above match its operations; the solution file is unchanged. Use the ownership and precondition discussion here when explaining what that implementation guarantees.
