# Solve Intervals 2 (Guaranteed Fault-Tolerant Interval Coverage / Sweep-Line Minimum Overlap)

## Problem Summary & Core Pattern
- **Problem**: Given $N$ intervals $[l_i, r_i]$ covering a target timeline/domain, find the **minimum number of intervals $K$** such that **ANY arbitrary subset of $K$ chosen intervals is guaranteed to cover the entire line** without leaving any uncovered gap (dead zone).
- **Core Pattern**: **Sweep-Line Algorithm + Pigeonhole Principle**.
  1. **Bottleneck Coverage ($C_{min}$)**: Use a sweep-line algorithm to find the minimum number of overlapping intervals covering any elementary segment across the entire range:
     $$C_{min} = \min_{x} C(x)$$
  2. **Pigeonhole Principle**: An adversary trying to create a gap must pick a point $x$ and remove all $C(x)$ intervals covering $x$. The easiest point to uncover is the bottleneck point where only $C_{min}$ intervals overlap.
     - Omitting $\le C_{min} - 1$ intervals cannot create a gap anywhere because every point retains at least $C(x) - (C_{min} - 1) \ge 1$ interval.
     - Therefore, the maximum number of intervals we can drop without risking a gap is $C_{min} - 1$.
     - To guarantee coverage under any selection, we must keep:
       $$K = N - (C_{min} - 1) = N - C_{min} + 1$$

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Autonomous Corridor Telemetry & Sensor Redundancy)**: "Uber ATG operates an autonomous vehicle test corridor from $0$ to $L$. There are $N$ roadside LiDAR/V2X relay towers covering intervals $[l_i, r_i]$. Due to potential power surges, up to $M$ towers might simultaneously fail. What is the minimum number of towers $K$ that must remain operational such that ANY combination of $K$ active towers guarantees 100% continuous route coverage with zero blind spots?"
- 🏢 **Meta (Fault-Tolerant Live Stream CDN Edge Slices)**: "Meta Live streams a global broadcast over time $[0, L]$. $N$ edge cache servers buffer overlapping time segments $[l_i, r_i]$. To ensure uninterrupted video playback for all viewers even if several edge servers crash simultaneously, find the minimum subset size $K$ such that ANY $K$ surviving cache nodes completely cover the full timeline."
- 🔍 **Google (Fiber Optic Repeater Fault Tolerance)**: "Google Cloud deploys $N$ optical repeaters along a transcontinental fiber trunk line covering intervals $[l_i, r_i]$. Find the minimum number of repeaters $K$ such that any arbitrary choice of $K$ repeaters prevents optical signal dropouts across the entire backbone."
- 📦 **Amazon (Airspace Radar Mesh Surveillance)**: "Amazon Prime Air monitors drone delivery airspace from $0$ to $L$ with $N$ radar beacons covering intervals $[l_i, r_i]$. Determine the minimum number of active radars $K$ such that any random subset of $K$ units guarantees no unmonitored gaps in the flight corridor."

---

## Key Edge Cases to Speak Out Loud
- **$N$ Identical Intervals ($[0, L]$)**: $C_{min} = N \implies K = N - N + 1 = 1$. Any single interval covers the entire target line.
- **Bottleneck Coverage $C_{min} = 1$**: At least one segment is covered by only $1$ interval $\implies K = N - 1 + 1 = N$. You must pick all $N$ intervals because removing that single interval creates an instant gap.
- **Disconnected Components / Initial Gap ($C_{min} = 0$)**: An uncovered segment already exists in the original union $\implies K = N + 1$ (impossible to cover).
- **Adjacent / Touching Boundaries ($[1, 4]$ and $[4, 7]$)**: When endpoints meet at $x=4$, processing event deltas properly ensures boundary handover does not falsely register as an uncovered gap.
- **Multiple Starts/Ends at Same Coordinate**: Handled cleanly by evaluating `minimum_coverage` only at boundaries between distinct coordinates (`intervals[i].first != intervals[i+1].first`).

---

## Follow-up Questions (Round 2)
1. **How would you return the EXACT bottleneck intervals/coordinates that limit fault tolerance?**
   - *Answer*: During the sweep line, record the segment $(intervals[i].first, intervals[i+1].first)$ whenever $current\_coverage == C_{min}$. The intervals active during this segment form the minimal critical cut set.
2. **What if intervals are updated dynamically (online additions/deletions)?**
   - *Answer*: Use a **Segment Tree with Lazy Propagation** over coordinate-compressed endpoints. Range add $+1$ on insert, $-1$ on delete, and query the global tree root minimum in $\mathcal{O}(\log N)$ per update.
3. **What if each interval has a failure probability $p_i$ and we want to compute the probability of a continuous blackout?**
   - *Answer*: Sweep line decomposes the line into disjoint elementary segments. For each segment $S_j$ covered by interval set $I(S_j)$, blackout probability is $\prod_{k \in I(S_j)} p_k$. Use inclusion-exclusion or DNF reliability bounds across adjacent segments.
4. **How does this differ from Minimum Interval Cover (Solve Intervals 1)?**
   - *Answer*: Solve Intervals 1 asks for the **best-case** minimum subset of intervals to cover $[0, L]$ (Greedy Jump Game in $\mathcal{O}(N \log N)$). Solve Intervals 2 asks for the **worst-case / adversarial** subset size $K$ such that *every* subset of size $K$ covers the line (Pigeonhole + Sweep Line in $\mathcal{O}(N \log N)$).

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does $K = N - C_{min} + 1$ guarantee that ANY subset of size $K$ covers the line?**
  - *A*: If we select any subset of size $K$, we omit exactly $N - K = N - (N - C_{min} + 1) = C_{min} - 1$ intervals. At any point $x$ on the line, the number of intervals covering $x$ is $C(x) \ge C_{min}$. Even if all $C_{min} - 1$ omitted intervals covered $x$, at least $C(x) - (C_{min} - 1) \ge 1$ selected interval will still cover $x$. Thus, no point can become uncovered.
- **Q: Why do we only update `minimum_coverage` when `intervals[i].first != intervals[i+1].first`?**
  - *A*: Between two distinct consecutive event coordinates $x_i$ and $x_{i+1}$, no interval starts or ends. The coverage remains strictly constant across the entire open interval $(x_i, x_{i+1})$. Updating only at distinct coordinate transitions avoids checking intermediate transient states when multiple intervals share the same endpoint.
- **Q: What is the significance of sorting `pair<int, int>` with $+1$ and $-1$?**
  - *A*: In C++, pairs sort by first element (coordinate), then second (delta). Since $-1 < +1$, end events at coordinate $x$ are processed before start events at coordinate $x$. For open intervals, this correctly reflects that at coordinate $x$, the ending interval has departed.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Sweep-Line with Event Sorting ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Optimal FAANG Standard)
```cpp
int solveIntervals2(int N, vector<pair<int, int>>& raw_intervals) {
    vector<pair<int, int>> events;
    events.reserve(2 * N);
    for (auto& [l, r] : raw_intervals) {
        events.push_back({l, +1});
        events.push_back({r, -1});
    }
    sort(events.begin(), events.end());

    int min_cov = N + 1;
    int curr_cov = 0;

    for (int i = 0; i < 2 * N - 1; i++) {
        curr_cov += events[i].second;
        if (events[i].first != events[i + 1].first) {
            min_cov = min(min_cov, curr_cov);
        }
    }
    return N - min_cov + 1;
}
```

### Approach 2: Difference Array with Coordinate Compression ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space)
```cpp
int solveIntervals2CoordComp(int N, vector<pair<int, int>>& raw_intervals) {
    vector<int> coords;
    for (auto& [l, r] : raw_intervals) {
        coords.push_back(l);
        coords.push_back(r);
    }
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    int m = coords.size();
    vector<int> diff(m + 1, 0);

    for (auto& [l, r] : raw_intervals) {
        int l_idx = lower_bound(coords.begin(), coords.end(), l) - coords.begin();
        int r_idx = lower_bound(coords.begin(), coords.end(), r) - coords.begin();
        diff[l_idx] += 1;
        diff[r_idx] -= 1;
    }

    int min_cov = N + 1, curr = 0;
    for (int i = 0; i < m - 1; i++) {
        curr += diff[i];
        min_cov = min(min_cov, curr);
    }
    return N - min_cov + 1;
}
```

### Approach 3: Segment Tree with Lazy Propagation ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(N)$ Space - Best for Dynamic Stream)
```cpp
// Supports range updates [+1, -1] and global range minimum queries in O(log N)
// Ideal when intervals are inserted/deleted dynamically in real-time.
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Dynamic Updates? | Code Complexity | Best Use Case |
|---|---|---|---|---|---|
| **Sweep-Line Event Sort** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ❌ Static only | Low (Cleanest) | **FAANG Standard Interview Solution** |
| **Difference Array + Compression** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ❌ Static only | Medium | Segment-indexed operations |
| **Lazy Segment Tree** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(N)$ | ✅ **Yes ($\mathcal{O}(\log N)$/query)** | High | Real-time dynamic telemetry feeds |

---

## Pitfalls & Code Bugs to Avoid
1. **Updating `min_cov` at Every Event**:
   - Multiple events often share the exact same coordinate. Evaluating `min_cov` before all simultaneous delta updates are applied results in incorrect transient coverage counts. Always guard with `events[i].first != events[i+1].first`.
2. **Confusing Best-Case Coverage with Worst-Case Fault Tolerance**:
   - Best-case coverage is greedy ($K \le N$). Guaranteed fault-tolerant coverage requires Pigeonhole analysis based on the minimum bottleneck coverage $C_{min}$.
3. **Off-by-One in the Pigeonhole Formula**:
   - Dropping $C_{min}$ intervals can uncover a point; dropping $C_{min} - 1$ intervals is safe. Thus, safe subset size is $K = N - (C_{min} - 1) = N - C_{min} + 1$.
4. **Boundary Condition on the Last Event**:
   - The loop runs up to `2*N - 2` (`i < 2*N - 1`), stopping before the final event coordinate because no intervals exist beyond the maximum endpoint.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log N)$
  - Generating $2N$ events: $\mathcal{O}(N)$.
  - Sorting $2N$ events: $\mathcal{O}(N \log N)$.
  - Single linear sweep pass: $\mathcal{O}(N)$.
- **Space Complexity**: $\mathcal{O}(N)$ Auxiliary Space for the events vector.
