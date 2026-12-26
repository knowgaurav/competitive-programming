# Finish in Time (Interval Scheduling / Activity Selection)

## Problem Summary & Pattern
- **Problem**: Given $N$ tasks/activities with specified start and end times, select the maximum number of non-overlapping tasks that can be completed by a single processor/resource.
- **Core Pattern**: **Greedy Choice Strategy** (Earliest End Time / Deadline First Sorting).

---

## FAANG & Uber Interviewer Phrasings
- 🚗 **Uber**: *Driver Trip Dispatch Optimization* — A driver wants to maximize the total number of non-overlapping trip requests completed during a shift given fixed pick-up and drop-off time windows `[start_time, end_time]`.
- 🏢 **Meta**: *Single-Threaded Task Batching* — Select the maximum count of non-overlapping background maintenance jobs to run sequentially on a single compute node without thread contention.
- 🔍 **Google**: *Satellite Ground Station Tracking* — An antenna can track only one satellite at a time. Given satellite visibility windows `[start, end]`, maximize the total number of satellite passes recorded.
- 📦 **Amazon**: *Fulfillment Loading Dock Reservation* — Maximize the total count of truck delivery slots scheduled at a single warehouse dock door without scheduling collisions.

---

## Critical Edge Cases (To State Out Loud in Interview)
- **Strict vs. Non-Strict Overlap**: Clarify whether task $B$ starting at time $T$ can begin immediately when task $A$ finishes at time $T$ (`start >= end` vs `start > end`). The code uses strict inequality `start > prev_end`.
- **Identical Intervals**: Multiple tasks having exact same start and finish times `[2, 5]` and `[2, 5]`.
- **Zero-Length Tasks**: Tasks with `start == end` (instantaneous events).
- **Unsorted Input**: Input intervals given in random or reverse order.
- **Single Task / Empty Input**: $N = 1$ or $N = 0$.

---

## Follow-up Questions (Round 2 Escalations)
1. **Weighted Interval Scheduling**: What if each task has an associated profit/weight $W_i$ and we want to maximize total profit rather than task count?
   - *Solution*: Sort by end time, use Dynamic Programming with Binary Search (`std::lower_bound`) to find the last non-overlapping task in $O(N \log N)$ time.
2. **Minimum Resources / Meeting Rooms**: What if we must determine the minimum number of processors/rooms required to execute *all* tasks?
   - *Solution*: Min-Heap or Sweep-Line algorithm counting overlapping active intervals in $O(N \log N)$ time.
3. **Dynamic / Stream Processing**: How do you handle continuous incoming task requests in real time?
   - *Solution*: Maintain a Dynamic Interval Tree or Segment Tree to support point queries and range updates.

---

## Common Cross-Questions & Probing Q&A

### Q: Why sort by End Time instead of Start Time or Duration?
- **Sorting by Start Time Fails**: Counterexample `[1, 10]`, `[2, 3]`, `[4, 5]`. Pick `[1, 10]` first $\to$ total 1 task vs optimal 2 tasks (`[2, 3]`, `[4, 5]`).
- **Sorting by Shortest Duration Fails**: Counterexample `[1, 5]`, `[4, 6]`, `[5, 10]`. Shortest interval `[4, 6]` blocks both `[1, 5]` and `[5, 10]` $\to$ total 1 task vs optimal 2.
- **Earliest End Time Rule**: Picking the task that finishes earliest leaves maximum available time for future tasks.

### Q: What is the formal proof of correctness for the Greedy Choice?
- **Exchange Argument**: Let $G = \{g_1, g_2, \dots, g_k\}$ be the greedy solution and $O = \{o_1, o_2, \dots, o_m\}$ be an optimal solution. Since $g_1$ finishes $\le o_1$, replacing $o_1$ with $g_1$ in $O$ yields another valid non-overlapping set of equal size. By induction, $|G| = |O|$, proving Greedy is optimal.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Greedy (Sort by End Time) — Optimal
```cpp
sort(times.begin(), times.end(), [](auto &a, auto &b) { return a.second < b.second; });
int res = 1, prev_end = times[0].second;
for (int i = 1; i < N; i++) {
    if (times[i].first > prev_end) {
        res++;
        prev_end = times[i].second;
    }
}
```

### Approach 2: Dynamic Programming (LNDS - Longest Non-overlapping Subsequence)
```cpp
sort(times.begin(), times.end()); // Sort by start time
vector<int> dp(N, 1);
for (int i = 1; i < N; i++) {
    for (int j = 0; j < i; j++) {
        if (times[j].second < times[i].first) {
            dp[i] = max(dp[i], dp[j] + 1);
        }
    }
}
int ans = *max_element(dp.begin(), dp.end());
```

### Trade-off Matrix

| Approach | Time Complexity | Space Complexity | Stack / Recursion Risk | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Greedy (End-Time Sort)** | $O(N \log N)$ | $O(1)$ aux / $O(N)$ sort | None | Standard production & high scale $N \le 10^6$ |
| **Dynamic Programming** | $O(N^2)$ | $O(N)$ | None | Can handle additional DP state constraints |
| **Recursive Backtracking** | $O(2^N)$ | $O(N)$ | Call stack overflow for $N > 30$ | Small $N \le 20$ or exhaustive generation |

---

## Pitfalls & Code Bugs to Avoid
1. **Sorting by `.first` (Start Time) Instead of `.second` (End Time)**: Common rookie mistake leading to suboptimal selection.
2. **Incorrect Boundary Condition**: Confusing strictly greater `times[i].first > prev_end` with non-strict `times[i].first >= prev_end`.
3. **Updating `prev_end` Unconditionally**: Updating `prev_end = times[i].second` even when the interval was skipped due to overlap.
4. **Integer Overflow**: Potential overflow if interval bounds exceed standard 32-bit `int` (solved using `long long`).

---

## Time & Space Complexity
- **Time Complexity**: $O(N \log N)$
  - Sorting $N$ intervals takes $O(N \log N)$ time.
  - Linear scan takes $O(N)$ time.
- **Auxiliary Space Complexity**: $O(1)$ auxiliary space (excluding $O(N)$ required for vector storage / sort stack space).
