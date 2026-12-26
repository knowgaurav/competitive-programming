# K-th Element of Two Sorted Arrays

## Problem Summary & Pattern
- **Problem**: Given two sorted arrays `a` of size $N$ and `b` of size $M$, find the element that would be at the $K$-th position (1-indexed) in the combined sorted array.
- **Core Pattern**: **Binary Search on Value Range** ($O(\log(\text{RANGE}) \cdot (\log N + \log M))$ Time, $O(1)$ Space) or **Binary Search on Partition Cut** ($O(\log(\min(N, M)))$ Time, $O(1)$ Space).

---

## FAANG & Uber Interviewer Phrasings
- 🚗 **Uber**: *Unified Driver-Rider Fare Ranking* — Uber maintains two sorted lists of trip fare estimates from economic and premium fleets. Determine the $K$-th lowest fare across both categories dynamically.
- 🏢 **Meta**: *Merged Social Feed Ranking* — Combine two sorted streams of post engagement scores (video posts vs text posts) to compute the $K$-th top-ranked item without merging vectors in memory.
- 🔍 **Google**: *Distributed Log Timestamp Search* — Two sorted server log streams reside on distinct cluster nodes. Find the $K$-th earliest request timestamp globally.
- 📦 **Amazon**: *Catalog Inventory Price Indexing* — Two sorted vendor price lists exist in database catalogs. Identify the $K$-th cheapest price threshold for dynamic pricing algorithms.

---

## Critical Edge Cases (To State Out Loud in Interview)
- **$K = 1$ (Smallest Element)**: $K$-th element is `min(a[0], b[0])`.
- **$K = N + M$ (Largest Element)**: $K$-th element is `max(a[N-1], b[M-1])`.
- **One Empty Array ($N = 0$ or $M = 0$)**: Answer lies entirely in the non-empty array (`b[K-1]` or `a[K-1]`).
- **Duplicate Values**: Arrays containing duplicate values across `a` and `b` (e.g. `a = [1, 2, 2]`, `b = [2, 2, 3]`).
- **Range Constraints**: Value range bounds `low` and `high` must accommodate negative values or large integer limits ($10^9$ / $10^{18}$).

---

## Follow-up Questions (Round 2 Escalations)
1. **Optimal $O(\log(\min(N, M)))$ Time Complexity**: How to optimize the search to depend purely on array sizes rather than value ranges?
   - *Solution*: Perform Binary Search on the **partition cut index** `cut1` of the smaller array such that `cut1 + cut2 = K`. Validate cut bounds using `L1 <= R2` and `L2 <= R1`.
2. **Median of Two Sorted Arrays (LeetCode 4)**: How to extend this function to find the Median of two sorted arrays?
   - *Solution*:
     - If total length $(N + M)$ is odd: return `KthElement(k = (N + M + 1) / 2)`.
     - If total length $(N + M)$ is even: return `(KthElement(k = (N + M) / 2) + KthElement(k = (N + M) / 2 + 1)) / 2.0`.
3. **$K$-th Element across $P$ Sorted Arrays**: What if we are given $P$ sorted arrays instead of 2?
   - *Solution*: Min-Heap of size $P$ yielding $O(K \log P)$ time, or Binary Search on answer range in $O(\log(\text{RANGE}) \cdot P \log N)$ time.

---

## Common Cross-Questions & Probing Q&A

### Q: What is the difference between Binary Search on Answer Range vs. Partition Index?
- **Binary Search on Answer Range** (Implemented):
  - Binary searches the candidate value `mid` between `[min_val, max_val]`.
  - Uses `std::lower_bound` on both arrays to count elements $< \text{mid}$.
  - Complexity: $O(\log(\text{RANGE}) \cdot (\log N + \log M))$ time, $O(1)$ space.
- **Binary Search on Partition Index** (Optimal):
  - Binary searches the number of elements `cut1` contributed by array `a` (where `0 <= cut1 <= N`).
  - Automatically sets `cut2 = K - cut1`.
  - Complexity: $O(\log(\min(N, M)))$ time, $O(1)$ space.

### Q: Why set `low = max(0, K - M)` and `high = min(K, N)` in Partition Binary Search?
- We cannot take fewer than `0` elements from array `a`. Also, if $K > M$, we *must* take at least $K - M$ elements from array `a` because array `b` alone cannot supply $K$ elements.
- Similarly, we cannot take more than $N$ elements from array `a`, nor more than $K$ elements total.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Binary Search on Value Range (Implemented)
```cpp
int get_less_than_count(vector<int> &nums, int num) {
    auto it = lower_bound(nums.begin(), nums.end(), num);
    return (it != nums.begin()) ? (it - nums.begin()) : 0;
}

int KthElementRange(vector<int> &a, vector<int> &b, int k) {
    long long low = min(a[0], b[0]), high = max(a.back(), b.back()), res = -1;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        int count = get_less_than_count(a, mid) + get_less_than_count(b, mid);
        if (count <= k - 1) {
            res = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return res;
}
```

### Approach 2: Binary Search on Partition Cut (Optimal $O(\log(\min(N, M)))$)
```cpp
int KthElementPartition(vector<int>& a, vector<int>& b, int k) {
    int n = a.size(), m = b.size();
    if (n > m) return KthElementPartition(b, a, k); // Ensure a is smaller

    int low = max(0, k - m), high = min(k, n);
    while (low <= high) {
        int cut1 = (low + high) >> 1;
        int cut2 = k - cut1;

        int L1 = (cut1 == 0) ? INT_MIN : a[cut1 - 1];
        int L2 = (cut2 == 0) ? INT_MIN : b[cut2 - 1];
        int R1 = (cut1 == n) ? INT_MAX : a[cut1];
        int R2 = (cut2 == m) ? INT_MAX : b[cut2];

        if (L1 <= R2 && L2 <= R1) {
            return max(L1, L2);
        } else if (L1 > R2) {
            high = cut1 - 1;
        } else {
            low = cut1 + 1;
        }
    }
    return -1;
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Partition Binary Search** | $O(\log(\min(N, M)))$ | $O(1)$ | High | Optimal solution for high performance / LeetCode 4 |
| **Value Range Binary Search** | $O(\log(\text{RANGE}) \cdot (\log N + \log M))$ | $O(1)$ | Moderate | Intuitive when search range is small/bounded |
| **Two Pointers Merge** | $O(K)$ | $O(1)$ | Low | Simple code for small $K \ll N + M$ |

---

## Pitfalls & Code Bugs to Avoid
1. **Hardcoded Search Range (`high = 1e6`)**: Fails if array values exceed $10^6$ or contain negative integers. Dynamically set `low` and `high` based on array min/max elements.
2. **Incorrect Partition Bounds**: Setting `low = 0` and `high = N` without clamping to `max(0, K - M)` and `min(K, N)` causes out-of-bounds array access when $K > M$ or $K < N$.
3. **1-Indexed vs 0-Indexed $K$**: Confusing 1-based indexing ($K$-th element) with 0-based vector indices.

---

## Time & Space Complexity
- **Time Complexity**:
  - **Value Range BS (Implemented)**: $O(\log(\text{RANGE}) \cdot (\log N + \log M))$
  - **Partition Cut BS (Optimal)**: $O(\log(\min(N, M)))$
- **Auxiliary Space Complexity**: $O(1)$ auxiliary space.
