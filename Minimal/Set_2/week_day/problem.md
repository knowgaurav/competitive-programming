# Day of the Week (Zeller's Congruence)

## Problem Summary & Core Pattern
- **Problem**: Given a date represented by integer values `day`, `month`, and `year` (in the Gregorian calendar), return the day of the week as a string (e.g., `"Monday"`, `"Tuesday"`).
- **Core Pattern**: **Zeller's Congruence / Calendar Arithmetic ($\mathcal{O}(1)$ Math Formula)**.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Ride Scheduling & Surge Multiplier Calendar)**: "Uber Reserve enables users to schedule pickups up to 30 days in advance. Given a target pickup timestamp `(day, month, year)`, calculate the weekday in $\mathcal{O}(1)$ time without system clock library dependencies to determine weekly recurring surge pricing rates and driver shifts."
- 🏢 **Meta (Event Scheduling & Recurrence Engine)**: "In Meta Events, calendar invites can be created for arbitrary future dates. Compute the weekday for `(day, month, year)` to validate weekly recurring event notification rules."
- 🔍 **Google (Distributed Timestamp Indexing)**: "In Bigtable query log partitioning, system telemetry records are bucketed by day of the week. Calculate the weekday index directly from raw date integers in $\mathcal{O}(1)$ time without memory allocations."
- 📦 **Amazon (Estimated Delivery SLA Calculation)**: "Amazon Logistics calculates estimated delivery days for orders. Convert a target delivery date `(d, m, y)` into its weekday to check for carrier blackout days (e.g., Sunday delivery restrictions)."

---

## Key Edge Cases to Speak Out Loud
- **January and February Shift**: January and February must be treated as months 13 and 14 of the *previous* year (`month += 12; year--;`). This ensures leap day (Feb 29) is placed at the very end of the adjusted year.
- **Century Leap Year Rules**: Years divisible by 400 (e.g., 2000) are leap years, whereas years divisible by 100 but not 400 (e.g., 1900, 2100) are non-leap years. Zeller's formula handles century leap boundaries via `century / 4 + 5 * century`.
- **Century Transitions (e.g., Year 2000)**: `year = 2000` splits into `year_of_century = 0` and `century = 20`.
- **Index Mapping (Saturday Base)**: Zeller's formula returns integers where $0 \to \text{Saturday}$, $1 \to \text{Sunday}, \dots, 6 \to \text{Friday}$. The output lookup array must match this ordering.

---

## Follow-up Questions (Round 2)
1. **Julian Calendar Dates**: "How would you modify the formula for dates prior to 1582 (Julian Calendar)?"
   - *Answer*: Replace the century term `century / 4 + 5 * century` with `5 - century` in the Zeller formula for Julian calendar dates.
2. **Days Between Two Dates**: "How can you compute the number of days between two dates $(d_1, m_1, y_1)$ and $(d_2, m_2, y_2)$ in $\mathcal{O}(1)$ time?"
   - *Answer*: Convert both dates to Rata Die / Julian Day Number (JDN) using absolute offset formulas, then return $|JDN_2 - JDN_1|$.
3. **High-Throughput Optimization**: "How would you optimize weekday lookup for millions of requests per second?"
   - *Answer*: Pre-calculate month day offsets into a static 12-element lookup array (Sakamoto's Algorithm) or use SIMD vectorization for batch inputs.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why are January and February shifted to months 13 and 14 of the previous year?**
  - *A*: Because leap years add an extra day at the end of February. Shifting the year start to March makes February the last month of the adjusted year, keeping month lengths consistent for March through December regardless of leap years.
- **Q: How does Sakamoto's Algorithm differ from Zeller's Congruence?**
  - *A*: Sakamoto uses a 12-element lookup table `t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}` for month offsets and computes `y -= m < 3; (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7`. Sakamoto maps $0 \to \text{Sunday}$, which aligns directly with standard calendar conventions.
- **Q: Why is calculating day differences by loop counting ($\mathcal{O}(N)$ days) unacceptable in an interview?**
  - *A*: Loop counting from an anchor date (e.g. 1970-01-01) takes time proportional to the number of days, which is non-constant and fails for distant future/past years. Zeller's formula provides guaranteed $\mathcal{O}(1)$ time.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Zeller's Congruence ($\mathcal{O}(1)$ Pure Math)
```cpp
string weekDayZeller(int day, int month, int year) {
    if (month <= 2) { month += 12; year--; }
    int K = year % 100, J = year / 100;
    int h = (day + (13 * (month + 1)) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    vector<string> days = {"Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
    return days[h];
}
```

### Approach 2: Sakamoto's Algorithm ($\mathcal{O}(1)$ Lookup Table)
```cpp
string weekDaySakamoto(int d, int m, int y) {
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3) y -= 1;
    int h = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
    vector<string> days = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    return days[h];
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Anchor Dependency | Array Lookup | Best Use Case |
|---|---|---|---|---|---|
| **Zeller's Congruence** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | None (Formula-based) | Day String Array | Standard competitive programming / pure math |
| **Sakamoto's Algorithm** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Month offset table | Month table + Day array | Embedded / High-speed production code |
| **Day Counting from Anchor** | $\mathcal{O}(\Delta \text{Years})$ | $\mathcal{O}(1)$ | Needs Epoch Anchor | Day String Array | Naïve baseline approach |

---

## Pitfalls & Code Bugs to Avoid
1. **Forgetting to Decrement `year` for Jan/Feb**: Modifying `month += 12` without executing `year--` leads to wrong leap year counts.
2. **Incorrect Month Array Indexing**: Mapping $0$ to Sunday instead of Saturday when using Zeller's Congruence.
3. **Integer Division Truncation**: Performing floating-point division instead of integer division for terms like `(13 * (month + 1)) / 5`.

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(1)$ constant time execution (executes a fixed number of arithmetic operations).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space (uses a fixed-size vector for string lookup).
