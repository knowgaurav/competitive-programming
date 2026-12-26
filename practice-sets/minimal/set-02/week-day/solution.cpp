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

/*
What Zeller’s Congruence does

It is a mathematical formula that directly converts a date into a number representing the weekday.

string WeekDay(int day, int month, int year)


For example:

day = 25
month = 11
year = 2095

1. Treat January and February specially
if (month <= 2) {
    month += 12;
    year--;
}


Zeller treats the year as starting from March:

March     = 3
April     = 4
...
December  = 12
January   = 13 of the previous year
February  = 14 of the previous year


For example:

January 2025 → month 13 of year 2024
February 2025 → month 14 of year 2024


This makes leap-year calculations easier because February becomes the final month of the adjusted year.

For November 2095, nothing changes because November is not January or February.

2. Split the year into two parts
int year_of_century = year % 100;
int century = year / 100;


For 2095:

year_of_century = 2095 % 100 = 95
century = 2095 / 100 = 20


So:

2095 → century 20 and year 95


This split is needed because leap-year patterns behave differently across century boundaries.

3. Apply Zeller’s formula
int weekday = (
    day
    + (13 * (month + 1)) / 5
    + year_of_century
    + year_of_century / 4
    + century / 4
    + 5 * century
) % 7;


Each part accounts for something:

day


Position inside the current month.

(13 * (month + 1)) / 5


Adjustment based on the month.

year_of_century


Adjustment for completed years in the current century.

year_of_century / 4


Accounts for leap years within the century.

century / 4 + 5 * century


Adjusts the calculation for different centuries.

Finally:

% 7


Weekdays repeat every seven days, so the result becomes a number from 0 to 6.

4. Convert the result into a weekday

Zeller’s formula returns:

0 → Saturday
1 → Sunday
2 → Monday
3 → Tuesday
4 → Wednesday
5 → Thursday
6 → Friday


Therefore, we arrange the array in the same order:

vector<string> days = {
    "Saturday",
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday"
};


Then:

return days[weekday];

Example: 25 November 2095
day = 25
month = 11
year_of_century = 95
century = 20


Substitute them into the formula:

weekday = (
    25
    + (13 * 12) / 5
    + 95
    + 95 / 4
    + 20 / 4
    + 5 * 20
) % 7;


Using integer division:

weekday = (25 + 31 + 95 + 23 + 5 + 100) % 7;
weekday = 279 % 7;
weekday = 6;


From the array:

days[6] = "Friday";


So the answer is:

Friday


The formula uses only fixed arithmetic operations, so its time complexity is O(1).
*/
