# Solve Intervals 1 (Minimum Intervals to Cover Target Range [0, L] / Video Stitching)

## Problem Summary & Core Pattern
- **Problem**: Given $N$ intervals $[s_i, e_i]$ and a target length $L$, find the **minimum number of intervals** needed to completely cover the continuous target segment $[0, L]$. If it is impossible to cover $[0, L]$ without gaps, return `-1`.
- **Core Pattern**: **Greedy Interval Extension / Jump Game II on Intervals**.
  - Sort intervals by start time $s_i$ ascending.
  - Maintain the covered prefix boundary $last\_reached$ (initially $0$) and the maximum reachable extension $curr\_reached$ (initially $0$).
  - While $last\_reached < L$:
    1. **Greedy Extension**: Scan all intervals with $s_i \le last\_reached$ and compute $curr\_reached = \max(curr\_reached, e_i)$.
    2. **Gap Detection**: If $curr\_reached == last\_reached$, no interval can bridge past the current boundary $\implies$ gap exists, return `-1`.
    3. **Commit Interval**: Set $last\_reached = curr\_reached$ and increment interval count $res++$.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Autonomous Fleet Telemetry Beacon Coverage)**: "Uber ATG autonomous vehicles navigate an express route from milestone $0$ to milestone $L$. Along the highway, $N$ roadside V2X telemetry beacons provide communication ranges $[s_i, e_i]$. Find the minimum number of beacons to activate to ensure continuous uninterrupted telemetry coverage from $0$ to $L$. If a communication dead zone exists, return -1."
- 🏢 **Meta (Continuous Video Feed Stitching from Raw Clips - LeetCode 1024)**: "Meta Reels video editor receives $N$ overlapping video recording clips with time intervals $[s_i, e_i]$. A creator wants to stitch together a continuous highlight reel spanning time $[0, L]$. Find the minimum number of clips required to construct the full reel without any dropped frames."
- 🔍 **Google (Fiber Optic Repeater Deployment on Trunk Route)**: "Google Cloud deploys optical signal repeaters along a transcontinental fiber trunk line of length $L$. Each repeater model covers a transmission interval $[s_i, e_i]$. Determine the minimum number of repeaters to install to power the entire connection without optical signal attenuation."
- 📦 **Amazon (Conveyor Sanitation Sprinkler Coverage - LeetCode 1326)**: "Amazon Fulfillment center operates a parcel sanitation tunnel from $0$ to $L$. There are $N$ disinfectant sprayers covering ranges $[s_i, e_i]$. Find the minimum number of sprayers to turn on to cover the entire line from $0$ to $L$."

---

## Key Edge Cases to Speak Out Loud
- **$L = 0$**: Target length is already 0; answer is 0.
- **Initial Gap ($s_i > 0$ for all $i$)**: No interval covers $0$; $curr\_reached$ remains $0 == last\_reached$, returns `-1`.
- **Intermediate Dead Zone / Disconnected Components**: An uncovered gap exists between two interval clusters ($curr\_reached == last\_reached < L$); must break and return `-1` to avoid an infinite loop.
- **Single Interval Covers Entire Range ($[0, \ge L]$)**: Algorithm executes the inner while-loop once, advances $last\_reached \ge L$, and returns `1`.
- **Intervals Extending Far Past $L$**: Intervals with $e_i > L$ are valid and simply clamp the remaining iterations.
- **Touching Boundaries ($[0, 3]$ and $[3, 7]$)**: Allowed because coverage is continuous ($s_{next} \le last\_reached$).

---

## Follow-up Questions (Round 2)
1. **Can we achieve $\mathcal{O}(N + L)$ linear time without sorting when $L$ is bounded (Jump Game II reduction - LeetCode 1326)?**
   - *Answer*: Yes. Create an array `max_reach` of size $L + 1$ where `max_reach[x]` stores the furthest endpoint among all intervals starting at $\le x$. Then execute standard Jump Game II in $\mathcal{O}(L)$ time and $\mathcal{O}(L)$ space.
2. **What if each interval has an activation COST $C_i$ and we want to MINIMIZE total cost (Minimum Cost Interval Cover)?**
   - *Answer*: Greedy fails with arbitrary costs. Use **Dynamic Programming + Segment Tree**: let $DP[x]$ be the minimum cost to cover $[0, x]$. For interval $[s_i, e_i]$ with cost $C_i$, $DP[e_i] = \min_{s_i \le j \le e_i}(DP[j]) + C_i$. Segment Tree range-minimum query computes this in $\mathcal{O}(N \log L)$ time.
3. **How do you return the ACTUAL selected intervals $[s_i, e_i]$?**
   - *Answer*: During the inner while loop, record `best_idx = i` that yields the maximum $e_i$. Store `intervals[best_idx]` in a `vector<pair<int, int>> chosen` when committing.
4. **What if the target interval is $[A, B]$ instead of $[0, L]$?**
   - *Answer*: Initialize $last\_reached = A$, and terminate when $last\_reached \ge B$.

---

## Common Interviewer Cross-Questions (Q&A)

- **Q: Why does the Greedy Choice Property guarantee the minimum number of intervals?**
  - *A*: At any point with coverage up to $last\_reached$, to avoid a gap, the next chosen interval must start at some $s_i \le last\_reached$. Among all valid candidates, picking the interval that extends furthest to the right ($e_i$ maximum) strictly covers everything that smaller intervals would cover, plus additional ground. It can never be worse to choose the interval with the maximal forward reach.
- **Q: Why is the gap check `curr_reached == last_reached` critical?**
  - *A*: If no interval can start $\le last\_reached$ to advance coverage, $last\_reached$ cannot increase. Without this check, the while loop `while (last_reached < L)` will loop infinitely.
- **Q: What is the time complexity of the two nested while loops?**
  - *A*: **$\mathcal{O}(N)$ total for the scan**. The index variable `i` starts at $0$ and only increments forward, never resetting. Each interval is visited at most once across the entire outer while loop. Total time is dominated by the sorting step: $\mathcal{O}(N \log N)$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Greedy Interval Extension ($\mathcal{O}(N \log N)$ Time, $\mathcal{O}(1)$ Space - Optimal FAANG Standard)
```cpp
int minIntervalsToCover(vector<pair<int, int>>& intervals, int L) {
    sort(intervals.begin(), intervals.end());
    int n = intervals.size();
    int count = 0, last_reached = 0, curr_reached = 0, i = 0;

    while (last_reached < L) {
        while (i < n && intervals[i].first <= last_reached) {
            curr_reached = max(curr_reached, intervals[i].second);
            i++;
        }
        if (curr_reached == last_reached) return -1; // Dead zone gap
        last_reached = curr_reached;
        count++;
    }
    return count;
}
```

### Approach 2: Jump Game II Array Reduction ($\mathcal{O}(N + L)$ Time, $\mathcal{O}(L)$ Space - Linear for small $L$)
```cpp
int minIntervalsJumpGame(const vector<pair<int, int>>& intervals, int L) {
    vector<int> max_reach(L + 1, 0);
    for (auto& [s, e] : intervals) {
        if (s <= L) {
            int start_clamped = max(0, s);
            max_reach[start_clamped] = max(max_reach[start_clamped], e);
        }
    }

    int jumps = 0, curr_end = 0, next_end = 0;
    for (int i = 0; i < L; i++) {
        next_end = max(next_end, max_reach[i]);
        if (i == curr_end) {
            if (next_end <= i) return -1; // Cannot jump forward
            curr_end = next_end;
            jumps++;
            if (curr_end >= L) break;
        }
    }
    return curr_end >= L ? jumps : -1;
}
```

### Approach 3: Dynamic Programming ($\mathcal{O}(N \cdot L)$ Time, $\mathcal{O}(L)$ Space)
```cpp
int minIntervalsDP(vector<pair<int, int>>& intervals, int L) {
    vector<int> dp(L + 1, 1e9);
    dp[0] = 0;

    for (int i = 1; i <= L; i++) {
        for (auto& [s, e] : intervals) {
            if (s <= i && i <= e) {
                dp[i] = min(dp[i], dp[max(0, s)] + 1);
            }
        }
    }
    return dp[L] >= 1e9 ? -1 : dp[L];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Handles Large $L$ ($10^9$)? | Code Simplicity | Best Use Case |
|---|---|---|---|---|---|
| **Greedy Interval Extension** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(1)$ | ✅ **Yes** | High | **FAANG Standard Interview Solution** |
| **Jump Game II Reduction** | $\mathcal{O}(N + L)$ | $\mathcal{O}(L)$ | ❌ No ($L \le 10^5$) | High | When $L$ is small and $N$ is large |
| **Dynamic Programming** | $\mathcal{O}(N \cdot L)$ | $\mathcal{O}(L)$ | ❌ No | Medium | Base for weighted min-cost interval cover |

---

## Pitfalls & Code Bugs to Avoid
1. **Missing Gap Guard (`curr_reached == last_reached`)**:
   - If an uncovered gap exists, $last\_reached$ never updates, causing an infinite while loop. Always check and return `-1`.
2. **Incorrect Strict Inequality (`intervals[i].first < last_reached`)**:
   - Using `<` instead of `<=` breaks adjacent interval chaining like $[0, 3]$ and $[3, 5]$.
3. **Modifying `i` Inside Both Loops Improperly**:
   - `i` must advance only in the inner loop and persist across outer iterations without resetting.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N \log N)$ total. Sorting $N$ intervals takes $\mathcal{O}(N \log N)$. The greedy linear scan visits each interval at most once in $\mathcal{O}(N)$ time.
- **Space Complexity**: $\mathcal{O}(1)$ Auxiliary Space (ignoring in-place sorting stack space).
