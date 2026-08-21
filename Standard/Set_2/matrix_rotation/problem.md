# Matrix Rotation (Rotate Image 90° Clockwise)

## 1. Problem Summary & Core Pattern

Given an $N \times N$ 2D matrix representing an image, rotate the image **90 degrees clockwise in-place** (modifying the 2D matrix directly without allocating another 2D matrix). **Core pattern: Linear Algebra Transformation (Transpose + Horizontal Reflection)** — transposing the matrix along its main diagonal followed by reversing each row achieves a 90° clockwise rotation in $O(N^2)$ time and $O(1)$ auxiliary space.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"When a driver rotates their smartphone screen from portrait to landscape mode, rotate the local vector map tile matrix 90 degrees clockwise in-place with zero memory overhead."*
- 🏢 **Meta**: *"In an image processing pipeline for Instagram story filters, rotate an $N \times N$ pixel buffer 90 degrees clockwise in-place to correct camera EXIF orientation."*
- 🔍 **Google**: *"Rotate an $N \times N$ satellite image raster dataset 90 degrees clockwise in-place. Explain cache performance and how memory layout affects CPU cache lines during transposition."*
- 📦 **Amazon**: *"A package barcode scanner captures images at arbitrary 90-degree rotations. Normalize the captured $N \times N$ image matrix in-place before decoding."*

---

## 3. Key Edge Cases to Speak Out Loud

- **$N = 1$ ($1 \times 1$ Matrix)**: Single element matrix `[[x]]`, returns unchanged immediately.
- **$N = 2$ ($2 \times 2$ Smallest non-trivial case)**: Transpose swaps off-diagonals, row reversal finishes rotation.
- **Odd vs Even $N$**: Odd $N$ has a center element that stays at the same coordinate `(N/2, N/2)`, even $N$ has no central pivot element.
- **Rectangular Matrix ($N \times M$ where $N \neq M$)**: In-place rotation without extra memory is generally impossible without complex cycle-leader permutation algorithms; standard solution assumes square matrix $N \times N$.

---

## 4. Follow-up Questions (Round 2)

1. **Rotate 90° Counter-Clockwise (Anti-Clockwise)**: *"How to rotate 90° counter-clockwise in-place?"* (Option 1: Transpose then reverse each **column**; Option 2: Reverse each **row** first, then Transpose).
2. **Rotate 180° in-place**: *"How to rotate 180° in-place?"* (Reverse each row, then reverse each column / reverse entire 2D matrix upside down).
3. **Layer-by-Layer 4-Way Rotation**: *"Can you rotate elements directly in four-way cyclic swaps without two separate passes?"* (Iterate through `N/2` concentric rings/layers and perform 4-way variable swaps in a single pass).

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why does Transpose + Reverse Rows produce a 90° clockwise rotation?**
> A 90° clockwise rotation maps coordinate $(i, j) \to (j, N - 1 - i)$.
> 1. Transposing along main diagonal maps $(i, j) \to (j, i)$.
> 2. Reversing each row maps $(j, i) \to (j, N - 1 - i)$.
> The two operations compose exactly to $(i, j) \to (j, N - 1 - i)$.

**Q: Why start the inner loop of transpose from `j = i + 1` instead of `j = 0`?**
> If the inner loop iterates `0 <= j < N`, each pair $(i, j)$ and $(j, i)$ is swapped twice, undoing the transposition and leaving the matrix unchanged. Starting at `j = i + 1` strictly processes the upper triangle.

**Q: How does CPU cache locality behave between Transpose vs 4-Way Swap?**
> Reversing rows has excellent spatial locality (contiguous memory reads/writes along rows). Transpose incurs column-stride cache misses on large matrices, which can be optimized using cache-blocking / tile-based loops ($B \times B$ block transposition).

---

## 6. Alternative Solutions & Trade-off Table

### A. Transpose + Reverse Rows (Optimal & Cleanest)

```cpp
void rotateClockwise(vector<vector<int>>& matrix) {
    int n = matrix.size();
    // 1. Transpose along main diagonal
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(matrix[i][j], matrix[j][i]);
        }
    }
    // 2. Reverse each row
    for (int i = 0; i < n; i++) {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}
```

### B. Layer-by-Layer 4-Way Cyclic Swap

```cpp
void rotateFourWay(vector<vector<int>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n / 2; i++) {
        for (int j = i; j < n - 1 - i; j++) {
            int temp = matrix[i][j];
            matrix[i][j] = matrix[n - 1 - j][i];
            matrix[n - 1 - j][i] = matrix[n - 1 - i][n - 1 - j];
            matrix[n - 1 - i][n - 1 - j] = matrix[j][n - 1 - i];
            matrix[j][n - 1 - i] = temp;
        }
    }
}
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Scenario |
|---|---|---|---|---|
| Transpose + Reverse Rows | $O(N^2)$ | $O(1)$ | Minimal / Idiomatic | Standard interview approach, clean and bug-free |
| 4-Way Layer Swap | $O(N^2)$ | $O(1)$ | Moderate (index math) | Single-pass write operations (exact $N^2/4$ 4-cycles) |
| Auxiliary Buffer Matrix | $O(N^2)$ | $O(N^2)$ | Trivial | When input matrix is immutable / read-only |

---

## 7. Bugs & Pitfalls to Avoid

- **Full-grid Transpose Loop**: Running `for (int j = 0; j < N; j++)` in the transpose step swaps elements twice, restoring the original matrix. Must start at `j = i + 1`.
- **Reversing Columns instead of Rows**: Reversing columns after transpose produces a 90° **counter-clockwise** rotation, not clockwise.
- **Index math typos in 4-Way Swap**: Swapping indices like `matrix[n - 1 - j][i]` is prone to sign and off-by-one errors under interview stress. Transpose + Reverse avoids this completely.

---

## 8. Time & Space Complexity

- **Time Complexity**: $O(N^2)$ — Transposition visits $N(N-1)/2$ pairs; row reversal swaps $N/2$ elements per row across $N$ rows. Total operations $\approx N^2$.
- **Auxiliary Space**: $O(1)$ — Done strictly in-place with constant extra memory.
