#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * Problem: Farthest Distance from Any 1's (As Far from Land as Possible)
 * LeetCode: 1162
 *
 * Problem Statement:
 * Given an n x m binary grid where:
 *   - 0 represents water (or an empty cell)
 *   - 1 represents land (or a target facility / source)
 * Find a water cell (0) such that its distance to the nearest land cell (1)
 * is maximized, and return this maximum distance.
 * If no water cell or no land cell exists in the grid, return -1.
 *
 * Distance metric: Manhattan distance |r1 - r2| + |c1 - c2|.
 *
 * Key Insight:
 * The phrase "farthest from any 1" means maximizing the minimum distance to any 1:
 *   max_{0 cells} ( min_{1 cells} dist(0, 1) )
 * We seed a Multi-Source BFS with all 1 cells simultaneously. Concentric wavefronts
 * expand outward layer by layer. The last cell reached in the traversal is the most
 * isolated water cell, and its BFS layer index is the maximum distance.
 *
 * Time Complexity:  O(N * M) - every cell enters and exits the queue at most once.
 * Space Complexity: O(N * M) - for the queue storing grid coordinates.
 */

int maxDistance(vector<vector<int>>& grid) {
    int n = grid.size();
    if (n == 0) return -1;
    int m = grid[0].size();
    if (m == 0) return -1;

    queue<pair<int, int>> q;
    int zeroCount = 0;

    // Step 1: Push all land cells (1s) into the queue as multi-source seeds.
    // Count the number of water cells (0s) to detect degenerate grids.
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (grid[r][c] == 1) {
                q.push({r, c});
            } else {
                zeroCount++;
            }
        }
    }

    // Critical Edge Cases:
    // If there are no 1s (q.empty()) OR no 0s (zeroCount == 0),
    // no valid pair of (water, land) exists.
    if (q.empty() || zeroCount == 0) {
        return -1;
    }

    // Direction vectors for 4-directional cardinal movement (Up, Down, Left, Right)
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int maxDist = -1;

    // Step 2: Level-by-level Multi-Source BFS wavefront expansion
    while (!q.empty()) {
        int sz = q.size();
        maxDist++; // Increment step count for the current concentric layer

        while (sz--) {
            pair<int, int> curr = q.front();
            int r = curr.first;
            int c = curr.second;
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                // Check bounds and whether neighbor is an unvisited water cell (0)
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] == 0) {
                    // Mark visited in-place by flipping to 1 immediately upon pushing.
                    // This prevents duplicate pushes from other adjacent nodes in the same layer.
                    grid[nr][nc] = 1;
                    q.push({nr, nc});
                }
            }
        }
    }

    return maxDist;
}

int main() {
    // Test Case 1: Standard 3x3 grid with two land cells
    // Expected output: 2 (cell (2, 2) is at distance 2 from nearest 1)
    vector<vector<int>> grid1 = {
        {1, 0, 1},
        {0, 0, 0},
        {1, 0, 1}
    };
    cout << "Test Case 1 (Four Corners Land): " << maxDistance(grid1) << " (Expected: 2)" << "\n";

    // Test Case 2: Linear strip
    // Expected output: 2 (cell (0, 3) is at distance 2 from (0, 1))
    vector<vector<int>> grid2 = {
        {1, 0, 0, 0}
    };
    cout << "Test Case 2 (1D Strip): " << maxDistance(grid2) << " (Expected: 3)" << "\n";

    // Test Case 3: All 1s (No water)
    // Expected output: -1
    vector<vector<int>> grid3 = {
        {1, 1},
        {1, 1}
    };
    cout << "Test Case 3 (All 1s): " << maxDistance(grid3) << " (Expected: -1)" << "\n";

    // Test Case 4: All 0s (No land)
    // Expected output: -1
    vector<vector<int>> grid4 = {
        {0, 0},
        {0, 0}
    };
    cout << "Test Case 4 (All 0s): " << maxDistance(grid4) << " (Expected: -1)" << "\n";

    // Test Case 5: Single 1 at top-left
    // Expected output: 4 (cell (2, 2) is at distance |2-0| + |2-0| = 4)
    vector<vector<int>> grid5 = {
        {1, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    cout << "Test Case 5 (Single Land at Corner): " << maxDistance(grid5) << " (Expected: 4)" << "\n";

    return 0;
}
