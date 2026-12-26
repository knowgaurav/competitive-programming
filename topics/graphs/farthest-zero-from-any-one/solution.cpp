#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * Problem: Farthest Zero from Any 1 (As Far from Land as Possible - Cell Locator)
 *
 * Problem Statement:
 * Given an n x m binary grid containing only:
 *   - 0 (representing an empty / water cell)
 *   - 1 (representing a target / land facility)
 * Find a zero cell (0) that is farthest from all ones (1s).
 *
 * Distance metric: Manhattan distance |r1 - r2| + |c1 - c2|.
 *
 * Invariant:
 * The phrase "farthest zero from all 1s" means finding the zero cell whose distance
 * to its closest 1 is maximized:
 *   argmax_{(r, c) where grid[r][c] == 0} ( min_{(r1, c1) where grid[r1][c1] == 1} dist((r, c), (r1, c1)) )
 *
 * Multi-Source BFS Approach:
 * 1. Enqueue all 1s simultaneously at t = 0 as source seeds.
 * 2. Expand concentric wavefronts level by level.
 * 3. The very last zero cell reached in the traversal is the farthest zero.
 * 4. Return its coordinates {r, c} and its distance.
 *    If no 0 or no 1 exists in the grid, return {-1, -1} and distance -1.
 *
 * Time Complexity:  O(N * M) - each cell enters and exits the queue at most once.
 * Space Complexity: O(N * M) - for the BFS queue.
 */

struct FarthestZeroResult {
    int row;
    int col;
    int distance;
};

// Function: findFarthestZero
// Returns the coordinates {row, col} of a 0 cell that is farthest from any 1.
// Returns {-1, -1} if no 0 or no 1 exists.
pair<int, int> findFarthestZero(vector<vector<int>>& grid) {
    int n = grid.size();
    if (n == 0) return {-1, -1};
    int m = grid[0].size();
    if (m == 0) return {-1, -1};

    queue<pair<int, int>> q;
    int zeroCount = 0;

    // Step 1: Push all 1 cells into the queue as multi-source wavefront seeds
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (grid[r][c] == 1) {
                q.push({r, c});
            } else {
                zeroCount++;
            }
        }
    }

    // Critical edge case: If there are no 1s (no sources) or no 0s (no targets)
    if (q.empty() || zeroCount == 0) {
        return {-1, -1};
    }

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    pair<int, int> farthestZero = {-1, -1};

    // Step 2: Multi-source BFS wavefront expansion
    while (!q.empty()) {
        int sz = q.size();

        while (sz--) {
            pair<int, int> curr = q.front();
            int r = curr.first;
            int c = curr.second;
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                // If neighbor is within bounds and is an unvisited 0
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] == 0) {
                    // Mark visited in-place by flipping to 1
                    grid[nr][nc] = 1;
                    farthestZero = {nr, nc}; // Update the latest reached 0
                    q.push({nr, nc});
                }
            }
        }
    }

    return farthestZero;
}

// Function: findFarthestZeroWithDetails
// Returns both the cell coordinates {row, col} and the maximum distance.
FarthestZeroResult findFarthestZeroWithDetails(vector<vector<int>>& grid) {
    int n = grid.size();
    if (n == 0) return {-1, -1, -1};
    int m = grid[0].size();
    if (m == 0) return {-1, -1, -1};

    queue<pair<int, int>> q;
    int zeroCount = 0;

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (grid[r][c] == 1) {
                q.push({r, c});
            } else {
                zeroCount++;
            }
        }
    }

    if (q.empty() || zeroCount == 0) {
        return {-1, -1, -1};
    }

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    pair<int, int> farthestZero = {-1, -1};
    int currentDist = -1;

    while (!q.empty()) {
        int sz = q.size();
        currentDist++;

        while (sz--) {
            pair<int, int> curr = q.front();
            int r = curr.first;
            int c = curr.second;
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] == 0) {
                    grid[nr][nc] = 1;
                    farthestZero = {nr, nc};
                    q.push({nr, nc});
                }
            }
        }
    }

    return {farthestZero.first, farthestZero.second, currentDist};
}

int main() {
    // Test Case 1: Four corners land
    // The center cell (1, 1) is at distance 2 from all corner 1s
    vector<vector<int>> grid1 = {
        {1, 0, 1},
        {0, 0, 0},
        {1, 0, 1}
    };
    FarthestZeroResult res1 = findFarthestZeroWithDetails(grid1);
    cout << "Test Case 1 (Four Corners Land):\n";
    cout << "  Farthest Zero Cell: (" << res1.row << ", " << res1.col << ")\n";
    cout << "  Max Distance:       " << res1.distance << " (Expected: (1, 1), dist 2)\n\n";

    // Test Case 2: Single 1 at top-left corner
    // The opposite corner (2, 2) is the farthest zero with distance 4
    vector<vector<int>> grid2 = {
        {1, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    FarthestZeroResult res2 = findFarthestZeroWithDetails(grid2);
    cout << "Test Case 2 (Single Land at (0, 0)):\n";
    cout << "  Farthest Zero Cell: (" << res2.row << ", " << res2.col << ")\n";
    cout << "  Max Distance:       " << res2.distance << " (Expected: (2, 2), dist 4)\n\n";

    // Test Case 3: All 1s (No zeros present)
    vector<vector<int>> grid3 = {
        {1, 1},
        {1, 1}
    };
    FarthestZeroResult res3 = findFarthestZeroWithDetails(grid3);
    cout << "Test Case 3 (All 1s):\n";
    cout << "  Farthest Zero Cell: (" << res3.row << ", " << res3.col << ")\n";
    cout << "  Max Distance:       " << res3.distance << " (Expected: (-1, -1), dist -1)\n\n";

    // Test Case 4: All 0s (No 1s present)
    vector<vector<int>> grid4 = {
        {0, 0},
        {0, 0}
    };
    FarthestZeroResult res4 = findFarthestZeroWithDetails(grid4);
    cout << "Test Case 4 (All 0s):\n";
    cout << "  Farthest Zero Cell: (" << res4.row << ", " << res4.col << ")\n";
    cout << "  Max Distance:       " << res4.distance << " (Expected: (-1, -1), dist -1)\n\n";

    // Test Case 5: 1D strip with land at index 0
    // Farthest zero is cell (0, 3) at distance 3
    vector<vector<int>> grid5 = {
        {1, 0, 0, 0}
    };
    FarthestZeroResult res5 = findFarthestZeroWithDetails(grid5);
    cout << "Test Case 5 (1D Strip):\n";
    cout << "  Farthest Zero Cell: (" << res5.row << ", " << res5.col << ")\n";
    cout << "  Max Distance:       " << res5.distance << " (Expected: (0, 3), dist 3)\n";

    return 0;
}
