# String to Integer (Custom `stoi` Parser)

## Problem Summary & Core Pattern
- **Problem**: Implement a custom string-to-integer conversion function `STOI(string s)` that parses a string into a 64-bit signed integer and validates whether the string follows a valid numerical format (handling signs `+`/`-`, checking invalid non-digit characters, single signs, and overflow bounds).
- **Core Pattern**: **String Parsing / Digit Accumulation & Validity Masking**.

---

## FAANG & Uber Interviewer Phrasings (Real-world Stories)
- 🚗 **Uber (Fare Multiplier & Coupon Code Parser)**: "Parse a user-entered promo code payload or surge multiplier query parameter from an API request into a validated 64-bit integer. If malformed characters or invalid signs exist, return an explicit error flag `isValid = false` before down-stream processing."
- 🏢 **Meta (HTTP Header Content-Length Sanitizer)**: "Sanitize and parse raw string headers (such as `Content-Length` or `X-User-ID`) in incoming web traffic into numerical IDs, discarding or rejecting invalid inputs without throwing expensive C++ runtime exceptions."
- 🔍 **Google (Protocol Buffer String Deserializer)**: "During text-format Protocol Buffer parsing, convert string fields into numerical primitives while verifying digit boundaries and returning structured parse responses."
- 📦 **Amazon (Order Quantity Input Validator)**: "Validate user input strings from checkout web forms. Ensure inputs like `\"+\"`, `\"--5\"`, or `\"12a3\"` are flagged as invalid rather than returning corrupted quantities."

---

## Key Edge Cases to Speak Out Loud
- **Single Sign String (`"+"` or `"-"`)**: String length is 1 with a sign symbol $\implies$ returns `isValid = false`.
- **Empty String (`""`)**: Return default response `isValid = true, integer = 0` (or `isValid = false` depending on system requirements).
- **Leading Signs (`"+123"` vs `"-456"`)**: Handled correctly; sign determines sign multiplier (`+1` or `-1`).
- **Non-Digit Characters (`"12a3"`, `"12.3"`)**: Non-digit characters trigger `isValid = false` and halt parsing immediately.
- **64-bit Integer Overflow**: Accumulation checking `res > (LLONG_MAX - digit) / 10` prevents undefined behavior on integer overflow.
- **Multiple Consecutive Signs (`"++5"` or `"-+3"`)**: The second sign is treated as a non-digit character, triggering `isValid = false`.

---

## Follow-up Questions (Round 2)
1. **32-Bit Clamping (LeetCode `myAtoi` rules)**: "What if values exceeding 32-bit limits must clamp to `INT_MAX` ($2^{31}-1$) or `INT_MIN` ($-2^{31}$)?"
   - *Answer*: Track sign and check `if (res > INT_MAX / 10 || (res == INT_MAX / 10 && digit > INT_MAX % 10))` during iteration; clamp to `INT_MAX` or `INT_MIN` immediately upon overflow.
2. **Floating Point & Scientific Notation**: "How would you extend this function to support floating-point numbers (e.g., `\"-12.34e5\"`)?"
   - *Answer*: Implement a Deterministic Finite Automaton (DFA) state machine with states: `START`, `SIGN`, `INTEGER`, `DOT`, `FRACTION`, `EXP_E`, `EXP_SIGN`, `EXP_DIGITS`.
3. **Leading Whitespace Trimming**: "How would you handle leading and trailing whitespace like `\"   -42   \"`?"
   - *Answer*: Skip leading spaces with `while (i < n && s[i] == ' ') i++;` before sign evaluation, and trim/ignore trailing spaces after digit sequence.

---

## Common Interviewer Cross-Questions (Q&A)
- **Q: Why check for overflow BEFORE multiplying `res * 10 + digit` rather than after?**
  - *A*: In C++, signed integer overflow causes Undefined Behavior (UB). Checking `res > (LLONG_MAX - digit) / 10` before multiplication guarantees that arithmetic operations never exceed binary limits.
- **Q: How does returning `struct Response { bool isValid; long long integer; }` compare to standard `std::stoi` exceptions?**
  - *A*: `std::stoi` throws `std::invalid_argument` or `std::out_of_range` exceptions. Exception handling in C++ incurs high runtime stack unwinding overhead. A response struct provides zero-overhead error reporting suited for high-throughput microservices.
- **Q: What is the purpose of `n == 1 && startIdx == 1` check?**
  - *A*: If the string length $N = 1$ and a sign (`+` or `-`) was parsed (`startIdx = 1`), the string consists solely of `"+"` or `"-"` without any numerical digits. This check catches single-sign inputs in $\mathcal{O}(1)$ time.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Iterative Digits Parsing with Response Struct (Implemented)
```cpp
Response STOI(string s) {
    long long res = 0;
    int neg = 1, startIdx = 0, n = s.length();
    if (n == 0) return {true, 0};
    if (s[0] == '-') { neg = -1; startIdx = 1; }
    else if (s[0] == '+') { startIdx = 1; }
    if (n == 1 && startIdx == 1) return {false, 0};
    for (int i = startIdx; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') return {false, 0};
        res = res * 10 + (s[i] - '0');
    }
    return {true, res * neg};
}
```

### Approach 2: State Machine / DFA (Deterministic Finite Automaton)
```cpp
// Transitions: STATE_INIT -> STATE_SIGN -> STATE_DIGIT -> STATE_INVALID / STATE_END
```

### Approach 3: Standard Library `std::from_chars` (C++17)
```cpp
#include <charconv>
Response STOI_Modern(string_view s) {
    long long value = 0;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec == std::errc() && ptr == s.data() + s.size()) {
        return {true, value};
    }
    return {false, 0};
}
```

### Trade-off Comparison Matrix
| Approach | Time Complexity | Auxiliary Space | Error Reporting | Overhead | Best Use Case |
|---|---|---|---|---|---|
| **Iterative Parsing (Response Struct)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Explicit `isValid` flag | Zero overhead | Microservices / Competitive programming |
| **`std::from_chars` (C++17)** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | `std::errc` enum | Zero overhead / Low level | Modern C++17 production code |
| **`std::stoi` / `std::stringstream`** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | C++ Exceptions (`throw`) | High exception overhead | Quick scripts / Non-critical code |

---

## Pitfalls & Code Bugs to Avoid
1. **Undefined Behavior on Signed Overflow**: Performing `res * 10` without checking upper limits.
2. **Accepting Single Sign Strings**: Returning `0` as valid when input is `"+"` or `"-"`.
3. **Character Arithmetic Errors**: Subtracting `'0'` from invalid non-digit characters without range checking (`s[i] >= '0' && s[i] <= '9'`).

---

## Time & Space Complexity
- **Time Complexity**: $\mathcal{O}(N)$ linear time scanning string of length $N$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
