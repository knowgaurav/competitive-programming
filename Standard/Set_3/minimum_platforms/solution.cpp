#include <bits/stdc++.h>
using namespace std;

// Function to find the minimum number of platforms required at the railway station
int MinimumPlatforms(vector<pair<int, int>> &trains)
{
    int N = trains.size();
    if (N == 0) return 0;

    vector<int> starts(N, 0), depts(N, 0);
    for (int i = 0; i < N; i++) {
        starts[i] = trains[i].first;
        depts[i] = trains[i].second;
    }

    // Sort arrival and departure times independently
    sort(starts.begin(), starts.end());
    sort(depts.begin(), depts.end());

    int max_platforms = 0, current_platforms = 0;
    int i = 0, j = 0;

    // Two-pointer sweep line over time
    while (i < N && j < N) {
        // If next event is an arrival (or simultaneous arrival & departure)
        if (starts[i] <= depts[j]) {
            current_platforms++;
            i++;
        } else {
            current_platforms--;
            j++;
        }
        max_platforms = max(max_platforms, current_platforms);
    }

    return max_platforms;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    if (cin >> n) {
        vector<pair<int, int>> trains;
        trains.reserve(n);

        for (int i = 0; i < n; i++) {
            int s, t;
            cin >> s >> t;
            trains.push_back({s, t});
        }

        cout << MinimumPlatforms(trains) << '\n';
    }

    return 0;
}
