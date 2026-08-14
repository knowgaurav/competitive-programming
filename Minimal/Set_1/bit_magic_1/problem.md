# Bit Magic 1 - Bitset Simulation & Flag Operations — Quick FAANG & Uber Interview Notes

## Problem Summary & Core Pattern
- **Problem**: Perform 9 stateful query operations on a 60-bit integer bitmask (`test`, `set`, `clear`, `flip`, `all`, `any`, `none`, `count`, `val`).
- **Core Pattern**: **Bitmasking & Bitwise Operations** (`&`, `|`, `^`, `~`, `<<`).

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- **Uber**: "Build a high-performance vehicle feature status service for up to 60 vehicle capabilities (e.g. WiFi, child seat, wheelchair access, dashcam, EV charger). Support instant status toggling, driver option checks, and batch availability validation."
- **Meta**: "Design a real-world feature flag service managing up to 60 feature toggles per user. Support point queries, flag assignment/revocation/inversion, batch validation, and integer serialization."
- **Google**: "You are monitoring 60 cluster nodes stored as a 64-bit mask. Implement functions to query node health, toggle node power states, verify full/partial cluster availability, and count active nodes."
- **Amazon**: "Build a lightweight state machine for an IoT device with 60 configuration switches, optimizing bitwise state checks and operations for low memory latency."

## Key Edge Cases to Speak Out Loud
- **Bit Shift Overflow (`1LL << i`)**: Using standard `1 << i` instead of `1LL << i` causes signed 32-bit integer overflow when $i \ge 31$.
- **Bit Index Bounds**: Valid index range is $i \in [0, 59]$. Ensure shifts do not exceed integer bit limits.
- **60-Bit Mask Scope**: When evaluating `all()`, only check bits 0 to 59, ignoring higher-order bits (bits 60–63).
- **All Zero State**: When mask is `0`, `none()` returns `1`, `any()` returns `0`, and `count()` returns `0`.

## Follow-up Questions (Round 2)
1. **Scalability ($N > 64$ bits)**: "How would you handle $N = 10^6$ bits?"
   - *Answer*: Scale from a single 64-bit integer to an array of `uint64_t` (`std::vector<uint64_t>`) or `std::bitset<N>`.
2. **Concurrency**: "How do you make flag operations thread-safe?"
   - *Answer*: Use `std::atomic<uint64_t>` with lock-free atomic primitives like `fetch_or()`, `fetch_and()`, and `compare_exchange_weak()`.
3. **Range Operations**: "How do you batch update a contiguous range of bits $[L, R]$ in $O(1)$?"
   - *Answer*: Construct range bitmask `mask = ((1ULL << (R - L + 1)) - 1) << L` to perform `num |= mask`, `num &= ~mask`, or `num ^= mask`.

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why use XOR (`^`) for `flip(i)` instead of `if-else` branching?**
  - *A*: `num ^= (1LL << i)` executes in a single CPU instruction without branch misprediction penalties.
- **Q: How can we optimize `all()`, `any()`, `none()`, and `count()` to $O(1)$?**
  - *A*:
    - `all()`: `num == ((1LL << 60) - 1)`
    - `any()`: `num != 0`
    - `none()`: `num == 0`
    - `count()`: `__builtin_popcountll(num)`
- **Q: What are the advantages of `std::bitset<60>` in production C++?**
  - *A*: `std::bitset<60>` provides type safety, high-level API methods (`.test()`, `.set()`, `.reset()`, `.flip()`, `.all()`, `.count()`), and optimized bit-packing.

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Direct Bitwise Built-ins ($O(1)$ Query Execution)
```cpp
bool is_all  = (num == ((1ULL << 60) - 1));
bool is_any  = (num != 0);
bool is_none = (num == 0);
int cnt      = __builtin_popcountll(num);
```

### Approach 2: STL `std::bitset<60>`
```cpp
std::bitset<60> bs;
if (op == 1)      cout << bs.test(i) << endl;
else if (op == 2) bs.set(i);
else if (op == 3) bs.reset(i);
else if (op == 4) bs.flip(i);
else if (op == 5) cout << bs.all() << endl;
else if (op == 6) cout << bs.any() << endl;
else if (op == 7) cout << bs.none() << endl;
else if (op == 8) cout << bs.count() << endl;
else              cout << bs.to_ullong() << endl;
```

### Trade-off Comparison Matrix
| Approach | Time per Query | Auxiliary Space | Readability | Best Use Case |
|---|---|---|---|---|
| **Manual Loop Iteration** | $O(60)$ for aggregate operations | $O(1)$ | Moderate | Low-level hardware / standard C |
| **Bitwise Masking + Built-ins** | $O(1)$ | $O(1)$ | High | High-performance C++ |
| **`std::bitset<60>`** | $O(1)$ | $O(1)$ | Highest | Clean C++ Production Code |

## Pitfalls & Code Bugs to Avoid
1. **Operator Precedence**: `num & 1LL << i == 0` evaluates as `num & (1LL << (i == 0))`. Always wrap bitwise checks in parentheses: `(num & (1LL << i))`.
2. **32-Bit Overflow**: Writing `1 << i` instead of `1LL << i` triggers signed 32-bit overflow for $i \ge 31$.
3. **Over-counting Higher Bits**: Iterating up to 64 bits instead of 60 bits when checking mask state.

## Time & Space Complexity
- **Time Complexity**:
  - Point Queries (`test`, `set`, `clear`, `flip`, `val`): $\mathcal{O}(1)$.
  - Aggregate Queries (`all`, `any`, `none`, `count`): $\mathcal{O}(60)$ loop overhead (or $\mathcal{O}(1)$ with direct mask comparison / `__builtin_popcountll`).
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
