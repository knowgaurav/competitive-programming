---
type: support
title: Subarrays with XOR Less Than K — Correction
parent_problem: '[[topics/tries/bits/subarrays-with-xor-less-than-k/problem]]'
topic: tries
---

[Subarrays with XOR Less Than K](problem.md) · [Study home](../../../../Study_Home.md)

The issue is with the logic inside your function `getNoOfSubarraysLessThanK`. In its current form, it only handles the case when the bit in your prefix XOR (let’s call it `n1`) equals the corresponding bit in `k` (denoted as `k1`). Moreover, the branching is not consistent with the standard approach for counting subarrays with XOR less than a given \( k \).

Let’s break it down:

### What Should Happen

For each bit \( i \) (from the most significant to the least significant), let:

- \( b \) be the \( i \)th bit of the current prefix XOR (`num`).
- \( k\text{bit} \) be the \( i \)th bit of \( k \).

The standard logic for the query is:

- **If \( k\text{bit} \) is 1:**
  - **Add:** You can add all numbers in the branch corresponding to \( b \) (because choosing the same bit gives \( (b \oplus b)=0 \), which is definitely less than 1).
  - **Then Move:** Continue the search in the branch corresponding to \( 1-b \) (since this is the only branch that can potentially still give an overall XOR less than \( k \)).
- **If \( k\text{bit} \) is 0:**
  - **No Addition:** You cannot add any numbers from the other branch because that would immediately make the \( i \)th bit of the XOR 1, which is not allowed when \( k\text{bit} \) is 0.
  - **Then Move:** Continue in the branch corresponding to \( b \).

In pseudo-code, this typically looks like:

```cpp
for (int i = MAX_BITS - 1; i >= 0; i--) {
    if (!curr) break;
    int b = (num & (1 << i)) ? 1 : 0;
    int kbit = (k & (1 << i)) ? 1 : 0;
    if (kbit == 1) {
        if (curr->children[b])
            res += curr->children[b]->cnt;
        curr = curr->children[1 - b];
    } else {
        curr = curr->children[b];
    }
}
```

### What’s Wrong in Your Code

1. **Handling When \( n1 == k1 \):**  
   Your code uses an `if (n1 == k1)` block to decide what to do. However, this only addresses the situation when the bit of `num` matches the bit of \( k \). You never explicitly handle the case when they differ, which is critical.

2. **Incorrect Branching for \( k1 == 0 \):**  
   In the branch where \( n1 == k1 \) and \( k1 == 0 \) (so \( n1 \) is 0), your code does:

   ```cpp
   // This branch is for when k1 is 0:
   if(k1){
       if(curr->children[0]){
           res += curr->children[0]->cnt;
       }
   }
   curr = curr->children[1];
   ```

   Notice:

   - The condition `if(k1)` is false (since \( k1 \) is 0), so nothing is added.
   - Then, you move to `curr->children[1]` regardless.

   **But standard logic requires:** When \( k1 \) is 0, you must continue in the branch corresponding to the bit \( b \) (which in this case is 0), i.e. `curr = curr->children[0];`.

3. **No Else Clause for \( n1 \neq k1 \):**  
   If the bits of `num` and \( k \) are different, your code doesn’t have an `else` block. This means you never consider the case when \( n1 \neq k1 \), which is essential for the correct counting.

### Why the Output Is Zero

Because of the above logic errors:

- In many cases, your traversal does not correctly add counts from the subtrees that meet the condition.
- The branch taken for \( k1 == 0 \) is incorrect (always moving to `curr->children[1]` instead of `curr->children[0]`).
- As a result, the accumulator `res` is never incremented as expected, and the function returns 0.

### How to Fix It

You should modify the `getNoOfSubarraysLessThanK` function so that it follows the standard approach. Here’s a corrected version:

```cpp
int getNoOfSubarraysLessThanK(int num, int k) {
    TrieNode* curr = root;
    int res = 0;

    for (int i = 31; i >= 0; i--) {
        if (!curr)
            break;

        int b = (num & (1 << i)) ? 1 : 0;
        int kbit = (k & (1 << i)) ? 1 : 0;

        if (kbit == 1) {
            // If k's bit is 1, we can add all numbers in the branch with the same bit as num.
            if (curr->children[b])
                res += curr->children[b]->cnt;
            // Then continue with the branch that is the opposite of b.
            curr = curr->children[1 - b];
        } else {
            // If k's bit is 0, we must follow the branch that matches b.
            curr = curr->children[b];
        }
    }

    return res;
}
```

This version:

- Checks the bit in \( k \) directly.
- Adds counts from the appropriate branch when \( k\text{bit} \) is 1.
- Continues along the correct branch when \( k\text{bit} \) is 0.
- Handles all cases explicitly.

### Final Note

After fixing the query logic, the rest of your code (which computes the prefix XORs and uses the Trie to count valid subarrays) should work correctly. The key point is that the logic inside `getNoOfSubarraysLessThanK` was flawed, leading to a situation where the result `res` was never incremented, hence the output of zero.

[subarraysWithXORLessThanK](subarrays-with-xor-less-than-k.md)
