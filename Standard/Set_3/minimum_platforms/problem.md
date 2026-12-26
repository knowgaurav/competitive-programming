# Minimum Platforms (Meeting Rooms II / Simultaneous Intervals)

## 1. Problem Summary & Core Pattern

Given arrival and departure times of $N$ trains reaching a railway station, find the minimum number of platforms required so that no train is forced to wait. **Core pattern: Two Pointers on Independently Sorted Endpoints / Sweep Line (Event Counter)** — sorting arrival and departure times separately allows us to process timeline events chronologically. An arrival increments the platform demand, while a departure decrements it; the global peak count is the answer.

---

## 2. FAANG & Uber Interviewer Phrasings (Real-world Stories)

- 🚗 **Uber**: *"You are sizing an EV fast-charging hub at an airport. Each Uber EV arrives at timestamp $s_i$ and finishes charging at $t_i$. What is the minimum number of DC fast-charging bays required so that no incoming driver is turned away or delayed?"*
- 🏢 **Meta**: *"A live broadcast infrastructure allocates dedicated hardware transcoders for high-profile live audio/video rooms. Given $N$ live stream reservations with start time $s_i$ and end time $t_i$, calculate the peak transcoder fleet capacity needed."*
- 🔍 **Google**: *"In Google Cloud Platform (GCP) cluster scheduling, $N$ computing jobs request execution windows $[start_i, end_i]$. Determine the minimum number of physical compute nodes needed to run all non-preemptible jobs without resource contention."*
- 📦 **Amazon**: *"Amazon Air logistics manages airplane arrivals and gate occupancy schedules $[s_i, t_i]$ at a central sorting hub. Find the minimum number of airport gates needed so that arriving cargo planes never have to circle in a holding pattern."*

---

## 3. Key Edge Cases to Speak Out Loud

- **Simultaneous Arrival & Departure ($s_i = t_j$)**: If train A departs at 9:05 and train B arrives at 9:05, does train B need a new platform? (In standard Railway scheduling, arrival and departure at the same time overlap $\to$ `starts[i] <= depts[j]` requires $+1$ platform. In Meeting Rooms II, meeting end frees the room $\to$ `<` is used).
- **Disjoint Non-Overlapping Intervals**: Every train arrives after the previous train departs $\to$ only **$1$ platform** is needed.
- **Full Overlap (Concurrent Peak)**: All $N$ trains arrive before the earliest departure $\to$ requires **$N$ platforms**.
- **$N = 0$ or $N = 1$**: $0$ trains require $0$ platforms, $1$ train requires $1$ platform.
- **Time Format & Midnight Crossing**: If inputs are 24-hour timestamps (e.g. `2355` to `0020`), clarify if intervals span across midnight or are strictly within a single calendar day.

---

## 4. Follow-up Questions (Round 2)

1. **Assign Platform / Room IDs (Meeting Rooms II Extension)**: *"Instead of just the peak count, return the specific platform ID ($1 \dots K$) assigned to each train."*
   > Sort intervals by start time. Use a Min-Heap storing `(end_time, platform_id)` and a Min-Heap / Set of available platform IDs. Assign the smallest available platform ID when starting, and reclaim it upon departure.
2. **Online / Real-time Streaming of Intervals**: *"What if intervals arrive in real-time and we cannot sort all $N$ upfront?"*
   > Maintain active intervals in a Min-Heap keyed by departure time. When a new interval $(s, t)$ arrives, pop all elements with $\text{end\_time} < s$, then push $(t)$. Peak heap size tracks maximum capacity.
3. **Weighted Resource Consumption (Variable Capacity)**: *"Each job consumes $C_i$ CPU cores/RAM instead of 1 unit. Find the peak total capacity."*
   > Sweep Line: Convert intervals into events $(s_i, +C_i)$ and $(t_i, -C_i)$. Sort all $2N$ events and compute the maximum prefix sum.
4. **$O(N)$ Time for Bounded Time (e.g., 24-Hour Day $[0 \dots 2359]$)**: *"If all timestamps are within $0 \le t \le 2359$, can you solve it in $O(N)$ time?"*
   > Use a Difference Array `diff[2401]`. For each train, increment `diff[start]++` and decrement `diff[end + 1]--`. Take the prefix sum in $O(2400 + N) = O(N)$ time.

---

## 5. Common Interviewer Cross-Questions (Q&A)

**Q: Why can we sort start and departure times separately without preserving train pairing?**
> Platform capacity is an *aggregate count* problem. At any time $T$, the required platforms equal $(\text{total trains arrived}) - (\text{total trains departed})$. It does not matter *which specific train* departed, only that *some platform* became vacant.

**Q: Two Pointers vs Min-Heap: Which is better?**
> Both achieve $O(N \log N)$ time. Two Pointers uses simple arrays, has optimal CPU cache locality, and requires no heap overhead. Min-Heap uses $O(N)$ space but supports dynamic streaming where intervals arrive online.

**Q: Why does the `while (i < N && j < N)` loop terminate when $i == N$?**
> Once all $N$ trains have arrived ($i == N$), the platform count can only decrease as remaining trains depart ($j < N$). The maximum platform count can never increase after all arrivals are processed, so remaining departures can be skipped.

**Q: What is the difference between `starts[i] <= depts[j]` and `starts[i] < depts[j]`?**
> If a train arrives at the same minute another departs:
> - `<` means departure happens first (frees platform before new arrival).
> - `<=` means arrival happens first (platform cannot be instantaneously swapped, extra platform required).

---

## 6. Alternative Solutions & Trade-off Table

### A. Two Pointers on Sorted Endpoints (Optimal — Current Approach)

```cpp
sort(starts.begin(), starts.end());
sort(depts.begin(), depts.end());
int i = 0, j = 0, count = 0, res = 0;
while (i < N && j < N) {
    if (starts[i] <= depts[j]) { count++; i++; }
    else { count--; j++; }
    res = max(res, count);
}
return res;
```

### B. Min-Heap (Priority Queue)

```cpp
sort(trains.begin(), trains.end()); // sort by arrival time
priority_queue<int, vector<int>, greater<int>> min_heap; // stores departure times
for (auto &train : trains) {
    while (!min_heap.empty() && min_heap.top() < train.first) {
        min_heap.pop();
    }
    min_heap.push(train.second);
    res = max(res, (int)min_heap.size());
}
return res;
```

### C. Event-Based Sweep Line

```cpp
vector<pair<int, int>> events; // {time, type}: +1 for arrival, -1 for departure
for (auto &t : trains) {
    events.push_back({t.first, 1});
    events.push_back({t.second, -1});
}
// Sort arrivals before departures on ties if overlapping:
sort(events.begin(), events.end(), [](auto &a, auto &b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second > b.second; // +1 before -1
});
int count = 0, res = 0;
for (auto &e : events) {
    count += e.second;
    res = max(res, count);
}
return res;
```

### Trade-off Table

| Approach | Time Complexity | Auxiliary Space | Supports Streaming | Best Use Case |
|---|---|---|---|---|
| **Two Pointers (Optimal)** | $O(N \log N)$ | $O(N)$ | No (needs full data) | Batch processing / Maximum speed |
| **Min-Heap** | $O(N \log N)$ | $O(N)$ | Yes (online stream) | Real-time interval streaming |
| **Sweep Line (Events)** | $O(N \log N)$ | $O(N)$ | No | Weighted intervals / Multi-attribute events |
| **Difference Array** | $O(N + M)$ | $O(M)$ | No | Bounded integer time range ($M \le 10^6$) |

---

## 7. Bugs & Pitfalls to Avoid

- **Tie-Breaking Direction in Sweep Line**: When sorting event pairs `(time, delta)`, if arrival and departure happen at the same timestamp, ensure $+1$ (arrival) is processed before $-1$ (departure) if simultaneous presence requires a platform.
- **Forgetting to Sort Departure Array**: Sorting `starts` but forgetting to sort `depts` causes incorrect pointer comparisons.
- **Assuming Input is Already Sorted**: Trains may be provided in arbitrary order; always explicitly sort.
- **String / Clock Format Errors**: For time in `HH:MM` format, ensure conversion to numeric minutes (`hours * 60 + minutes`) before arithmetic comparisons.

---

## 8. Time & Space Complexity

- **Time Complexity**: **$O(N \log N)$** — Dominated by sorting $N$ start times and $N$ departure times. The two-pointer traversal takes linear $O(N)$ time.
- **Auxiliary Space**: **$O(N)$** — Extra vectors to store separated start and departure timestamps. (Can be reduced to $O(1)$ auxiliary space if input arrays are modified in-place).
