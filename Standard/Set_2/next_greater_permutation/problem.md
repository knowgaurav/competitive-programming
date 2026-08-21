# Next Greater Permutation

## 1. Problem Summary & Core Pattern

Given an array of integers representing a permutation, rearrange it into the lexicographically next greater permutation in-place. If no greater permutation exists (i.e., array is sorted in descending order), rearrange it to the lowest possible order (sorted ascending). **Core pattern: Two-Pointers / Suffix Analysis (Narayana Pandita's Algorithm)** — find the first decreasing element from the right (pivot), swap with the smallest element larger than it in the suffix, and reverse the suffix.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"Given a priority queue of scheduled pickups represented as a sequence of ride IDs, find the next lexicographically optimal dispatch sequence to test routing permutations without recomputing from scratch."*
- 🏢 **Meta**: *"Generate the next ranking configuration of items in a user's feed strictly greater than the current layout, ensuring minimum change from the current view."*
- 🔍 **Google**: *"Implement `std::next_permutation` from scratch in $O(N)$ time and $O(1)$ extra space. Handle arrays with duplicate elements without allocating auxiliary memory."*
- 📦 **Amazon**: *"A warehouse sorting system processes pallets indexed by IDs. Find the next batch arrangement sequence that comes lexicographically after the current batch order."*

---

## 3. Key Edge Cases to Speak Out Loud

- **Array of length 1 ($N = 1$)**: Return immediately; only 1 permutation exists.
- **Strictly decreasing order (e.g., `[5, 4, 3, 2, 1]`)**: No next greater permutation exists. Entire array reverses to `[1, 2, 3, 4, 5]`.
- **Strictly ascending order (e.g., `[1, 2, 3, 4, 5]`)**: Pivot is at $N-2$; swap last two elements `[1, 2, 3, 5, 4]`.
- **Duplicates present (e.g., `[1, 5, 1]`, `[2, 3, 1, 3, 3]`)**: The pivot check must be strict inequality `v[i] < v[i+1]` and the swap target must be strictly greater than pivot (`v[j] > v[pivot]`) to ensure progression.
- **All elements identical (e.g., `[2, 2, 2]`)**: Pivot remains `-1`; array reverses to itself.

---

## 4. Follow-up Questions (Round 2)

1. **Previous Permutation**: *"How do you modify this algorithm to find the lexicographically previous smaller permutation?"* (Find first increasing element from right `v[i] > v[i+1]`, swap with greatest element smaller than pivot, reverse suffix.)
2. **$K$-th Next Permutation**: *"How to find the $K$-th next permutation directly without calling `next_permutation` $K$ times?"* (Use factorial number system / Lehmer code in $O(N^2)$ or $O(N \log N)$ with Segment Tree/Fenwick Tree.)
3. **Stream of Permutations**: *"Can you generate all $N!$ permutations in lexicographical order without recursion stack overhead?"* (Sort array initially, repeatedly call $O(N)$ next permutation until reverse-sorted.)

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why does reversing the suffix after swapping produce the smallest next permutation?**
> The suffix to the right of the pivot was strictly decreasing (maximum lexicographical arrangement for those elements). After swapping the pivot with the next strictly larger element, the suffix remains strictly decreasing. Reversing it transforms it into strictly ascending order, making it the minimum possible lexicographical arrangement for that prefix.

**Q: Why do we scan from right to left to find the pivot?**
> We want the next permutation to be as close to the current one as possible. Modifying the rightmost possible index minimizes the change in value/magnitude.

**Q: Can we use binary search to find the element to swap with `v[pivot]`?**
> Yes, because the suffix `v[pivot+1 ... N-1]` is sorted in non-ascending (descending) order. We can use `upper_bound` with a custom comparator in $O(\log N)$ time, though overall time complexity remains $O(N)$ due to reversing the suffix.

---

## 6. Alternative Solutions & Trade-off Table

### A. Two-Pointer Single Pass from Right (Standard & Optimal)

```cpp
void nextPermutation(vector<int>& nums) {
    int n = nums.size(), i = n - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) i--;
    if (i >= 0) {
        int j = n - 1;
        while (nums[j] <= nums[i]) j--;
        swap(nums[i], nums[j]);
    }
    reverse(nums.begin() + i + 1, nums.end());
}
```

### B. Binary Search for Successor in Suffix

```cpp
void nextPermutationBS(vector<int>& nums) {
    int n = nums.size(), i = n - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) i--;
    if (i >= 0) {
        // Suffix is decreasing; find rightmost element > nums[i]
        auto it = upper_bound(nums.rbegin(), nums.rbegin() + (n - 1 - i), nums[i]);
        int j = n - 1 - (it - nums.rbegin());
        swap(nums[i], nums[j]);
    }
    reverse(nums.begin() + i + 1, nums.end());
}
```

### Trade-off Table

| Approach | Time | Auxiliary Space | In-Place? | Best Use Case |
|---|---|---|---|---|
| Linear Suffix Scan (Two Pointers) | $O(N)$ | $O(1)$ | Yes | Industry standard, simplest implementation |
| Binary Search on Suffix | $O(N)$ | $O(1)$ | Yes | Slightly fewer comparisons ($O(\log N)$ swaps), but same asymptotic time |
| Brute Force (Generate all permutations) | $O(N! \cdot N)$ | $O(N! \cdot N)$ | No | Infeasible for $N > 12$ |

---

## 7. Bugs & Pitfalls to Avoid

- **Handling duplicates in pivot detection**: Using `v[i] <= v[i+1]` instead of `v[i] < v[i+1]` skips valid pivot elements when duplicate values neighbor each other.
- **Scanning direction for next greater**: When searching for the swap target from left to right, failing to pick the *rightmost* element strictly greater than `v[pivot]` breaks ordering with duplicates (e.g., `[1, 5, 1]` or `[2, 3, 1, 3, 3]`). Scanning from right to left directly finds the correct rightmost element.
- **Off-by-one on reverse**: Reversing from `pivot` instead of `pivot + 1` destroys the swapped pivot element.

---

## 8. Time & Space Complexity

- **Time Complexity**: $O(N)$ — At most two linear scans across the array (one for pivot, one for swap element) and one linear reversal of the suffix.
- **Auxiliary Space**: $O(1)$ — Modified strictly in-place with no dynamic memory allocation.
