---
type: support
title: Maximum Cost Tree — Notes
parent_problem: '[[topics/dynamic-programming/tree-dp/maximum-cost-tree/problem]]'
topic: dynamic_programming
---

[Maximum Cost Tree](problem.md) · [Study home](../../../../Study_Home.md)

Let's go through Step 3—rerooting dynamic programming—with our example while using camelCase variable names throughout.

---

### **Recap of the Example**

- **Nodes:** 5
- **Values:** [1, 2, 3, 4, 5]
- **Edges:**
  - 1–2
  - 1–3
  - 2–4
  - 2–5

The tree looks like:

```
       1
      / \
     2   3
    / \
   4   5
```

From the first DFS (with node 1 as the root), we computed:

- **depth:**

  - depth(1) = 0
  - depth(2) = 1
  - depth(3) = 1
  - depth(4) = 2
  - depth(5) = 2

- **initial cost at node 1 (cost1):**  
  \[
  cost1 = 1 \times 0 + 2 \times 1 + 3 \times 1 + 4 \times 2 + 5 \times 2 = 23
  \]

- **subtree sums:**

  - For node 1: sum1 = 1 + 2 + 3 + 4 + 5 = 15
  - For node 2: sum2 = 2 + 4 + 5 = 11
  - For node 3: sum3 = 3
  - For node 4: sum4 = 4
  - For node 5: sum5 = 5

- **total sum (totalSum):**  
  \[
  totalSum = 15
  \]

---

### **Rerooting DP: The Key Formula**

When moving from a parent node \( u \) to its child node \( v \), the new cost at node \( v \) (denoted as costV) is given by:

\[
costV = costU + totalSum - 2 \times sumV
\]

**Explanation of the Formula:**

- **Nodes inside v's subtree:** When shifting the root from node \( u \) to node \( v \), every node in the subtree of \( v \) gets 1 step closer. This decreases the cost by exactly the sum of the values in \( v \)’s subtree (i.e. sumV).
- **Nodes outside v's subtree:** Conversely, every node not in \( v \)’s subtree gets 1 step farther away. Their total contribution increases the cost by \( (totalSum - sumV) \).
- **Net Change:**  
  \[
  \Delta = (totalSum - sumV) - sumV = totalSum - 2 \times sumV
  \]
- **Thus:**  
  \[
  costV = costU + \Delta = costU + totalSum - 2 \times sumV
  \]

---

### **Detailed Computation Using the Example**

#### **From Node 1 to Node 2**

- **Parent (u):** Node 1 with cost1 = 23
- **Child (v):** Node 2
- **Subtree sum for Node 2 (sum2):** 11
- **totalSum:** 15

Plug into the formula:

\[
cost2 = cost1 + totalSum - 2 \times sum2
\]
\[
cost2 = 23 + 15 - 2 \times 11
\]
\[
cost2 = 23 + 15 - 22 = 16
\]

_Interpretation:_ Moving from node 1 to node 2 makes nodes in node 2's subtree (nodes 2, 4, 5) 1 step closer, while node 3 (outside node 2’s subtree) becomes 1 step farther.

---

#### **From Node 1 to Node 3**

- **Parent (u):** Node 1 with cost1 = 23
- **Child (v):** Node 3
- **Subtree sum for Node 3 (sum3):** 3

Plug into the formula:

\[
cost3 = cost1 + totalSum - 2 \times sum3
\]
\[
cost3 = 23 + 15 - 2 \times 3
\]
\[
cost3 = 23 + 15 - 6 = 32
\]

_Interpretation:_ Moving to node 3 only brings node 3 itself 1 step closer, while the other nodes (1, 2, 4, 5) become 1 step farther, resulting in a higher cost.

---

#### **From Node 2 to Node 4**

Now, consider a deeper level in the tree.

- **Parent (u):** Node 2 with cost2 = 16
- **Child (v):** Node 4
- **Subtree sum for Node 4 (sum4):** 4

Plug into the formula:

\[
cost4 = cost2 + totalSum - 2 \times sum4
\]
\[
cost4 = 16 + 15 - 2 \times 4
\]
\[
cost4 = 16 + 15 - 8 = 23
\]

_Interpretation:_ Here, shifting from node 2 to node 4, the only node in node 4’s subtree (node 4 itself) becomes 1 step closer, while all other nodes increase in distance by 1.

---

#### **From Node 2 to Node 5**

Finally, compute for node 5.

- **Parent (u):** Node 2 with cost2 = 16
- **Child (v):** Node 5
- **Subtree sum for Node 5 (sum5):** 5

Plug into the formula:

\[
cost5 = cost2 + totalSum - 2 \times sum5
\]
\[
cost5 = 16 + 15 - 2 \times 5
\]
\[
cost5 = 16 + 15 - 10 = 21
\]

_Interpretation:_ The change for node 5 is similar to node 4 but adjusted for its own value in the subtree.

---

### **Summary of Costs for All Nodes**

- **cost1 (Node 1):** 23
- **cost2 (Node 2):** 16
- **cost3 (Node 3):** 32
- **cost4 (Node 4):** 23
- **cost5 (Node 5):** 21

From these:

- **Minimum Cost:** 16 (achieved at node 2)
- **Maximum Cost:** 32 (achieved at node 3)

---

### **Conclusion**

The rerooting DP approach allows us to calculate the cost for each node efficiently in \( O(N) \) time by leveraging the formula:

\[
costV = costU + totalSum - 2 \times sumV
\]

This formula precisely adjusts for the change in distances:

- It **decreases** the cost for nodes inside \( v \)'s subtree.
- It **increases** the cost for nodes outside \( v \)'s subtree.

Using camelCase variable names, the process becomes clear and consistent with our code implementation. This detailed example shows every step and why the formula works.
