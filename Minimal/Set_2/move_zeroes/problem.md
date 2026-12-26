# Move Zeroes

## Problem Summary & Core Pattern
- **Problem**: Given an integer array `nums`, move all zeros to the end while maintaining the relative order of non-zero elements, operating in-place with $\mathcal{O}(1)$ auxiliary space.
- **Core Pattern**: **Two Pointers (In-place Partitioning / Read-Write Pointer Shift)**.

---

## FAANG Interviewer Phrasings (Real-world Stories)
- **Meta (Feed Defragmentation)**: "You are given an array representing social media feed posts where some items marked `0` are tombstoned/deleted items. Compact active posts to the front while preserving chronological order in-place."
- **Google (Log Compaction & Metrics Scrubbing)**: "In a real-time metrics array, purge all zero-metric entries by shifting them to the end of the buffer so downstream aggregation workers only scan non-zero data."
- **Amazon (Inventory Shelf Placement)**: "Reorder an array representing warehouse shelf slots where `0` indicates empty slots. Move all non-empty product slots to the left while keeping their original relative order intact."

---

## Key Edge Cases to Speak Out Loud
- **All Zeros Array** (`[0, 0, 0]`): Pointer `l` stays at `0`, pointer `r` traverses to the end. No swaps take place.
- **No Zeros Array** (`[1, 2, 3]`): Pointer `l` and `r` advance together; conditional check `l != r` prevents redundant self-swaps.
- **Zeros Already at End** (`[1, 2, 0, 0]`): Non-zero elements remain unchanged at the front.
- **Single Element Array** (`[0]` or `[5]`): Edge size $N = 1$, loop terminates in $\mathcal{O}(1)$ without index out-of-bound errors.
- **Sparse Non-Zero Array** (`[0, 0, 0, 1]`): Pointer `r` scans past all zeros until finding the non-zero element, swapping it directly to index `0`.

---

## Follow-up Questions (Round 2)
1. **Minimizing Array Writes**: "What if array write operations are extremely expensive (e.g., flash memory or distributed storage)? How can you minimize total writes?"
   - *Answer*: Instead of swapping on every non-zero element, copy non-zero values to `nums[l++]` only when `l != r`, and fill the remaining indices `[l, N-1]` with `0` in a second pass. This guarantees at most $N$ writes total.
2. **Move Custom Target Value ($K$)**: "What if instead of `0`, we need to move all occurrences of target value $K$ to the end?"
   - *Answer*: Replace the non-zero condition `nums[r] != 0` with `nums[r] != K`.
3. **Unstable Ordering (Fewer Operations)**: "If preserving relative order of non-zeros is NOT required, can we optimize further?"
   - *Answer*: Yes, use Hoare's two-pointer partition scanning from both ends (`l=0, r=N-1`). Swap when `nums[l] == 0` and `nums[r] != 0`. Total swaps are bounded by at most the count of zeros.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is Two-Pointer Swap preferred over a two-pass non-zero copy + zero-fill?**
  - *A*: Two-pointer swap handles non-zero shifting and zero filling concurrently in a single pass. However, two-pass write copy is superior when write operations dominate runtime cost.
- **Q: Can we solve this using standard library routines in C++?**
  - *A*: Yes, `std::stable_partition(nums.begin(), nums.end(), [](int x) { return x != 0; });` partitions non-zeros stably to the left in linear time.
- **Q: Why can't we use two pointers starting from opposite ends (`l=0, r=N-1`)?**
  - *A*: Partitioning from both ends reverses or alters the original order of non-zero elements, violating the relative order constraint.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Two-Pointer Swap (Optimized Single Pass)
```cpp
void moveZeroesSwap(vector<int>& nums) {
    for (int l = 0, r = 0; r < nums.size(); r++) {
        if (nums[r] != 0) {
            if (l != r) swap(nums[l], nums[r]);
            l++;
        }
    }
}
```

### Approach 2: Non-Zero Write Copy + Zero Fill (Minimal Writes)
```cpp
void moveZeroesTwoPass(vector<int>& nums) {
    int l = 0;
    for (int r = 0; r < nums.size(); r++) {
        if (nums[r] != 0) {
            nums[l++] = nums[r];
        }
    }
    while (l < nums.size()) {
        nums[l++] = 0;
    }
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Max Writes | Best Use Case |
|---|---|---|---|---|
| **Two-Pointer Swap (Naïve)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $2N$ writes | Basic implementation |
| **Two-Pointer Swap (Optimized `l != r`)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $2 \times \text{count}(0)$ | Standard FAANG single pass |
| **Write Copy + Zero Fill** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\le N$ writes | Minimal write environments |
| **`std::stable_partition`** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | Production C++ |

---

## Pitfalls & Code Bugs to Avoid
1. **Breaking Stability**: Swapping from opposite ends (`l=0, r=N-1`) destroys original element sequence.
2. **Redundant Self-Swaps**: Executing `swap(nums[l], nums[r])` when `l == r` causes unnecessary array mutations.
3. **Out-of-Bounds Indexing**: Not terminating `r` loop properly when array size is 0 or 1.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass scanning array of size $N$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space for in-place pointer manipulation.
