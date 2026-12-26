---
type: support
title: Max Sum in Grid — Discussion
parent_problem: '[[practice-sets/standard/set-03/max-sum-in-grid/problem]]'
topic: dynamic_programming
---

# Maximum Sum Subgrid

[Max Sum in Grid](problem.md) · [Study home](../../../../Study_Home.md)

| | |
|---|---|
| **Problem** | Find the maximum sum of a non-empty rectangular subgrid |
| **Pattern** | 2D-to-1D compression + Kadane's algorithm |
| **Time** | $O(\min(n,m)^2\max(n,m))$ |
| **Auxiliary space** | $O(\max(n,m))$ |

## Problem Restatement

Given an $n \times m$ integer grid, find the maximum sum among all non-empty contiguous rectangular subgrids.

Constraints:

- $1 \le t \le 10^5$
- $1 \le n,m \le 200$
- $-10^5 \le a_{ij} \le 10^5$
- The sum of $n \times m$ across all test cases is at most $10^5$.

A rectangle is defined by four boundaries: top, bottom, left, and right.

## How Constraints Guide the Expected Complexity

Constraints do not uniquely determine an algorithm. They help us accept or reject candidate complexities.

Enumerating all row and column boundary pairs costs:

$$
O(n^2m^2)
$$

For a $200 \times 200$ grid, this is:

$$
200^4 = 1.6 \times 10^9
$$

This is too slow.

The compression approach costs:

$$
O(\min(n,m)^2\max(n,m))
$$

Let:

$$
s=\min(n,m), \qquad l=\max(n,m)
$$

Because $s \cdot l=n \cdot m$:

$$
s^2l=s(sl)=s(nm)=nm\min(n,m)
$$

Across all test cases:

$$
\sum nm\min(n,m)
\le 200\sum nm
\le 200 \times 10^5
=2 \times 10^7
$$

Thus, the total work is bounded by roughly 20 million iterations, which is practical.

## Key Observation

Fix two boundaries along one dimension. Then combine the values between those boundaries into a one-dimensional array along the other dimension.

A contiguous segment in this compressed array represents a rectangular subgrid. Therefore, finding its maximum-sum contiguous segment is exactly the 1D maximum-subarray problem solved by Kadane's algorithm.

## What Compression Means

Consider:

```text
10   2  -1
-4   5  -1
```

Fix rows `0..1` and add them column by column:

```text
column 0: 10 + (-4) =  6
column 1:  2 + 5    =  7
column 2: -1 + (-1) = -2
```

The compressed array is:

```text
[6, 7, -2]
```

Kadane chooses `[6, 7]`, whose sum is $13$. This segment represents rows `0..1` and columns `0..1` in the original grid.

Compression is built incrementally:

```text
Initially: [0, 0, 0]
Add row 0: [10, 2, -1]
Add row 1: [6, 7, -2]
```

The update for fixed row boundaries is:

```cpp
compressed[col] += grid[bottom][col];
```

## Algorithm

Always choose boundary pairs along the smaller dimension so that the squared factor is minimized.

Let:

```text
small = min(n, m)
large = max(n, m)
```

Then:

1. Choose the first boundary `start` along the smaller dimension.
2. Initialize a compressed array of length `large` with zeros.
3. Move the second boundary `end` from `start` to the end of the smaller dimension.
4. Add the newly included row or column into the compressed array.
5. Run Kadane on the compressed array.
6. Keep the maximum result over all boundary pairs.

Kadane runs once for every pair of boundaries, not merely once per row or column.

## Handling Both Matrix Orientations

### Rows are the smaller dimension: $n \le m$

The boundaries represent rows, and the compressed array represents columns:

```cpp
compressed[k] += grid[end][k];
```

Here, `end` is a row and `k` is a column.

### Columns are the smaller dimension: $n > m$

The boundaries represent columns, and the compressed array represents rows:

```cpp
compressed[k] += grid[k][end];
```

Here, `end` is a column and `k` is a row.

Both cases can be expressed as:

```cpp
compressed[k] += (n <= m ? grid[end][k] : grid[k][end]);
```

The invariant is:

- `start` and `end` are indices in the smaller dimension.
- `k` is an index in the larger dimension.

## Dry Run 1: Rows Are Smaller

Grid:

```text
10   2  -1
-4   5  -1
```

### `start = 0`

```text
compressed = [0, 0, 0]
```

Add row `end = 0`:

```text
compressed = [10, 2, -1]
Kadane result = 12
```

Add row `end = 1`:

```text
compressed = [6, 7, -2]
Kadane result = 13
```

### `start = 1`

Reset the compressed array:

```text
compressed = [0, 0, 0]
```

Add row `end = 1`:

```text
compressed = [-4, 5, -1]
Kadane result = 5
```

The global answer is $13$.

## Dry Run 2: Columns Are Smaller

Grid:

```text
1 2
3 4
5 6
```

There are fewer columns than rows, so choose column boundary pairs and compress across rows.

### `start = 0`

Add column `end = 0`:

```text
compressed = [1, 3, 5]
Kadane result = 9
```

Add column `end = 1`:

```text
compressed = [3, 7, 11]
Kadane result = 21
```

### `start = 1`

Reset and add column `end = 1`:

```text
compressed = [2, 4, 6]
Kadane result = 12
```

The global answer is $21$.

## Why the Time Complexity Is $O(s^2l)$

Let $s=\min(n,m)$ and $l=\max(n,m)$.

The number of boundary pairs in the smaller dimension is:

$$
\frac{s(s+1)}{2}=O(s^2)
$$

For each pair:

- Updating the compressed array costs $O(l)$.
- Running Kadane costs $O(l)$.

Therefore, each pair costs:

$$
O(l)+O(l)=O(l)
$$

The complete complexity is:

$$
O(s^2)\times O(l)=O(s^2l)
$$

Equivalently:

$$
O(\min(n,m)^2\max(n,m))
$$

## Integer Overflow

The maximum possible rectangle sum is:

$$
n \times m \times 10^5
=200 \times 200 \times 10^5
=4 \times 10^9
$$

Since:

$$
4 \times 10^9 > 2^{31}-1
$$

both Kadane's running sum and the final result require `long long`.

The compressed values should also be stored in `long long` for consistency and safety.

## C++14 Implementation

```cpp
#include <bits/stdc++.h>
using namespace std;

long long kadane(const vector<long long>& values) {
    long long best = LLONG_MIN;
    long long current = 0;

    for (long long value : values) {
        current += value;
        best = max(best, current);

        if (current < 0) {
            current = 0;
        }
    }

    return best;
}

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<long long>> grid(n, vector<long long>(m));
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < m; ++col) {
            cin >> grid[row][col];
        }
    }

    int small = min(n, m);
    int large = max(n, m);
    long long answer = LLONG_MIN;

    for (int start = 0; start < small; ++start) {
        vector<long long> compressed(large, 0);

        for (int end = start; end < small; ++end) {
            for (int k = 0; k < large; ++k) {
                compressed[k] += (n <= m ? grid[end][k] : grid[k][end]);
            }

            answer = max(answer, kadane(compressed));
        }
    }

    cout << answer << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCases;
    cin >> testCases;

    while (testCases--) {
        solve();
    }

    return 0;
}
```

## Edge Cases

- **One cell:** Kadane returns that cell.
- **All values negative:** initializing `best` to `LLONG_MIN` ensures Kadane returns the largest individual cell rather than zero.
- **One row:** the problem becomes ordinary Kadane on that row.
- **One column:** the problem becomes ordinary Kadane on that column.
- **Non-square grid:** orientation-aware indexing ensures the smaller dimension receives the two boundary loops.
- **Large positive rectangle:** `long long` prevents overflow.

## Common Mistakes

1. Using only one loop over the smaller dimension. Two loops are required to choose both boundaries.
2. Running Kadane before adding the newly selected row or column.
3. Always accessing `grid[end][k]`. This is invalid when columns are the smaller dimension.
4. Initializing Kadane's answer to zero, which incorrectly allows an empty rectangle for all-negative grids.
5. Using 32-bit `int` for the final sum.

## Doubts Raised and Their Answers

### 1. How do we convert the constraints into an expected time complexity?

We cannot uniquely derive an algorithm or complexity from the constraints. Instead, we propose candidate complexities, substitute the worst-case constraints, and reject those that perform too much work.

For one $200 \times 200$ grid:

$$
O(n^2m^2)=200^4=1.6\times10^9
$$

This is too slow. The compression approach gives at most about $2\times10^7$ iterations across all test cases, so it is a suitable target.

### 2. Why can we rewrite the complexity this way?

Let $s=\min(n,m)$ and $l=\max(n,m)$. Since $s$ and $l$ are just $n$ and $m$ placed in sorted order:

$$
s\cdot l=n\cdot m
$$

Therefore:

$$
s^2l=s(sl)=s(nm)=nm\min(n,m)
$$

This form is useful because the problem directly gives a bound on $\sum nm$.

### 3. What does the summation bound mean?

For test case $i$, the work is:

$$
n_im_i\min(n_i,m_i)
$$

Because $\min(n_i,m_i)\le200$:

$$
n_im_i\min(n_i,m_i)\le200n_im_i
$$

Adding the work across all test cases gives:

$$
\sum_i n_im_i\min(n_i,m_i)
\le200\sum_i n_im_i
\le200\times10^5
=2\times10^7
$$

It is simply an upper bound on the total work over every test case.

### 4. Is the 1D algorithm Kadane's algorithm?

Yes. After fixing two boundaries and compressing the cells between them, every contiguous segment of the compressed array represents one rectangle between those boundaries. Kadane finds the maximum-sum contiguous segment.

### 5. What exactly does compressing mean?

It means adding selected rows column by column, or selected columns row by row.

For rows:

```text
10   2  -1
-4   5  -1
```

Compressing both rows gives:

```text
[10 + (-4), 2 + 5, -1 + (-1)] = [6, 7, -2]
```

Each compressed value stores the sum between the fixed boundaries at one position in the other dimension.

### 6. Do we loop over the smaller dimension and run Kadane once per iteration?

Not exactly. We need two loops over the smaller dimension because a rectangle needs both a starting and an ending boundary.

```text
for every start boundary:
    reset compressed
    for every end boundary from start onward:
        add the new row or column to compressed
        run Kadane
```

Kadane runs once for every boundary pair.

### 7. Why are there $O(s^2)$ boundary pairs?

For each start boundary, the end boundary may be any position from the start onward. The number of pairs is:

$$
s+(s-1)+\cdots+1=\frac{s(s+1)}{2}=O(s^2)
$$

Each pair needs $O(l)$ work to update and scan the compressed array, producing $O(s^2l)$ total time.

### 8. How do we handle rows and columns having different sizes?

The loop structure does not change. Only the grid access changes.

If rows are smaller, the boundaries represent rows:

```cpp
compressed[k] += grid[end][k];
```

If columns are smaller, the boundaries represent columns:

```cpp
compressed[k] += grid[k][end];
```

Combined:

```cpp
compressed[k] += (n <= m ? grid[end][k] : grid[k][end]);
```

If columns are bigger than rows, the original row-based indexing already works. The indexing must switch when rows are bigger and columns are the smaller dimension.

### 9. Why do the answer and Kadane variables require `long long`?

The maximum possible sum is:

$$
n \times m \times 10^5
=200 \times 200 \times 10^5
=4 \times 10^9
$$

This exceeds the largest signed 32-bit integer, $2^{31}-1$. Therefore, the grid, compressed array, Kadane running sum, and final answer should use `long long`.

In code containing `#define int long long`, these variables are already converted to `long long`, although writing the type explicitly is usually easier to reason about.

### 10. What should the default answer be?

Use `LLONG_MIN`, not zero, because the grid may contain only negative numbers. Zero would represent an empty rectangle, but the required rectangle must be non-empty.

## Summary

The algorithm removes two dimensions of choice by fixing both boundaries along the smaller matrix dimension. It compresses all cells between those boundaries into a one-dimensional array along the larger dimension. Kadane then finds the best contiguous range in that array, which corresponds exactly to the best rectangle for the fixed boundaries.

Squaring the smaller dimension gives the optimized bound:

$$
O(\min(n,m)^2\max(n,m))
$$

With the aggregate input constraint, this is bounded by approximately $2\times10^7$ units of work across all test cases.
