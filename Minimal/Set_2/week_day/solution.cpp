#include <bits/stdc++.h>
using namespace std;

// Zeller's Congruence Algorithm
string WeekDay(int day, int month, int year) {
    if (month <= 2) {
        month += 12;
        year--;
    }

    int year_of_century = year % 100;
    int century = year / 100;

    int weekday = (
        day
        + (13 * (month + 1)) / 5
        + year_of_century
        + year_of_century / 4
        + century / 4
        + 5 * century
    ) % 7;

    // 0: Saturday, 1: Sunday, 2: Monday, 3: Tuesday, 4: Wednesday, 5: Thursday, 6: Friday
    vector<string> days = {
        "Saturday",
        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
    };

    return days[weekday];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int day, month, year;
    if (cin >> day >> month >> year) {
        cout << WeekDay(day, month, year) << "\n";
    }

    return 0;
}
