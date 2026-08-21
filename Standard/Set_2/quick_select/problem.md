# Quickselect ($K$-th Smallest / Largest Element)

## 1. Problem Summary & Core Pattern

Given an unsorted array of $N$ elements and an integer $K$, find the $K$-th smallest (or largest) element without fully sorting the array. **Core pattern: Quickselect / Hoare's Selection Algorithm (Divide and Conquer with Pruning)** — partitions the array around a pivot like Quicksort, but recursively recurses into only **one** partition where the target index lies, achieving $O(N)$ average time.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"Given millions of ride completion durations logged in real-time, compute the median ($p_{50}$) or 95th percentile ($p_{95}$) trip duration efficiently without paying the $O(N \log N)$ sorting cost."*
- 🏢 **Meta**: *"Retrieve the $K$-th most engaging post or comment from a dynamic feed with $N$ candidates in $O(N)$ average time to power ranking thresholds."*
- 🔍 **Google**: *"Find the $K$-th smallest latency across $N$ microservice endpoints. Explain how to prevent worst-case $O(N^2)$ degradation when input is adversary-crafted or pre-sorted."*
- 📦 **Amazon**: *"Find the $K$-th cheapest product variant among millions of warehouse SKUs to set dynamic flash sale pricing."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$K = 1$ (Minimum element)**: Corresponds to target 0-indexed position `0`.
- **$K = N$ (Maximum element)**: Corresponds to target 0-indexed position `N - 1`.
- **All elements identical (e.g., `[7, 7, 7, 7, 7]`)**: Partitioning logic must avoid infinite recursion or $O(N^2)$ degradation.
- **Pre-sorted or reverse-sorted input**: Deterministic pivot (first/last element) triggers worst-case $O(N^2)$; randomized pivot or median-of-three fixes this.
- **Duplicate values with distinct indices**: Must correctly preserve counts so that the $K$-th smallest count accounts for duplicates.

---

## 4. Follow-up Questions (Round 2)

1. **Guaranteed $O(N)$ worst-case time**: *"How do you eliminate the $O(N^2)$ worst case entirely?"* (Use Median of Medians algorithm: partition into groups of 5, find medians recursively, use the median of medians as the pivot for strict $O(N)$ worst-case).
2. **Finding Top $K$ elements**: *"What if we need all $K$ smallest elements, not just the single $K$-th element?"* (Once Quickselect places the $K$-th element at index $K-1$, the first $K$ elements `[0 ... K-1]` are guaranteed to be the $K$ smallest elements in arbitrary order).
3. **Streaming Data / Online Queries**: *"What if numbers arrive in a continuous stream and we query the $K$-th element repeatedly?"* (Use a Max-Heap of size $K$ for $O(\log K)$ per insertion, or two balanced heaps for dynamic median).

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why is Quickselect $O(N)$ on average while Quicksort is $O(N \log N)$?**
> Quicksort recurses into **both** left and right partitions: $T(N) = 2T(N/2) + O(N) \implies O(N \log N)$. Quickselect drops one half at each step: $T(N) = T(N/2) + O(N) = N + N/2 + N/4 + \dots \le 2N = O(N)$ (geometric series sum).

**Q: Lomuto vs Hoare Partitioning — which is better for Quickselect?**
> Lomuto is easier to implement and guarantees the pivot lands exactly at its final sorted index `p`, allowing exact comparison with target index `k`. Hoare does fewer swaps and handles duplicates better, but the pivot index is a boundary, requiring careful index matching.

**Q: Why use randomized pivot selection?**
> A fixed pivot (e.g., `nums[low]` or `nums[high]`) produces an unbalanced $1$ vs $N-1$ partition on pre-sorted arrays, degrading time to $O(N^2)$. Choosing a random index `rand() % (high - low + 1) + low` guarantees expected $O(N)$ performance for any input distribution.

---

## 6. Alternative Solutions & Trade-off Table

### A. Randomized Quickselect (Iterative / Optimal)

```cpp
int partition(vector<int>& nums, int l, int r) {
    int randIdx = l + rand() % (r - l + 1);
    swap(nums[randIdx], nums[r]);
    int pivot = nums[r], i = l;
    for (int j = l; j < r; j++) {
        if (nums[j] <= pivot) {
            swap(nums[i], nums[j]);
            i++;
        }
    }
    swap(nums[i], nums[r]);
    return i; // pivot is now at index i
}

int quickSelect(vector<int>& nums, int k) {
    int target = k - 1; // 0-indexed
    int l = 0, r = nums.size() - 1;
    while (l <= r) {
        int p = partition(nums, l, r);
        if (p == target) return nums[p];
        else if (p < target) l = p + 1;
        else r = p - 1;
    }
    return -1;
}
```

### B. Min-Heap / Max-Heap

```cpp
// Finding K-th smallest using Max-Heap of size K: O(N log K)
int kthSmallestHeap(vector<int>& nums, int k) {
    priority_queue<int> maxH;
    for (int x : nums) {
        maxH.push(x);
        if (maxH.size() > k) maxH.pop();
    }
    return maxH.top();
}
```

### Trade-off Table

| Approach | Average Time | Worst Time | Space | Modifies Input? | Best Use Case |
|---|---|---|---|---|---|
| Quickselect (Randomized) | $O(N)$ | $O(N^2)$ | $O(1)$ | Yes | General in-memory arrays (standard interview choice) |
| `std::nth_element` (C++) | $O(N)$ | $O(N)$ (Introsselect) | $O(1)$ | Yes | Production C++ code (falls back to Median of Medians) |
| Max-Heap (size $K$) | $O(N \log K)$ | $O(N \log K)$ | $O(K)$ | No | Streaming data, or when $K \ll N$ and input is read-only |
| Full Sort (`std::sort`) | $O(N \log N)$ | $O(N \log N)$ | $O(\log N)$ | Yes | Multiple $K$-th queries on static array |

---

## 7. Bugs & Pitfalls to Avoid

- **1-based $K$ vs 0-based index**: Forgetting `target = K - 1` causes off-by-one errors when querying the array.
- **Deterministic pivot worst-case**: Choosing `nums[0]` as pivot causes $O(N^2)$ runtime on sorted test cases and LeetCode TLE.
- **Modifying original array unintentionally**: Quickselect rearranges elements in-place. If the problem requires immutable inputs, pass a copy.
- **Stack overflow in recursive Quickselect**: Unbalanced partitions can cause recursion depth $O(N)$. Using an iterative `while (l <= r)` loop guarantees $O(1)$ space.

---

## 8. Time & Space Complexity

- **Time Complexity**:
  - **Average Case**: $O(N)$ — Halving search range at each step yields $N + N/2 + N/4 + \dots = O(N)$.
  - **Worst Case**: $O(N^2)$ — If bad pivots partition into $1$ and $N-1$ repeatedly (mitigated by randomized pivot or Introselect).
- **Auxiliary Space**: $O(1)$ for the iterative implementation; $O(\log N)$ stack frames for recursive implementation.
