# Nearly Sorted Array (Sort a K-Sorted Array)

## Problem Summary & Pattern
- **Problem**: Given an array of $N$ elements where every element is at most $K$ positions away from its sorted index, sort the array efficiently.
- **Core Pattern**: **Sliding Window Min-Heap / Priority Queue** ($O(N \log K)$ Time, $O(K)$ Auxiliary Space).

---

## FAANG & Uber Interviewer Phrasings
- 🚗 **Uber**: *Driver Rating Log Re-ordering* — Driver trip logs arrive slightly out of sequence due to variable cell coverage, with timestamps delayed by at most $K$ seconds. Re-order the log stream sequentially online.
- 🏢 **Meta**: *Feed Event Stream De-jittering* — Social feed events from distributed edge caches arrive out of chronological order with a maximum jitter bound of $K$. Sort the stream for display.
- 🔍 **Google**: *Out-of-Order Packet Buffer* — Sort a massive 100GB stream of network packets where packet reordering is bounded by at most $K$ sequence steps.
- 📦 **Amazon**: *Conveyor Belt Package Indexing* — Packages on a high-speed sorting belt are displaced by at most $K$ slots from their ideal sorted sequence.

---

## Critical Edge Cases (To State Out Loud in Interview)
- **$K = 0$**: Array is already strictly sorted $\implies$ Min-heap size stays 1, runs in $O(N)$ time.
- **$K \ge N$**: $K$ equals or exceeds array size $N$ $\implies$ degenerates to full Min-Heap sort ($O(N \log N)$ time).
- **Duplicate Values**: Array contains identical elements (e.g. `[2, 3, 2, 2, 1]`).
- **Single Element ($N = 1$)**: Boundary check.
- **Negative Numbers**: Verified that negation (`-arr[i]`) correctly handles negative integers.

---

## Follow-up Questions (Round 2 Escalations)
1. **In-Place Sorting ($O(1)$ Auxiliary Space)**: How can you sort a $K$-sorted array using zero extra space?
   - *Solution*: Insertion Sort runs in $O(N \cdot K)$ time and $O(1)$ space. For small constant $K$, Insertion Sort is linear $O(N)$ and strictly in-place.
2. **Cleaner Min-Heap Syntax**: How to avoid element negation (`-arr[i]`) in C++?
   - *Solution*: Use `priority_queue<int, vector<int>, greater<int>> minHeap;`.
3. **Streaming / Online Output**: How to adapt this for continuous online data streams?
   - *Solution*: Yield / return the top element as soon as `minHeap.size() > K`, processing elements lazily as they arrive.

---

## Common Cross-Questions & Probing Q&A

### Q: Why must the heap size be $K + 1$ instead of $K$?
- **Reasoning**: An element at index $i$ in the unsorted array can belong anywhere in the range $[i-K, i+K]$ in the sorted array. The element that belongs at index $0$ in the final sorted array must be located within the first $K+1$ elements (indices $0$ to $K$). Therefore, a window of size $K+1$ is guaranteed to contain the absolute minimum for the next sorted position.

### Q: Why is Min-Heap ($O(N \log K)$) preferred over Standard QuickSort ($O(N \log N)$)?
- When $K \ll N$ (e.g., $N = 10^7, K = 10$), $O(N \log K)$ performs only $\approx 3.3 \cdot 10^7$ operations versus $O(N \log N)$ requiring $\approx 2.3 \cdot 10^8$ operations, yielding a ~7x speedup and significantly lower cache overhead.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Min-Heap / Sliding Priority Queue (Implemented)
```cpp
void NearlySort(vector<int> &arr, int K) {
    priority_queue<int, vector<int>, greater<int>> minHeap;
    int index = 0;
    
    for (int i = 0; i < arr.size(); i++) {
        minHeap.push(arr[i]);
        if (minHeap.size() > K) {
            arr[index++] = minHeap.top();
            minHeap.pop();
        }
    }
    while (!minHeap.empty()) {
        arr[index++] = minHeap.top();
        minHeap.pop();
    }
}
```

### Approach 2: Insertion Sort (In-Place for small $K$)
```cpp
void NearlySortInsertion(vector<int> &arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | In-Place? | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Sliding Min-Heap** | $O(N \log K)$ | $O(K)$ | No | General $K$-sorted arrays ($K > 10$) |
| **Insertion Sort** | $O(N \cdot K)$ | $O(1)$ | Yes | Memory-constrained systems or very small $K \le 5$ |
| **Standard Sort (std::sort)** | $O(N \log N)$ | $O(\log N)$ | Yes | Simple baseline code, large unknown $K$ |

---

## Pitfalls & Code Bugs to Avoid
1. **Integer Overflow on Negation**: Using `-arr[i]` when `arr[i] = INT_MIN` can overflow 32-bit signed integers. Prefer `std::greater<int>`.
2. **Setting Window Size to $K$ instead of $K+1$**: Using `pq.size() > K` instead of `pq.size() > K+1` produces incorrect sorting when an element is displaced by exactly $K$ positions.
3. **Forgetting to Flush the Heap**: Failing to pop remaining $K+1$ elements after the primary loop completes.

---

## Time & Space Complexity
- **Time Complexity**: $O(N \log K)$
  - Pushing $N$ elements into heap of size $K+1$ takes $O(N \log K)$ total operations.
- **Auxiliary Space Complexity**: $O(K)$
  - Priority queue stores at most $K+1$ elements simultaneously.
