#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int dp[51][51][51]; // r1, c1, r2 => c2 is derived as r1 + c1 - r2
    int N, M;

    int dX[2] = {+1, 0};
    int dY[2] = {0, +1};

    bool isValid(int i, int j, int x, int y) {
        return (i >= 0 && i < N && j >= 0 && j < M && x >= 0 && x < N && y >= 0 && y < M);
    }

    int helper(int r1, int c1, int r2, vector<vector<int>>& grid) {
        int c2 = r1 + c1 - r2;
        if (!isValid(r1, c1, r2, c2) || grid[r1][c1] == -1 || grid[r2][c2] == -1)
            return -1e9;
            
        if (r1 == N - 1 && c1 == M - 1) {
            return grid[r1][c1];
        }

        auto &it = dp[r1][c1][r2];
        if (it != -1) return it;

        int res = -1e9;
        int sum = grid[r1][c1];
        // If both agents are not on the same cell, add cherry collected by agent 2
        if (r1 != r2) {
            sum += grid[r2][c2];
        }

        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                int newR1 = r1 + dX[i];
                int newC1 = c1 + dY[i];
                int newR2 = r2 + dX[j];
                int newC2 = c2 + dY[j];

                if (isValid(newR1, newC1, newR2, newC2)) {
                    res = max(res, sum + helper(newR1, newC1, newR2, grid));
                }
            }
        }

        return it = res;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        N = grid.size(), M = grid[0].size();
        memset(dp, -1, sizeof(dp));
        return max(0, helper(0, 0, 0, grid));
    }
};
