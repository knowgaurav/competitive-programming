#include <bits/stdc++.h>
using namespace std;

// Optimal O(N) Time, O(1) Space Two-Pointer Elimination Approach
int FindCelebOptimal(vector<vector<int>>& a) {
    int N = a.size();
    if (N == 0) return -1;

    // Phase 1: Eliminate non-celebrities using two pointers
    int l = 0, r = N - 1;
    while (l < r) {
        if (a[l][r] == 1) {
            // l knows r -> l cannot be celebrity
            l++;
        } else {
            // l does not know r -> r cannot be celebrity (everyone must know celeb)
            r--;
        }
    }

    int candidate = l;

    // Phase 2: Verify candidate
    for (int i = 0; i < N; i++) {
        if (i == candidate) continue;
        // Candidate must know nobody (a[candidate][i] == 0)
        // Everyone must know candidate (a[i][candidate] == 1)
        if (a[candidate][i] == 1 || a[i][candidate] == 0) {
            return -1;
        }
    }

    return candidate + 1; // 1-based indexing
}

// In-Degree & Out-Degree Vector Approach (O(N^2) Time, O(N) Space)
int FindCelebDegree(vector<vector<int>>& a) {
    int N = a.size();
    vector<int> inDegree(N, 0), outDegree(N, 0);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i != j && a[i][j]) {
                inDegree[j]++;
                outDegree[i]++;
            }
        }
    }

    for (int i = 0; i < N; i++) {
        if (inDegree[i] == N - 1 && outDegree[i] == 0) {
            return i + 1;
        }
    }

    return -1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> a(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    cout << FindCelebOptimal(a) << "\n";

    return 0;
}
