---
type: support
title: Subarrays with XOR Less Than K — Dry Run
parent_problem: '[[topics/tries/bits/subarrays-with-xor-less-than-k/problem]]'
topic: tries
---

# Test Case Dry Run for the problem

[Subarrays with XOR Less Than K](problem.md) · [Study home](../../../../Study_Home.md)

Let's simulate the execution of the second code sample with the following input:

```
1
5
74 14 5 6 9
```

This means there is 1 test case with 5 numbers: 74, 14, 5, 6, and 9.

### Step-by-Step Execution

1. **Initialization:**

   - A trie is created with a root node.
   - The value **0** is inserted into the trie. This allows us to consider subarrays that start at index 0.
   - Two variables are initialized:
     - `pre = 0` (to hold the prefix XOR)
     - `ans = 0` (to store the maximum XOR found so far)

2. **Processing the Array:**

   The code iterates over the array, updating `pre` (the prefix XOR) and computing the maximum XOR with any previously seen prefix.

   - **First element (74):**

     - Update: `pre = 0 XOR 74 = 74`
     - `findMaxXOR(74, head)` compares `74` with the only number in the trie (which is **0**).
     - `74 XOR 0 = 74`
     - `ans` becomes `max(0, 74) = 74`
     - Then, insert `74` into the trie.

   - **Second element (14):**

     - Update: `pre = 74 XOR 14 = 68`
     - Now the trie contains **0** and **74**.
     - The XOR candidates are:
       - `68 XOR 0 = 68`
       - `68 XOR 74 = 14`
     - The maximum from these is **68**, so `ans` remains `max(74, 68) = 74`
     - Insert `68` into the trie.

   - **Third element (5):**

     - Update: `pre = 68 XOR 5 = 65`
     - Trie now holds **0, 74, 68**.
     - XOR values:
       - `65 XOR 0 = 65`
       - `65 XOR 74 = 11`
       - `65 XOR 68 = 5`
     - The maximum is **65**; hence, `ans` remains `max(74, 65) = 74`
     - Insert `65` into the trie.

   - **Fourth element (6):**

     - Update: `pre = 65 XOR 6 = 71`
     - Trie now contains **0, 74, 68, 65**.
     - XOR values:
       - `71 XOR 0 = 71`
       - `71 XOR 74 = 13`
       - `71 XOR 68 = 3`
       - `71 XOR 65 = 6`
     - The maximum is **71**; `ans` still is `max(74, 71) = 74`
     - Insert `71` into the trie.

   - **Fifth element (9):**
     - Update: `pre = 71 XOR 9 = 78`
       - **Explanation:** In binary, 71 is `01000111` and 9 is `00001001`. Their XOR is `01001110`, which is **78**.
     - Trie now holds **0, 74, 68, 65, 71**.
     - XOR values:
       - `78 XOR 0 = 78`
       - `78 XOR 74 = 4`
       - `78 XOR 68 = 10`
       - `78 XOR 65 = 15`
       - `78 XOR 71 = 9`
     - The best candidate here is **0**, giving **78**.
     - Now, `ans` becomes `max(74, 78) = 78`
     - Insert `78` into the trie.

3. **Final Output:**

   After processing all elements, the code outputs the final value of `ans`, which is **78**.

### Summary

For the input:

```
1
5
74 14 5 6 9
```

The program prints:

```
78
```

This is the maximum XOR value for any subarray of the given array.

## Linked
