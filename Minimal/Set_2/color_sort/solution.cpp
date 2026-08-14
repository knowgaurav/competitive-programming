#include <bits/stdc++.h>
using namespace std;

void sortColors(int arr[], int n) {
    int l = 0, m = 0, r = n - 1;

    while (m <= r) {
        if (arr[m] == 0) {
            swap(arr[m], arr[l]);
            l++;
            m++;
        } else if (arr[m] == 1) {
            m++;
        } else {
            swap(arr[m], arr[r]);
            r--;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    sortColors(a, n);

    for (int i = 0; i < n; i++) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}
