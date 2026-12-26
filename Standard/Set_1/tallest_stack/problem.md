# Tallest Stack (3D Box Stacking / Max Height DAG DP)

## Problem Summary & Core Pattern
- **Problem**: Given $N$ 3D box types with dimensions $(a, b, c)$, find the maximum possible height of a stack of boxes. You can rotate any box so that any of its sides acts as the base. A box can be placed on top of another box **only if** both its base width and base length are **strictly smaller** than the base width and length of the box below it.
- **Core Pattern**: **DAG Dynamic Programming / Longest Increasing Subsequence (LIS)**. Generate all valid 2D base rotations for each box type, sort them in descending order of base dimensions, and apply LIS DP to find the maximum cumulative height path.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Cargo Truck Pallet Stacking)**: "An Uber Freight truck is loading cargo boxes of varying 3D dimensions. For load stability, a box can only sit on top of another box if its base footprint (width and length) is strictly smaller than the box beneath it. Calculate the maximum vertical stack height that can fit inside the freight trailer."
- 🏢 **Meta (Nested UI Container Layouts)**: "Meta's UI Rendering engine nests component cards inside viewport containers. A child container can only nest inside a parent container if its 2D area dimensions are strictly smaller. Determine the maximum nesting depth/height of multi-tier container layouts."
- 🔍 **Google (Data Center Server Rack Packing)**: "A Google Data Center thermal engineer stacks server units inside a cooling tower. Units can be rotated on any face. To ensure airflow, upper units must have strictly smaller base width and length than lower units. Find maximum stack height."
- 📦 **Amazon (Warehouse Robotic Palletizing)**: "Amazon fulfillment center robots build pallet stacks from $N$ box types. Robots can orient boxes in any of 3 rotations. Calculate the maximum height of a stable pallet stack given strict dimensional constraints."

---

## Key Edge Cases to Speak Out Loud
- **Single Box Type (`N = 1`)**: Dimensions `[3, 4, 5]`. Max height achieved by placing largest side `5` as height: return `5`.
- **Identical Box Dimensions (`[10, 10, 10]` vs `[10, 10, 10]`)**: Strict inequality (`<`) prevents stacking identical boxes on top of each other; max height is `10`.
- **Multiple Rotations of Same Box Type**: Unlimited supply of each box type allows stacking rotation A on top of rotation B of the same physical box type if base conditions hold.
- **Unnormalized Dimensions**: Dimensions given out of order `[5, 2, 8]`. Normalizing `base_width = min(d1, d2)` and `base_length = max(d1, d2)` ensures accurate base comparison.

---

## Follow-up Questions (Round 2)
1. **Single Use Per Box Type (LeetCode 1691 - Max Height by Stacking Cuboids)**: "What if you are given $N$ specific cuboids and can use each box at most once without reuse?"
   - *Answer*: Sort 3D dimensions within each box (`a <= b <= c`), then sort all boxes lexicographically. Run LIS DP in $\mathcal{O}(N^2)$ time and $\mathcal{O}(N)$ space.
2. **2D Envelopes Nesting (LeetCode 354 - Russian Doll Envelopes)**: "What if height is fixed to 1 and you must maximize count of nested 2D envelopes?"
   - *Answer*: Sort width ascending, length descending. Find 1D LIS on length using Binary Search (`std::lower_bound`) in $\mathcal{O}(N \log N)$ time and $\mathcal{O}(N)$ space.
3. **Weight / Load Bearing Capacity Limit**: "What if each box has a maximum weight capacity `cap[i]` it can support?"
   - *Answer*: 2D DP state tracking `(current_box, remaining_weight_capacity)`.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why generate 3 rotations instead of 6 for each 3D box?**
  - *A*: Because base orientation is standardized by setting `base_width = min(d1, d2)` and `base_length = max(d1, d2)`. Swapping width and length yields identical base footprints, so 3 unique height choices suffice.
- **Q: Why is sorting by base width/length mandatory before running DP?**
  - *A*: Sorting transforms the box stacking graph into a Directed Acyclic Graph (DAG). It guarantees that box $j$ can only stack on box $i$ if $i < j$, eliminating cyclic dependency checks.
- **Q: How does Top-Down DP compare to Bottom-Up DP for this problem?**
  - *A*: Both have $\mathcal{O}(M^2)$ time complexity (where $M = 3N$). Top-down uses recursion stack depth up to $M$, while bottom-up tabulation runs iteratively over array indices $0 \dots M-1$.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Top-down Memoization (Current Solution)
```cpp
int get_max_height(int current_box, vector<Box>& boxes, vector<int>& dp) {
    if (dp[current_box] != -1) return dp[current_box];
    int best_height = boxes[current_box].height;

    for (int next_box = current_box + 1; next_box < boxes.size(); next_box++) {
        if (boxes[next_box].width < boxes[current_box].width &&
            boxes[next_box].length < boxes[current_box].length) {
            best_height = max(best_height, boxes[current_box].height + get_max_height(next_box, boxes, dp));
        }
    }
    return dp[current_box] = best_height;
}
```

### Approach 2: Bottom-Up Tabulation LIS DP ($\mathcal{O}(M^2)$ Time, $\mathcal{O}(M)$ Space)
```cpp
int tallestStackTabulation(vector<array<int, 3>>& input_boxes) {
    vector<Box> boxes;
    for (auto &b : input_boxes) {
        vector<array<int, 3>> rots = {
            {b[0], b[1], b[2]}, {b[0], b[2], b[1]}, {b[1], b[2], b[0]}
        };
        for (auto &r : rots) {
            boxes.push_back({min(r[0], r[1]), max(r[0], r[1]), r[2]});
        }
    }
    sort(boxes.begin(), boxes.end(), [](const Box &a, const Box &b) {
        if (a.width == b.width) return a.length > b.length;
        return a.width > b.width;
    });

    int m = boxes.size(), max_ans = 0;
    vector<int> dp(m, 0);
    for (int i = 0; i < m; i++) {
        dp[i] = boxes[i].height;
        for (int j = 0; j < i; j++) {
            if (boxes[i].width < boxes[j].width && boxes[i].length < boxes[j].length) {
                dp[i] = max(dp[i], dp[j] + boxes[i].height);
            }
        }
        max_ans = max(max_ans, dp[i]);
    }
    return max_ans;
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Read Passes | Best Use Case |
|---|---|---|---|---|
| **Top-Down Memoization** | $\mathcal{O}(M^2)$ | $\mathcal{O}(M)$ | DFS DAG traversal | Natural recursive search formulation |
| **Bottom-Up Tabulation** | $\mathcal{O}(M^2)$ | $\mathcal{O}(M)$ | 2 Nested Loops | Iterative production implementation |
| **2D LIS Binary Search (Russian Doll)** | $\mathcal{O}(M \log M)$ | $\mathcal{O}(M)$ | Binary Search | 2D envelope nesting variant |

---

## Pitfalls & Code Bugs to Avoid
1. **Using Non-Strict Inequality (`<=`)**: Placing equal base boxes on top of each other violates problem constraints and can cause invalid stack calculations.
2. **Missing Rotation Base Normalization**: Failing to set `width = min(d1, d2)` and `length = max(d1, d2)` causes orientation misfits during sorting.
3. **Global State Contamination**: Not calling `boxes.clear()` or `dp.assign()` between test cases in global vector scope.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(M^2)$ where $M = 3N$ (number of generated box rotations). Sorting takes $\mathcal{O}(M \log M)$ and LIS DP takes $\mathcal{O}(M^2)$.
- **Space Complexity**: $\mathcal{O}(M)$ auxiliary space for storing $3N$ rotated box instances and the DP table.
