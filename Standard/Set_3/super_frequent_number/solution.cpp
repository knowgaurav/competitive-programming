#include <bits/stdc++.h>
using namespace std;

int SuperFrequentElement(vector<int> &v)
{
    int N = v.size();
    if (N == 0) return -1;

    // Phase 1: Boyer-Moore Voting Algorithm to find candidate
    int count = 1, num = v[0];
    for (int i = 1; i < N; i++) {
        if (v[i] != num) {
            count--;
            if (count == 0) {
                num = v[i];
                count = 1;
            }
        } else {
            count++;
        }
    }

    // Phase 2: Verification pass to confirm strictly > N/2 occurrences
    count = 0;
    for (int i = 0; i < N; i++) {
        if (v[i] == num) {
            count++;
        }
    }

    return (count > (N / 2)) ? num : -1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    if (cin >> n) {
        vector<int> v(n);
        for (auto &i : v)
            cin >> i;

        cout << SuperFrequentElement(v) << "\n";
    }
    return 0;
}
