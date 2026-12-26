# Sort Colors (Dutch National Flag Algorithm)

## Problem Summary & Core Pattern
- **Problem**: Given an array `nums` of $N$ elements colored Red (`0`), White (`1`), or Blue (`2`), sort them in-place so that elements of the same color are adjacent, in the order `0`, `1`, `2`.
- **Core Pattern**: **Dutch National Flag Algorithm (Three Pointers: `l`, `m`, `r`)**. Invariant partitions: `[0 ... l-1]` is `0`, `[l ... m-1]` is `1`, `[m ... r]` is unexamined, and `[r+1 ... N-1]` is `2`.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Tiered Driver Dispatch / SLA Triaging)**: "You process driver-rider dispatch requests tagged by response SLA tier: Priority (`0`), Standard (`1`), and Saver (`2`). Reorder the request buffer in-place in $\mathcal{O}(N)$ time and $\mathcal{O}(1)$ space so dispatch workers process Priority requests first, followed by Standard and Saver."
- 🏢 **Meta (Feed Post Priority Sorting)**: "Content posts in user feeds are classified into High Priority (`0`), Normal (`1`), and Low Priority (`2`). Sort an array of live feed posts in-place using a single pass with constant extra memory."
- 🔍 **Google (Multi-Tier Log Compaction)**: "An in-memory telemetry buffer categorizes system logs into Critical Errors (`0`), Warnings (`1`), and Info messages (`2`). Compact and group these logs in-place without auxiliary buffer allocations or full sorting routines."
- 📦 **Amazon (Warehouse Conveyor Belt Routing)**: "Packages on a conveyor belt are tagged with delivery speed codes: Next-Day (`0`), Two-Day (`1`), and Standard Ground (`2`). Organize the conveyor array in-place so packages are grouped sequentially by delivery tier."

---

## Key Edge Cases to Speak Out Loud
- **All Identical Elements** (`[0, 0, 0]`, `[1, 1, 1]`, or `[2, 2, 2]`): `m` traverses smoothly without out-of-bounds errors or unnecessary swaps.
- **Already Sorted Array** (`[0, 0, 1, 2]`): Pointers increment/decrement linearly in $N$ iterations.
- **Reverse Sorted Array** (`[2, 2, 1, 0, 0]`): Swaps dynamically push `2`s right and `0`s left while maintaining loop invariants.
- **Missing Color Categories** (`[2, 0, 2, 0]` or `[0, 1, 0]`): The algorithm correctly groups existing colors without breaking when a category is absent.
- **Single Element / Small Input** (`[0]` or `[2]`): Edge size $N=1$, terminates cleanly on `m <= r`.

---

## Follow-up Questions (Round 2)
1. **$K$ Categories / Colors ($K > 3$)**: "What if there are $K$ distinct categories instead of 3?"
   - *Answer*: Use Counting Sort ($\mathcal{O}(N + K)$ time, $\mathcal{O}(K)$ space). If in-place $\mathcal{O}(1)$ space is strictly required, use recursive multi-way QuickSelect/QuickSort partitioning ($\mathcal{O}(N \log K)$ time).
2. **Object Stability**: "What if elements are complex objects (e.g. key-value pairs) and stability (preserving original relative order of identical keys) is mandatory?"
   - *Answer*: Dutch National Flag with swaps is **not stable**. Must use two-pass Counting Sort with prefix sums and an auxiliary array ($\mathcal{O}(N)$ time, $\mathcal{O}(N)$ auxiliary space) to preserve relative ordering.
3. **Minimizing Write Operations**: "If array write operations are costly (e.g., flash memory), how do you minimize writes?"
   - *Answer*: Counting sort calculates exact color frequencies and writes each array index at most once ($N$ writes total), whereas DNF can perform up to $N$ swaps ($2N$ element writes).

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why do we increment `m` when `arr[m] == 0`, but NOT when `arr[m] == 2` after a swap?**
  - *A*: Elements to the left of `m` (`< m`) have already been evaluated and are guaranteed to be `0` or `1`. Thus `arr[l]` is a known value (`0` or `1`), making the swapped element at `arr[m]` safe to skip (`m++`). However, `arr[r]` comes from the unexamined region (`m <= index <= r`), so the value swapped into `arr[m]` could be `0`, `1`, or `2` and must be evaluated in the next iteration.
- **Q: Why is the loop condition `m <= r` instead of `m < r`?**
  - *A*: The index `r` points to an unexamined element. When `m == r`, that element has not yet been processed. Using `m < r` would terminate early and leave `arr[r]` unclassified.
- **Q: Can we solve this in two passes using counting?**
  - *A*: Yes. Pass 1 counts occurrences of `0`, `1`, `2`. Pass 2 overwrites the array. Trade-off: Counting requires 2 passes ($2N$ array reads), whereas DNF completes in a single pass ($N$ array reads).

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Dutch National Flag (3 Pointers - Single Pass)
```cpp
void sortColorsDNF(vector<int>& nums) {
    int l = 0, m = 0, r = nums.size() - 1;
    while (m <= r) {
        if (nums[m] == 0) swap(nums[l++], nums[m++]);
        else if (nums[m] == 1) m++;
        else swap(nums[m], nums[r--]);
    }
}
```

### Approach 2: Two-Pass Counting Sort
```cpp
void sortColorsCounting(vector<int>& nums) {
    int c0 = 0, c1 = 0, c2 = 0;
    for (int x : nums) {
        if (x == 0) c0++;
        else if (x == 1) c1++;
        else c2++;
    }
    int idx = 0;
    while (c0--) nums[idx++] = 0;
    while (c1--) nums[idx++] = 1;
    while (c2--) nums[idx++] = 2;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Pass Count | Stable? | Best Use Case |
|---|---|---|---|---|---|
| **Dutch National Flag** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | No | Standard FAANG single pass constraint |
| **Counting Sort** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 2 Passes | No (In-place) | Minimal logic / code simplicity |
| **Stable Counting Sort** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | 2 Passes | Yes | Object sorting maintaining relative order |
| **`std::sort` (IntroSort)** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(\log N)$ | 1 Pass | No | Generic sorting without range bounds |

---

## Pitfalls & Code Bugs to Avoid
1. **Incrementing `m` on `arr[m] == 2`**: Incrementing `m` right after swapping `arr[m]` with `arr[r]` skips inspecting the newly arrived element, causing incorrect placement if `arr[r]` was `0` or `2`.
2. **Using `m < r` Loop Condition**: Skips evaluating the element at index `r` when `m == r`.
3. **Out-of-Bounds Indexing for Empty / 1-Element Inputs**: Setting `r = n - 1` when `n = 0` causes unsigned integer underflow if using unsigned types or indexing errors.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass scanning array of size $N$. Each step increments `m` or decrements `r`, guaranteeing at most $N$ operations.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space for pointers `l`, `m`, and `r`.
