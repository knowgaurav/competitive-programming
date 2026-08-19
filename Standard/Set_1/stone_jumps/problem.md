# Stone Jumps (Jump Game I)

## Problem Summary & Core Pattern
- **Problem**: Given an array `jump` of size $N$ where `jump[i]` represents the maximum jump length from position $i$, determine if you can reach the final index ($N-1$) starting from index `0`.
- **Core Pattern**: **Greedy Maximum Reach Tracking / Dynamic Programming**. Maintain the furthest reachable index (`max_reach`) as you iterate through the array. If at any index $i$ the current index exceeds `max_reach`, reaching the destination is impossible.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (EV Fleet Route Charging Reach)**: "An autonomous EV fleet travels along a highway with $N$ charging hubs. Hub $i$ provides battery charge sufficient to travel up to `jump[i]` miles forward. Determine if a vehicle starting at hub $0$ can complete the route and reach hub $N-1$."
- 🏢 **Meta (Feed Prefetching Reach Window)**: "Meta's Video Streaming engine pre-fetches feed clips. From video chunk $i$, network bandwidth allows pre-fetching up to `jump[i]` subsequent chunks. Verify whether a user starting at chunk $0$ can seamlessly stream through chunk $N-1$ without buffering stalls."
- 🔍 **Google (Network Message Hop Forwarding)**: "A distributed system forwards packets across $N$ relay nodes. Relay $i$ has signal strength to forward data up to `jump[i]` hops downstream. Validate if a packet injected at node $0$ can reach the final destination node $N-1$."
- 📦 **Amazon (Supply Chain Package Sorting Conveyor)**: "Packages travel across $N$ automated conveyor segments. Segment $i$ has a booster that can launch a package up to `jump[i]` segments ahead. Can a package placed on segment $0$ reach the terminal sorting dock at segment $N-1$?"

---

## Key Edge Cases to Speak Out Loud
- **Single Element (`N = 1`)**: Array `[0]` or `[5]`. Already at destination; returns `true` regardless of `jump[0]` value.
- **Zero at Starting Position (`[0, 2, 3]`, $N > 1$)**: Cannot make any forward move from index $0$; returns `false`.
- **Stuck in Zero Trap (`[3, 2, 1, 0, 4]`)**: All paths from indices $0 \dots 2$ terminate at index $3$ which has `jump[3] = 0`; returns `false`.
- **Large Jump at Start (`[10, 0, 0, 0]`)**: First jump bypasses all zero elements directly to destination; returns `true`.
- **Exact Jump Boundaries (`[2, 0, 0]`)**: Jump of size $2$ from index $0$ lands exactly at index $2$ ($N-1$); returns `true`.

---

## Follow-up Questions (Round 2)
1. **Minimum Jumps Required (Jump Game II)**: "What if you must return the *minimum number of jumps* needed to reach index $N-1$?"
   - *Answer*: Use Greedy Range-BFS (`curr_end`, `furthest`). Increment jump count whenever index $i$ hits `curr_end` and set `curr_end = furthest`. $\mathcal{O}(N)$ time, $\mathcal{O}(1)$ space.
2. **Backward & Forward Jumps (Jump Game III)**: "What if from index $i$ you can jump to $i + jump[i]$ OR $i - jump[i]$? Can you reach any index with value 0?"
   - *Answer*: Graph reachability using BFS / DFS with a `visited` array or bitset ($\mathcal{O}(N)$ time, $\mathcal{O}(N)$ space).
3. **Min Jumps with Teleportation (Jump Game IV)**: "What if you can also jump to any index $j$ where `nums[i] == nums[j]`?"
   - *Answer*: BFS with an adjacency list mapping values to indices. Clear processed value lists after visiting to maintain $\mathcal{O}(N)$ linear time.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why is the Greedy approach optimal over Dynamic Programming array or Recursion/Backtracking?**
  - *A*: Backtracking explores redundant paths ($\mathcal{O}(2^N)$ time). DP table stores max reach up to index $i$ ($\mathcal{O}(N)$ space). Since max reach monotonically increases, we only need a single running variable `max_reach` ($\mathcal{O}(1)$ space, $\mathcal{O}(N)$ time).
- **Q: What is the early exit condition during iteration?**
  - *A*: If at index $i$, `max_reach < i`, we can never reach index $i$ (or beyond), so we can immediately break and return `false`. Alternatively, if `max_reach >= N - 1`, we can return `true` early.
- **Q: How does the current solution handle space complexity?**
  - *A*: The code uses a `vector<int> dp(N)` allocation which takes $\mathcal{O}(N)$ space. Replacing the DP vector with a single scalar `int max_reach = 0` optimizes space to $\mathcal{O}(1)$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Greedy $\mathcal{O}(1)$ Space (Optimal)
```cpp
bool isReachGreedy(const vector<int>& jump) {
    int max_reach = 0;
    int n = jump.size();
    for (int i = 0; i < n; i++) {
        if (i > max_reach) return false;
        max_reach = max(max_reach, i + jump[i]);
        if (max_reach >= n - 1) return true;
    }
    return true;
}
```

### Approach 2: DP Array (State Tracking - Current Solution)
```cpp
bool isReachDP(vector<int> jump) {
    int N = jump.size();
    vector<int> dp(N, 0);
    dp[0] = jump[0];

    for (int i = 1; i < N; i++) {
        if (dp[i - 1] < i) return false; // Early break if index i unreachable
        dp[i] = max(dp[i - 1], i + jump[i]);
    }
    return dp[N - 1] >= N - 1;
}
```

### Approach 3: Backtracking (Naive Recursion)
```cpp
bool canReachFrom(int position, const vector<int>& jump) {
    if (position >= jump.size() - 1) return true;
    int max_jump = min((int)jump.size() - 1, position + jump[position]);
    for (int next = position + 1; next <= max_jump; next++) {
        if (canReachFrom(next, jump)) return true;
    }
    return false;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Read Passes | Best Use Case |
|---|---|---|---|---|
| **Greedy Single Variable** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 Pass | Preferred FAANG interview solution |
| **DP Array Tracking** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | 1 Pass | Explicit state table visualization |
| **Backtracking (Naive)** | $\mathcal{O}(2^N)$ | $\mathcal{O}(N)$ stack | Exponential | Brute force baseline |

---

## Pitfalls & Code Bugs to Avoid
1. **Unchecked Loop Bounds on Zero Traps**: Iterating past unreachable indices without checking if `dp[i-1] < i` or `max_reach < i`, which leads to computing valid jumps from unreachable indices.
2. **Off-by-One Destination Check**: Checking `dp[N-1] > N-1` instead of `dp[N-1] >= N-1` (index $N-1$ is zero-indexed final position).
3. **Unnecessary Vector Copying**: Passing `vector<int> jump` by value instead of `const vector<int>& jump`, causing unwanted $\mathcal{O}(N)$ memory copies on function calls.
4. **Integer Overflow on Large Jump Values**: If `i + jump[i]` exceeds `INT_MAX`, cast to `long long` when input constraints are large.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ single pass scan over array of size $N$. Performs $\mathcal{O}(1)$ work per element.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space when using greedy running maximum variable ($\mathcal{O}(N)$ auxiliary space when using full DP vector).
