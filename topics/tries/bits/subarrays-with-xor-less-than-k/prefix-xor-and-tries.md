---
type: support
title: Subarrays with XOR Less Than K — Prefix XOR and Tries
parent_problem: '[[topics/tries/bits/subarrays-with-xor-less-than-k/problem]]'
topic: tries
---

# Prefix XORs and Tries

[Subarrays with XOR Less Than K](problem.md) · [Study home](../../../../Study_Home.md)

Let's break down the concept of prefix XORs and how they work in conjunction with a Trie data structure:

---

### 1. What Is a Prefix XOR?

For an array \( A[0 \dots n-1] \), the prefix XOR is defined as follows:

\[
\text{prefixXOR}[i] = A[0] \oplus A[1] \oplus \dots \oplus A[i]
\]

with the convention that \(\text{prefixXOR}[-1] = 0\). Using this, the XOR of any subarray \(A[l \dots r]\) can be computed as:

\[
A[l] \oplus A[l+1] \oplus \dots \oplus A[r] = \text{prefixXOR}[r] \oplus \text{prefixXOR}[l-1]
\]

This is because XOR is both associative and commutative, which allows the cancellation of common parts.

---

### 2. Storing Prefix XORs in a Trie

A bitwise Trie is a tree data structure where each node represents a bit (either 0 or 1). Here’s how prefix XORs are used with a Trie:

- **Insertion:**  
  As you compute the prefix XOR values while iterating through the array, you insert each prefix XOR into the Trie.
  - You convert the number into its binary form.
  - Starting from the most significant bit, you traverse the Trie. If a branch (0 or 1) does not exist for the current bit, you create a new node.
- **Querying:**  
  One common problem is to find, for a given prefix XOR \( p \), another prefix XOR already in the Trie that maximizes (or sometimes minimizes) \( p \oplus q \).

  - **To maximize XOR:**  
    For each bit position, you would ideally choose the opposite bit from \( p \) (because \( 0 \oplus 1 = 1 \) and \( 1 \oplus 0 = 1 \)).  
    If the opposite branch exists, you take it; if not, you take the same branch.

  - **For counting subarrays with a given property:**  
    The Trie can also store counts in each node (i.e., how many numbers pass through that node). Then, you can query the Trie to count how many prefix XORs \( q \) satisfy a condition like \( (p \oplus q) < k \) for a given \( k \).

---

### 3. Example: Maximum Subarray XOR

Imagine you have an array and you want to find a subarray with the maximum XOR. Here's the typical approach using prefix XORs and a Trie:

1. **Initialize:**  
   Insert the initial value \(0\) (i.e., \(\text{prefixXOR}[-1]\)) into the Trie.

2. **Iterate Through the Array:**  
   For each index \( i \):
   - Compute \( p = \text{prefixXOR}[i] \).
   - Query the Trie with \( p \) to find the prefix XOR \( q \) (from indices before \( i \)) that maximizes \( p \oplus q \).
   - Update your answer if \( p \oplus q \) is greater than the current maximum.
   - Insert \( p \) into the Trie for future queries.

The key idea is that the XOR of any subarray \( A[l \dots i] \) is just \( \text{prefixXOR}[i] \oplus \text{prefixXOR}[l-1] \). By storing all the prefix XORs in the Trie, you can efficiently search for the best candidate for each new prefix XOR value.

---

### 4. Visualizing the Process

Imagine the binary representation of prefix XOR values being inserted into a Trie. For each number:

- **Insertion:**  
  You start at the root and follow a path corresponding to the bits of the prefix XOR. New nodes are created as needed.
- **Query:**  
  When querying with a prefix XOR \( p \), you traverse the Trie. At each bit:
  - If you’re trying to maximize \( p \oplus q \), you’d check if the opposite bit exists (i.e., if \( p \)’s bit is 0, you prefer a 1, and vice versa).
  - If it exists, you move in that direction because it contributes a \(1\) in that bit position of the XOR result.
  - If not, you follow the available branch.

---

### 5. Summary

- **Prefix XORs:** Allow you to compute the XOR of any subarray quickly.
- **Trie Structure:** Efficiently stores the binary representations of these prefix XOR values.
- **Combined Use:**
  - In maximum subarray XOR problems, for each new prefix XOR, you query the Trie to find the prefix that, when XORed with the current prefix, gives the maximum result.
  - In counting problems, you can modify the Trie nodes to store counts, which lets you count the number of prefix XORs satisfying a condition (e.g., \( (p \oplus q) < k \)).

This combination of prefix XORs and a Trie leverages the binary nature of XOR and allows solving these problems in efficient time—often in linear time relative to the size of the input.

---

I hope this explanation clarifies how prefix XORs work with a Trie! If you need further details or examples, feel free to ask.

- [subarraysWithXORLessThanK](subarrays-with-xor-less-than-k.md)
