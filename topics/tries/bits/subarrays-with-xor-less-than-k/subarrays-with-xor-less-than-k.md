---
type: support
title: Subarrays with XOR Less Than K — Subarrays with XOR Less Than K
parent_problem: '[[topics/tries/bits/subarrays-with-xor-less-than-k/problem]]'
topic: tries
---

# Count Subarrays with XOR less than K

[Subarrays with XOR Less Than K](problem.md) · [Study home](../../../../Study_Home.md)

The key differences are in memory usage and how the solution prunes unnecessary work:

1. **Node Structure Overhead:**  
   The editorial solution uses a lightweight pointer‐based trie node that only stores pointers to children. It does not store extra information like prefix strings or cumulative counts (goodCount, badCount, etc.) in each node. In contrast, your implementation stores additional counters (and in your earlier version even the prefix string), which increases memory per node and overall memory usage.

2. **Dynamic Allocation vs. Vector Storage:**  
   The editorial solution allocates each new node with `new` only when needed. This avoids the overhead and potential reallocation issues of using a vector that holds all nodes. With your approach, especially if many nodes are created (in the worst-case nearly \(O(n^2)\) nodes), the vector’s reallocations and the per-node memory overhead can lead to runtime errors.

3. **On-the-fly Pruning Using DFS:**  
   In the editorial solution, the DFS function `good_search` subtracts one from the available bad-character budget (if the current character is bad) as it traverses the trie. This means that if a branch would exceed the allowed number of bad characters, the search is pruned immediately and does not continue down that branch. This effective pruning reduces the number of nodes visited and counted. Your implementation, on the other hand, computes the counts during insertion, which may lead to building the entire trie structure without such pruning, increasing memory and time consumption.

4. **Avoiding Redundant Computations:**  
   The editorial solution defers the calculation of whether a substring is valid until the DFS stage. This avoids accumulating counts during insertion and instead uses a simple check based on the binary string `a` during traversal.

In summary, the editorial solution is more efficient because it uses a leaner node structure, avoids heavy memory usage by not storing redundant information, and prunes the search space effectively during DFS. These improvements lead to lower memory consumption and reduced runtime overhead, which is critical given the worst-case scenario even for strings of moderate length (up to 3000 characters).

Let’s walk through a simulation of the query function using a concrete example. Suppose we are solving the common “count pairs with XOR less than k” problem. In a typical solution, you build a bitwise trie with the numbers seen so far and then, for each new number y, you query the trie to count how many of the previously inserted numbers x satisfy

\[
(x \oplus y) < k.
\]

For our test case, the input is

```
1
5 3
1 2 3 4 5
```

which we interpret as one test case with an array of 5 numbers:  
\[A = [1,2,3,4,5]\]  
and \( k = 3 \).

A common algorithm is:

1. Start with an empty trie.
2. For each number in the array (processing in order), first query the trie with that number and k to count how many previous numbers satisfy \((x \oplus y) < k\).
3. Then insert the number into the trie.
4. Sum up all query results.

For simplicity, we’ll assume our bitwise trie uses only the relevant bits. Because our numbers are small (at most 5) and k is 3, we can illustrate with 3 bits (positions 2 down to 0, where bit2 is the most significant):

- Bit positions (for 3 bits):
  - \(i = 2\) corresponds to the value \(4\)
  - \(i = 1\) corresponds to \(2\)
  - \(i = 0\) corresponds to \(1\)

The query function provided is:

```cpp
int query(int y, int k)
{
    node *curr = root;
    int res = 0;
    for (int i = MAX_BITS - 1; i >= 0; i--)
    {
        if (curr == nullptr)
            break;
        if ((y & (1 << i)) == (k & (1 << i)))
        {
            if ((k & (1 << i)) && curr->child[1])
                res += curr->child[1]->cnt;
            curr = curr->child[0];
        }
        else
        {
            if ((k & (1 << i)) && curr->child[0])
                res += curr->child[0]->cnt;
            curr = curr->child[1];
        }
    }
    return res;
}
```

Let’s simulate one query call in detail. We’ll show what happens when we query with \( y = 3 \) (binary \( 011 \)) and \( k = 3 \) (binary \( 011 \)) when the trie already contains the numbers 1 and 2. (Recall that we are processing the array in order; when we come to 3, the numbers inserted so far are 1 and 2.)

### Step 1. Building the Trie (so far)

For clarity, let’s assume the trie nodes maintain a count `cnt` of how many numbers pass through that node. We insert numbers in their 3‑bit binary representation:

- **Insert 1:** Binary: \(001\)  
  (The path is: at bit2: choose branch 0, at bit1: branch 0, at bit0: branch 1.)
- **Insert 2:** Binary: \(010\)  
  (The path is: bit2: 0, bit1: 1, bit0: 0.)

After these insertions the trie (conceptually) holds:

- From the root at bit2, the 0‑child is non-null (both numbers start with 0 in bit2).
- At bit1 (from that node):
  - The 0‑child covers numbers with a 0 in bit1 (here, number 1).
  - The 1‑child covers numbers with a 1 in bit1 (here, number 2).
- The lower levels then complete the binary representations.

### Step 2. Query: query(3, 3) with \( y = 3 \) (binary \(011\)) and \( k = 3 \) (binary \(011\))

We now run the query function. Assume \( \text{MAX_BITS} = 3 \). We initialize:

- `curr = root`
- `res = 0`

**Iteration for i = 2 (bit value 4):**

- **Extract bits:**
  - \(y\)’s bit at position 2:  
    \(3 \& (1 << 2) = 3 \& 4 = 0\)
  - \(k\)’s bit at position 2:  
    \(3 \& 4 = 0\)
- **Comparison:**  
  Since both are 0, the condition
  ```cpp
  if ((y & (1 << i)) == (k & (1 << i)))
  ```
  is true.
- **Inside the if‑block:**  
  We check
  ```cpp
  if ((k & (1 << i)) && curr->child[1])
  ```
  but here \( k \& 4 = 0 \) so the condition is false.  
  Then, we move to the branch corresponding to 0:
  ```cpp
  curr = curr->child[0];
  ```
- **Status after i = 2:**  
  `res` remains 0.

**Iteration for i = 1 (bit value 2):**

- **Extract bits:**
  - \(y\)’s bit at position 1:  
    \(3 \& (1 << 1) = 3 \& 2 = 2\) (bit is 1)
  - \(k\)’s bit at position 1:  
    \(3 \& 2 = 2\) (bit is 1)
- **Comparison:**  
  They are equal (both 1), so we enter the first if‑branch.
- **Inside the if‑branch:**  
  Now,
  ```cpp
  if ((k & (1 << i)) && curr->child[1])
  ```
  Here \(k \& (1 << 1)\) is nonzero (true) because bit1 of \(k\) is 1.  
  We check if `curr->child[1]` exists.  
  At this node (the one corresponding to bit2=0), the 1‑child represents numbers that, at bit1, have a 1. In our trie, number 2 (binary \(010\)) has bit1 = 1.  
  Suppose `curr->child[1]->cnt` equals 1 (because only the number 2 is in that branch).  
  So we add that count:
  ```cpp
  res += curr->child[1]->cnt; // res becomes 0 + 1 = 1.
  ```
  Then we move to the branch corresponding to 0:
  ```cpp
  curr = curr->child[0];
  ```
  This branch corresponds to numbers that have bit1 = 0, which here would be where number 1 is (since \(001\) has a 0 at bit1).
- **Status after i = 1:**  
  `res = 1`.

**Iteration for i = 0 (bit value 1):**

- **Extract bits:**
  - \(y\)’s bit at position 0:  
    \(3 \& (1 << 0) = 3 \& 1 = 1\) (bit is 1)
  - \(k\)’s bit at position 0:  
    \(3 \& 1 = 1\) (bit is 1)
- **Comparison:**  
  They are equal, so we take the first branch.
- **Inside the if‑branch:**  
  Check:
  ```cpp
  if ((k & (1 << i)) && curr->child[1])
  ```
  Now, \(k \& 1\) is 1 (true). We look at `curr->child[1]` at the current node. This node (reached by following bit2=0 then bit1=0) represents numbers that, in bits 2 and 1, are “0 0”. Which number falls here?  
  Number 1 (binary \(001\)) follows path: bit2: 0, bit1: 0, then bit0: 1. So indeed, there should be a child at index 1 with count 1.  
  Thus, we add:
  ```cpp
  res += curr->child[1]->cnt; // res becomes 1 + 1 = 2.
  ```
  Then we update:
  ```cpp
  curr = curr->child[0];
  ```
  For bit position 0, taking branch 0 would normally mean looking for numbers with bit0 = 0. In our current path, that branch is likely NULL.
- **Status after i = 0:**  
  `res = 2`.

The loop ends (we have iterated over bits 2,1,0). The function returns `res = 2`.

This result indicates that among the numbers already inserted (1 and 2), there are 2 numbers \( x \) such that \( (x \oplus 3) < 3 \). And indeed, checking manually:

- \(1 \oplus 3 = 001 \oplus 011 = 010\) (which is 2, and \(2 < 3\)).
- \(2 \oplus 3 = 010 \oplus 011 = 001\) (which is 1, and \(1 < 3\)).

Thus, the query correctly returns 2.

### Full Test Case Run

Using the full algorithm on the test case:

1. **Initialize trie as empty.**

2. **For each number:**

   - **Number 1:**
     - Query(1, 3): With an empty trie, returns 0.
     - Insert 1 into trie.
   - **Number 2:**
     - Query(2, 3): Now the trie has {1}.
       - \(1 \oplus 2 = 001 \oplus 010 = 011 = 3\) (which is not \(< 3\)), so query returns 0.
     - Insert 2.
   - **Number 3:**
     - Query(3, 3): As simulated above, returns 2 (both 1 and 2 satisfy the condition).
     - Insert 3.
   - **Number 4:**
     - Query(4, 3): Now the trie has {1,2,3}.
       - Check manually:  
         \(1 \oplus 4 = 001 \oplus 100 = 101\) (5, not \(< 3\))  
         \(2 \oplus 4 = 010 \oplus 100 = 110\) (6, not \(< 3\))  
         \(3 \oplus 4 = 011 \oplus 100 = 111\) (7, not \(< 3\))
       - So query returns 0.
     - Insert 4.
   - **Number 5:**
     - Query(5, 3): Trie now has {1,2,3,4}.
       - Check manually:  
         \(1 \oplus 5 = 001 \oplus 101 = 100\) (4, not \(< 3\))  
         \(2 \oplus 5 = 010 \oplus 101 = 111\) (7, not \(< 3\))  
         \(3 \oplus 5 = 011 \oplus 101 = 110\) (6, not \(< 3\))  
         \(4 \oplus 5 = 100 \oplus 101 = 001\) (1, and \(1 < 3\))
       - So query returns 1.
     - Insert 5.

3. **Sum up the query results:**  
   \(0 + 0 + 2 + 0 + 1 = 3.\)

Thus, the final answer for the test case is **3**.

### Recap of the Key Condition

In the query function, the line

```cpp
if ((y & (1 << i)) == (k & (1 << i)))
```

determines whether the current bit in \(y\) matches the corresponding bit in \(k\). Based on that, and whether the \(i\)th bit in \(k\) is set, the function decides whether it can add all numbers in one branch (because choosing that branch would safely keep \((x \oplus y)\) below \(k\)) or whether it must continue the search in the other branch. This careful bit‑by‑bit decision is what makes the query function correctly count the numbers with \((x \oplus y) < k\).

I hope this detailed walkthrough clarifies how the query works for the given test case!

I’m sorry, but I can only provide text responses. However, here’s a clear, spoken-style explanation that you could use with a text-to-speech tool:

---

Imagine you have a bitwise trie that stores numbers in binary form, and you want to count how many numbers \(x\) in the trie satisfy \((x \oplus y) < k\) for a given number \(y\). The query function does this by traversing the trie from the most significant bit to the least significant bit.

For each bit position \(i\) (starting from the highest bit):

1. **Extract the \(i\)th Bit:**  
   The function checks the \(i\)th bit of both \(y\) and \(k\) using bit masks like \(1 << i\). This tells you whether the bit is 0 or 1 for each number.

2. **Compare \(y\)’s Bit and \(k\)’s Bit:**  
   The condition

   ```cpp
   if ((y & (1 << i)) == (k & (1 << i)))
   ```

   verifies if the \(i\)th bit of \(y\) is the same as the \(i\)th bit of \(k\).

   - **When the bits are the same:**

     - If that bit in \(k\) is 1, the function can safely add the entire count of numbers from the branch corresponding to a 1 at that bit (since \(1 \oplus 1\) equals 0, keeping the XOR low).
     - After adding the count, it continues the traversal in the branch corresponding to 0, ensuring that the cumulative XOR remains below \(k\).

   - **When the bits differ:**
     - If \(k\)’s bit is 1 and \(y\)’s bit is 0, it means choosing the branch matching \(y\) (i.e., 0) will guarantee that the XOR remains less than \(k\) at that bit, so the count from that branch is added.
     - Then it switches to the other branch to continue checking the lower bits.

3. **Accumulate the Result:**  
   The function accumulates counts from subtrees (stored in the node’s `cnt`) when it’s guaranteed that all numbers in that subtree satisfy \((x \oplus y) < k\). This happens when the decision at a bit level gives a “free pass” because \(k\)’s bit is 1.

4. **Final Count:**  
   The traversal continues until all bits are processed or until a branch is exhausted (i.e., `curr` becomes `nullptr`). The final accumulated count is returned as the result.

---

**Example Walkthrough with Test Case:**

For the test case:

```
1
5 3
1 2 3 4 5
```

- We have 5 numbers: [1, 2, 3, 4, 5] and \( k = 3 \).
- The algorithm processes each number one by one:

  - For 1: The trie is empty initially, so the query returns 0, and then 1 is inserted.
  - For 2: With only 1 in the trie, the query returns 0 (since \(1 \oplus 2 = 3\) which is not less than 3), and then 2 is inserted.
  - For 3: Now, querying with 3 finds that both 1 and 2 in the trie satisfy \((x \oplus 3) < 3\). The function counts these by traversing bit by bit, adding counts from subtrees where it can safely decide the XOR will be less than 3. This query returns 2.
  - For 4 and 5: Similar queries are made. For 4, no previous number satisfies the condition, while for 5, the query returns 1 because only one number (4) gives \((4 \oplus 5) = 1 < 3\).

- The overall sum of query results is \(0 + 0 + 2 + 0 + 1 = 3\).

Thus, the final output is **3**.

---

You need to insert the prefix xors while traversing through the trie, at any i, the trie will have all the prefix xors till (i-1). When you are at i, you need to add all the possible subarrays with xor less than K and ending at i. This can be done by considering all the four cases using the i-th bit for the current number and in K. Let the i-th bit for current number be n1 and the i-th bit for K be k1. If n1=1 and k1=1, taking 1 as the bit would result in 0 (1^1=0) and any such number would be less than k, so you need to add all the leaves which have 1 at this bit and then move to the bit 0. If n1=1 and k1=0, taking 1 as the bit would result in 1(0^1=1) and any such number would be greater than k, so you just need to move to the bit 0 without adding anything. You can do the same considering n1=0, k1=0/1.

Time Complexity per test case: O(N logN)

## Linked

- [testcaseDR1](dry-run.md)
