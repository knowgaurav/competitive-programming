---
type: support
title: Matrix Median — Discussion
parent_problem: '[[practice-sets/standard/set-03/matrix-median/problem]]'
topic: binary_search
---

# Matrix Median and Binary Search Discussion

[Matrix Median](problem.md) · [Study home](../../../../Study_Home.md)

## Problem

**User:**

Given a row-wise sorted matrix `A` of size `N x M`, where `N` and `M` are always odd, find the median of the matrix.

Help me with this problem.

**Copilot:**

You have a matrix `A` with `N` rows and `M` columns. Every row is sorted in increasing order, but there is no relationship between different rows. Since `N*M` is odd, the median is the element at position `(N*M + 1) / 2` in the fully sorted order.

Example:

```text
1  3  5
2  6  9
3  6  9
```

All values sorted:

```text
1 2 3 3 5 6 6 9 9
```

The fifth element is `5`, so the median is `5`.

The direct solution copies all elements into one vector and sorts it. This costs `O(N*M*log(N*M))` time and `O(N*M)` extra space.

Instead, binary-search the value of the answer. For a candidate `x`, count how many matrix elements are less than or equal to `x`. Because every row is sorted, this count can be found with binary search in every row.

Questions to think about:

1. How can you count elements less than `x` in one sorted row?
2. What condition on the total count identifies the median?

---

## Why Move `low` Up When a Candidate Is Valid?

**User:**

We perform a binary search on the value (the answer). For a candidate value `x`, count how many elements in the matrix are strictly less than `x`. Since each row is sorted, for each row we can use binary search to find the number of elements less than `x`.

If the total count is less than or equal to `(N*M-1)/2`, then `x` can be a valid median candidate and we move the lower bound up; otherwise we move the upper bound down. Why do we increment `low` when one solution is found?

**Copilot:**

The condition is satisfied by every value up to the median, not only by the median. Therefore, when it is true, we only know that `mid` is not too large. We continue right to find the largest value satisfying the condition.

Define:

```text
cntLess(x) = number of matrix elements strictly less than x
half       = (N*M - 1) / 2
valid(x)   = cntLess(x) <= half
```

The predicate has this shape:

```text
Value:  increasing values
Valid:  T T T T T F F F
                ^
             last true = median
```

Example matrix:

```text
1  3  5
2  6  9
3  6  9
```

Here, `half = 4`.

| x | Number of elements `< x` | Valid? |
|---:|---:|:---:|
| 3 | 2 | Yes |
| 4 | 4 | Yes |
| 5 | 4 | Yes |
| 6 | 5 | No |

Notice that `4` is valid even though it is not the median and does not occur in the matrix. Thus, finding one valid value is insufficient. We need the largest valid value, which is `5`.

A last-true search that stores candidates looks like this:

```cpp
while (low <= high) {
    int mid = low + (high - low) / 2;

    if (valid(mid)) {
        answer = mid;
        low = mid + 1;
    } else {
        high = mid - 1;
    }
}
```

Because `mid` is saved in `answer`, it is safe to discard it and search farther right.

An equivalent search that keeps `mid` in the range is:

```cpp
while (low < high) {
    int mid = low + (high - low + 1) / 2;

    if (valid(mid))
        low = mid;
    else
        high = mid - 1;
}
```

This version needs the upper midpoint to avoid an infinite loop.

---

## Submitted Code

**User:**

```cpp
#include <bits/stdc++.h>
using namespace std;

int MedianInMatrix(vector<vector<int>> &a)
{
    int N = a.size(), M = a[0].size();

    int low = 1;
    int high = 1e6;

    int limit = (N*M-1)/2;
    int res = -1;

    while(low <= high){
        int mid = low + (high-low) / 2;

        int cnt_less_than_mid = 0;

        for(int i=0; i<N; i++){
            auto it = lower_bound(a[i].begin(), a[i].end(), mid);
            if(it == a[i].begin()){
                continue;
            }

            it--;
            cnt_less_than_mid += (it - a[i].begin() + 1);
        }

        if(cnt_less_than_mid <= limit){
            res = mid;
            low = mid+1;
        }else{
            high = mid-1;
        }
    }

    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    cout << MedianInMatrix(a) << "\n";

    return 0;
}
```

When should we use `low <= high`, `low = mid + 1`, or `high = mid`? I am confused about moving the pointers.

**Copilot:**

Your code uses a separate `res` variable. It saves a valid `mid` before skipping it:

```cpp
if (cnt_less_than_mid <= limit) {
    res = mid;
    low = mid + 1;
}
```

Because `mid` is already stored, moving beyond it does not lose the candidate.

The main rule is:

- If `mid` is definitely wrong, discard it with `low = mid + 1` or `high = mid - 1`.
- If `mid` might be the answer, either save it before discarding it or keep it inside the search range.

### Template 1: Save and discard `mid`

Use `while (low <= high)` when both branches discard `mid`:

```cpp
int answer = -1;

while (low <= high) {
    int mid = low + (high - low) / 2;

    if (valid(mid)) {
        answer = mid;
        low = mid + 1;  // Find the last valid value.
    } else {
        high = mid - 1;
    }
}
```

To find the first valid value instead:

```cpp
if (valid(mid)) {
    answer = mid;
    high = mid - 1;
} else {
    low = mid + 1;
}
```

### Template 2: Keep `mid` in the range

Find the first valid value:

```cpp
while (low < high) {
    int mid = low + (high - low) / 2;

    if (valid(mid))
        high = mid;
    else
        low = mid + 1;
}
```

Find the last valid value:

```cpp
while (low < high) {
    int mid = low + (high - low + 1) / 2;

    if (valid(mid))
        low = mid;
    else
        high = mid - 1;
}
```

Quick reference:

```text
while (low <= high) -> both branches use mid +/- 1 -> answer saved separately
while (low < high)  -> one branch may keep mid      -> answer is low/high

high = mid -> use lower midpoint
low = mid  -> use upper midpoint
```

The counting loop can be simplified because `lower_bound` directly gives the number of elements strictly less than `mid`:

```cpp
for (int i = 0; i < N; i++) {
    cnt_less_than_mid +=
        lower_bound(a[i].begin(), a[i].end(), mid) - a[i].begin();
}
```

The bounds can also come from the matrix instead of being hardcoded:

```cpp
int low = INT_MAX;
int high = INT_MIN;

for (int i = 0; i < N; i++) {
    low = min(low, a[i][0]);
    high = max(high, a[i][M - 1]);
}
```

---

## How to Understand Editorials

**User:**

Tell me when these forms are used so that I can understand editorials.

**Copilot:**

First identify which boundary the editorial wants.

| Editorial wording | Search type | Valid branch |
|---|---|---|
| Minimum feasible value | First true | Move left |
| Smallest value such that... | First true | Move left |
| First occurrence | First true | Move left |
| Maximum feasible value | Last true | Move right |
| Largest value such that... | Last true | Move right |
| Last occurrence | Last true | Move right |

### `while (low <= high)`

Use it when every iteration completely removes `mid` from the search interval:

```cpp
if (mid is too small)
    low = mid + 1;
else
    high = mid - 1;
```

Typical uses:

- Exact target search
- First or last valid value with a separate `answer` variable
- First or last occurrence with a separate candidate

### `while (low < high)` and `high = mid`

Use it for the first true value:

```text
F F F T T T
      ^
   first true
```

```cpp
while (low < high) {
    int mid = low + (high - low) / 2;

    if (valid(mid))
        high = mid;
    else
        low = mid + 1;
}
```

`mid` is kept because it may be the first valid answer.

### `while (low < high)` and `low = mid`

Use it for the last true value:

```text
T T T T F F
      ^
   last true
```

```cpp
while (low < high) {
    int mid = low + (high - low + 1) / 2;

    if (valid(mid))
        low = mid;
    else
        high = mid - 1;
}
```

`mid` is kept because it may be the last valid answer.

For the matrix problem, the condition has the form:

```text
T T T T T F F F
        ^
     last true
```

Therefore the editorial searches for the largest valid `mid`.

---

## Why `low < high` and `low = mid` Work Together

**User:**

How do `low < high` and `low = mid` help? Explain the difference with an example.

**Copilot:**

Consider:

```text
Value:  1  2  3  4  5  6
Valid:  T  T  T  T  F  F
                   ^
             last valid = 4
```

We want the largest valid value:

```cpp
while (low < high) {
    int mid = low + (high - low + 1) / 2;

    if (valid(mid))
        low = mid;
    else
        high = mid - 1;
}

return low;
```

Suppose `low = 1`, `high = 6`, and `mid = 4`. Since `4` is valid:

- Values below `4` cannot be the largest valid value.
- `4` might be the answer.
- A larger valid value might exist.

Therefore:

```cpp
low = mid;
```

This keeps `4` and searches `[4, 6]`.

Dry run:

| low | high | Upper mid | Valid? | Update |
|---:|---:|---:|:---:|---|
| 1 | 6 | 4 | Yes | `low = 4` |
| 4 | 6 | 5 | No | `high = 4` |
| 4 | 4 | - | - | Stop |

Now `low == high == 4`, so the answer is `4`.

### Why `while (low < high)`?

This template always keeps the answer in `[low, high]`. When `low == high`, only one candidate remains, so the search stops.

Using `while (low <= high)` would cause an infinite loop when `low == high` because `low = mid` would not change anything.

### Why the upper midpoint?

Suppose only `4` and `5` remain:

```text
low = 4, high = 5
```

A lower midpoint gives `mid = 4`. If `4` is valid, `low = mid` leaves `low` unchanged, causing an infinite loop.

The upper midpoint gives:

```cpp
mid = low + (high - low + 1) / 2;
mid = 5;
```

Now either `low` becomes `5` or `high` becomes `4`, so the interval always shrinks.

### Final difference

```text
low = mid
```

means: keep `mid` inside the search range because it may be the answer.

```text
low = mid + 1
```

means: remove `mid` from the search range because it is either invalid or has already been saved in a separate answer variable.

Both templates can solve the same problem:

```cpp
// Keep the candidate in the interval.
while (low < high) {
    int mid = low + (high - low + 1) / 2;

    if (valid(mid))
        low = mid;
    else
        high = mid - 1;
}

return low;
```

```cpp
// Save the candidate, then remove it from the interval.
int answer = -1;

while (low <= high) {
    int mid = low + (high - low) / 2;

    if (valid(mid)) {
        answer = mid;
        low = mid + 1;
    } else {
        high = mid - 1;
    }
}

return answer;
```

The key distinction is:

```text
low = mid      -> keep mid in the range
low = mid + 1  -> discard mid from the range
```
