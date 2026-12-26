---
type: support
title: Subarrays with XOR Less Than K — Notes
parent_problem: '[[topics/tries/bits/subarrays-with-xor-less-than-k/problem]]'
topic: tries
---

# BIT Trie Notes

[Subarrays with XOR Less Than K](problem.md) · [Study home](../../../../Study_Home.md)

The issue is that the code never inserts the initial prefix XOR value (which is 0) into the trie. In the maximum subarray XOR algorithm using prefix XORs, you need to insert 0 before processing any elements. This allows you to consider subarrays that start at index 0.

### Why It Matters

For any subarray starting at index 0, the XOR is just the prefix XOR itself. In the typical approach, we define:
\[
\text{pre}[i] = v[0] \oplus v[1] \oplus \dots \oplus v[i]
\]
Then, the XOR of a subarray from 0 to \(i\) is:
\[
\text{pre}[i] \oplus 0 = \text{pre}[i]
\]
If you don’t insert 0 initially, the algorithm only compares new prefix XORs against previously inserted ones. In your code, during the first iteration the trie is effectively empty (only the root exists with no children), so the first call to `bt.maxXOR(pre)` returns 0, and you miss the possibility that the maximum subarray XOR could be the first element’s prefix XOR.

### How to Fix It

Insert the value 0 into the trie before processing any numbers. For example, at the beginning of your `solve()` function, do:

```cpp
// Insert initial prefix XOR 0.
bt.insert(0);
```

This way, when you process the first element, you'll compare its prefix XOR with 0, and if the first element itself produces a high XOR value, it will be correctly considered.

### Corrected Code Snippet

Below is the adjusted `solve()` function with the necessary insertion:

```cpp
void solve() {
  bitTrie bt;

  int N;
  cin >> N;
  vector<int> nums(N);
  int res = 0, pre = 0;

  // Insert initial prefix XOR (0)
  bt.insert(0);

  for(int &n : nums){
    cin >> n;
    pre ^= n;
    res = max(res, bt.maxXOR(pre));
    bt.insert(pre);
  }

  cout << res << endl;
}
```

With this change, for the testcase

```
1
5
74 14 5 6 9
```

the code will correctly consider the subarray starting at index 0, and it will compute the maximum XOR subarray correctly.

- [prefixXORAndTries](prefix-xor-and-tries.md)
