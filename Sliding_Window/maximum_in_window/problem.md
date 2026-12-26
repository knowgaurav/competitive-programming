# Sliding Window Maximum (Maximum in Sliding Window of Size K)

## Problem Summary & Core Pattern
- **Problem**: Given an array of integers `nums` of length $N$ and a sliding window of size $K$ moving from the very left to the very right of the array, return the maximum element present in each sliding window position. There are $N - K + 1$ windows in total.
- **Core Pattern**: **Monotonic Decreasing Deque (Double-Ended Queue)**.
  - Maintain a deque of **array indices** such that their corresponding values are in **strictly decreasing order** from front to back: `nums[dq[0]] > nums[dq[1]] > ... > nums[dq.back()]`.
  - For each element `nums[end]`:
    1. **Maintain Invariant (Back Eviction)**: Pop from back while `!dq.empty() && nums[dq.back()] <= nums[end]`.
    2. **Insert**: Push `end` to the back of the deque.
    3. **Window Boundary Eviction (Front Expiration)**: Pop from front while `!dq.empty() && dq.front() <= end - K`.
    4. **Capture Answer**: When `end >= K - 1`, the window maximum is always at `nums[dq.front()]`.

---

## Deque Emptying Invariant: `<` vs `<=` Deep Dive

> [!IMPORTANT]
> **Core Difference**:
> - `<` maintains a **non-increasing** deque (allows duplicate equal values to remain: e.g. `[5, 5, 3]`).
> - `<=` maintains a **strictly decreasing** deque (discards older duplicate equal values: e.g. `[5, 3]`).

```
Array: [3, 1, 3] with K = 2
Incoming element: 3 at index 2

With '<':   dq has [0 (val 3)], pops nothing -> dq becomes [0 (val 3), 2 (val 3)]
With '<=':  dq has [0 (val 3)], pops index 0 -> dq becomes [2 (val 3)]
```

### When to use `<=` (Recommended & Standard for Index Deque)
- **Why `<=` is optimal**: If `nums[dq.back()] == nums[end]`, the newer element at index `end` has the exact same value but **expires later** than the older element at `dq.back()`. The older element is strictly dominated in every remaining window it could ever participate in.
- **Benefits**:
  1. Keeps deque size minimal (strictly $\le K$).
  2. Avoids storing redundant duplicate indices.
  3. Guarantees strictly decreasing values from front to back.
- **Requirement**: Must use **index-based eviction** (`dq.front() <= end - K`).

### When to use `<`
- **When it is needed**:
  1. If you are storing **raw values** instead of indices and using a naive 1-to-1 front pop check `if (dq.front() == nums[end - K]) dq.pop_front()`. (If you used `<=`, the older copy was already popped from the back, and the front check would mistakenly pop the newer copy!).
  2. When tracking **multiplicities / frequencies** where equal values represent distinct entities that cannot replace one another.
  3. In problems like **Sliding Window Median** or custom rank trackers where every duplicate counts toward order statistics.

### Summary Comparison Table
| Condition | Deque Order | Duplicates Allowed? | Deque Size | Safe with Value Eviction? | Safe with Index Eviction? | Recommended? |
|---|---|---|---|---|---|---|
| `nums[dq.back()] <= nums[end]` | **Strictly Decreasing** | No (Older duplicates evicted) | Minimal | ❌ **Bug Hazard** | ✅ **Yes** | **Yes (Best Practice)** |
| `nums[dq.back()] < nums[end]` | **Non-Increasing** | Yes (Keeps all duplicate values) | Larger | ✅ Safe | ✅ **Yes** | Use only when duplicate instances matter |

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Real-time Surge Multiplier Tracking)**: "Uber Marketplace processes fare multipliers submitted across 1-second intervals. To calculate the dynamic surge pricing shown to riders, compute the maximum surge multiplier recorded in any moving 15-minute window ($K = 900$ seconds) across a 24-hour stream."
- 🏢 **Meta (Live Stream Peak Viewer Spike Detection)**: "Meta Live tracks concurrent active viewer counts sampled every millisecond. The infrastructure team needs to detect peak traffic spikes in every rolling 60-second window to trigger auto-scaling on video distribution edge servers."
- 🔍 **Google (Sliding Buffer Max CPU Telemetry)**: "Google Cloud monitoring receives a continuous telemetry stream of CPU utilization percentages. Calculate the rolling peak utilization across a sliding batch of $K$ metrics to flag micro-burst outages without buffering entire telemetry histories."
- 📦 **Amazon (Conveyor Belt High-Priority Weight Check)**: "Amazon Fulfillment robotic sorting stations process parcels moving on a continuous conveyor belt. For every segment of $K$ adjacent parcels under the optical scanner, determine the heaviest item to route to heavy-duty automated diverter arms."

---

## Key Edge Cases to Speak Out Loud
- **$K = 1$**: Every window contains only 1 element, output is simply identical to the input array `nums`.
- **$K = N$**: Exactly one window covering the entire array, output is a single value `max_element(nums)`.
- **Monotonically Decreasing Array (`[5, 4, 3, 2, 1]`)**: Deque grows to maximum length $K$. Each element is popped from the front exactly when its window expires.
- **Monotonically Increasing Array (`[1, 2, 3, 4, 5]`)**: Every new element is greater than all previous elements. The deque always pops everything from the back and maintains only 1 element (the latest index).
- **All Elements Equal (`[7, 7, 7, 7]`)**: Handled smoothly; with `<=`, deque holds at most 1 index at any moment.
- **Negative and Zero Values (`[-4, -2, -7, 0, -1]`)**: Deque stores indices, so numerical sign never affects index comparison or logic.

---

## Follow-up Questions (Round 2)
1. **How do you handle an infinite streaming API where $N$ is unknown and items arrive with timestamps?**
   - *Answer*: Store `pair<timestamp, value>` in the monotonic deque. When a new sample arrives at timestamp $T$, pop older samples from the front whose timestamps are $< T - \text{WindowDuration}$.
2. **Can you return both the Sliding Window Minimum AND Maximum simultaneously?**
   - *Answer*: Maintain two monotonic deques in parallel: one strictly decreasing (for maximum) and one strictly increasing (for minimum). Both run in $\mathcal{O}(1)$ amortized time.
3. **What if the window size $K$ changes dynamically per query?**
   - *Answer*: Use a **Segment Tree** or **Sparse Table** (RMQ) over the static array to answer range maximum queries in $\mathcal{O}(\log N)$ or $\mathcal{O}(1)$ time per query.
4. **How do you extend this to a 2D Matrix of size $R \times C$ with a $K \times K$ subgrid window?**
   - *Answer*: First run 1D sliding window maximum on each row of length $C$ in $\mathcal{O}(R \cdot C)$. Then run 1D sliding window maximum along the columns of the intermediate matrix in $\mathcal{O}(R \cdot C)$. Total time is $\mathcal{O}(R \cdot C)$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why is the Monotonic Deque $\mathcal{O}(N)$ overall despite having a while-loop inside a for-loop?**
  - *A*: **Amortized Analysis (Aggregate Method)**. Each index from $0$ to $N - 1$ is pushed into the deque exactly **once** (`push_back`), and can be popped from the deque at most **once** (either via `pop_back` or `pop_front`). Total push operations $= N$, total pop operations $\le N$. Total operations $\le 2N$, which is strictly $\mathcal{O}(N)$.
- **Q: Why is storing indices superior to storing element values in the deque?**
  - *A*: Storing indices encodes two pieces of information: the value (`nums[i]`) and the age/position (`i`). This enables unambiguous $\mathcal{O}(1)$ window boundary eviction (`dq.front() <= end - K`) without needing auxiliary frequency maps or risking duplicate-value collision bugs.
- **Q: How does the Two-Pass Block Partitioning (Prefix/Suffix Max) approach work without a deque?**
  - *A*: Divide the array into fixed blocks of size $K$. Precompute prefix maximums within each block from left to right, and suffix maximums from right to left. Any window $[i, i + K - 1]$ spans at most two adjacent blocks; the window max is simply $\max(\text{suffix}[i], \text{prefix}[i + K - 1])$ in $\mathcal{O}(1)$ time with zero dynamic memory overhead.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Monotonic Deque ($\mathcal{O}(N)$ Time, $\mathcal{O}(K)$ Space - Optimal & Standard)
```cpp
vector<int> maxSlidingWindowDeque(const vector<int>& nums, int k) {
    int n = nums.size();
    deque<int> dq;
    vector<int> result;
    result.reserve(n - k + 1);

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && nums[dq.back()] <= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);

        while (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }

        if (i >= k - 1) {
            result.push_back(nums[dq.front()]);
        }
    }
    return result;
}
```

### Approach 2: Block Partitioning / Prefix-Suffix Arrays ($\mathcal{O}(N)$ Time, $\mathcal{O}(N)$ Space - Zero Queue Overhead)
```cpp
vector<int> maxSlidingWindowBlocks(const vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> prefix_max(n), suffix_max(n);

    for (int i = 0; i < n; i++) {
        prefix_max[i] = (i % k == 0) ? nums[i] : max(prefix_max[i - 1], nums[i]);
    }
    suffix_max[n - 1] = nums[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        suffix_max[i] = ((i + 1) % k == 0) ? nums[i] : max(suffix_max[i + 1], nums[i]);
    }

    vector<int> result(n - k + 1);
    for (int i = 0; i <= n - k; i++) {
        result[i] = max(suffix_max[i], prefix_max[i + k - 1]);
    }
    return result;
}
```

### Approach 3: Max Heap with Lazy Deletion ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Intuitive Fallback)
```cpp
vector<int> maxSlidingWindowHeap(const vector<int>& nums, int k) {
    int n = nums.size();
    priority_queue<pair<int, int>> max_heap; // {value, index}
    vector<int> result;

    for (int i = 0; i < n; i++) {
        max_heap.push({nums[i], i});
        while (!max_heap.empty() && max_heap.top().second <= i - k) {
            max_heap.pop();
        }
        if (i >= k - 1) {
            result.push_back(max_heap.top().first);
        }
    }
    return result;
}
```

### Approach 4: Self-Balancing BST / Multiset ($\mathcal{O}(N \log K)$ Time, $\mathcal{O}(K)$ Space)
```cpp
vector<int> maxSlidingWindowMultiset(const vector<int>& nums, int k) {
    int n = nums.size();
    multiset<int> window;
    vector<int> result;

    for (int i = 0; i < n; i++) {
        window.insert(nums[i]);
        if (i >= k) {
            window.erase(window.find(nums[i - k])); // erase single instance
        }
        if (i >= k - 1) {
            result.push_back(*window.rbegin());
        }
    }
    return result;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Online / Streaming? | Cache Locality | Best Use Case |
|---|---|---|---|---|---|
| **Monotonic Deque** | $\mathcal{O}(N)$ amortized | $\mathcal{O}(K)$ | ✅ Yes (Immediate per element) | High (Small contiguous deque) | **FAANG Gold Standard** |
| **Prefix-Suffix Blocks** | $\mathcal{O}(N)$ deterministic | $\mathcal{O}(N)$ | ❌ No (Requires full batch) | Very High (Sequential vector reads) | Fixed batch arrays, SIMD optimization |
| **Max Heap (Lazy)** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ✅ Yes | Medium (Heap pointer hops) | When interviewer asks for simple heap first |
| **`std::multiset`** | $\mathcal{O}(N \log K)$ | $\mathcal{O}(K)$ | ✅ Yes | Low (Red-Black tree node pointers) | Rapid prototyping during timed rounds |
| **Brute Force** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(1)$ | ✅ Yes | High | Small $K \le 3$ or tiny $N$ |

---

## Pitfalls & Code Bugs to Avoid
1. **Value-Based Front Eviction with `<=` Deque Bug**:
   - Checking `if (nums[dq.front()] == nums[end - K]) dq.pop_front()` while using `<=` back pop is a fatal bug. Duplicate values cause newer indices to be prematurely discarded from the front.
   - **Fix**: Always evict by index: `if (dq.front() <= end - K) dq.pop_front()`.
2. **Off-by-One Window Expiration Boundary**:
   - The current window ending at `end` spans indices `[end - K + 1, end]`. Any index $\le end - K$ is outside the window.
   - Using `< end - K` leaves expired elements in the window; using `<= end - K + 1` evicts active elements prematurely.
3. **Recording Results Before Window is Full**:
   - Do not output or append `nums[dq.front()]` until `end >= K - 1`. The first $K - 1$ steps are warm-up insertions.
4. **Popping from an Empty Deque**:
   - Always check `!dq.empty()` before invoking `dq.front()`, `dq.back()`, `dq.pop_front()`, or `dq.pop_back()`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ total. Every index is pushed to the deque once and popped at most once. All deque queries (`front()`, `back()`, `pop_front()`, `pop_back()`, `push_back()`) execute in $\mathcal{O}(1)$ time.
- **Space Complexity**: $\mathcal{O}(K)$ Auxiliary Space. The deque never contains more than $K$ indices at any given moment.
