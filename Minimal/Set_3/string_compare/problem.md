# String Compare (Backspace String Compare)

## Problem Summary & Pattern
- **Problem**: Given two strings `s` and `t` containing lowercase characters and `#` (representing backspace), determine if both strings produce the exact same final text when rendered in a text editor.
- **Core Pattern**: **Stack Simulation** (Intuitive $O(N+M)$ space) / **Two Pointers Reverse Traversal** (Optimal $O(1)$ space).

---

## FAANG & Uber Interviewer Phrasings
- 🚗 **Uber**: *Driver Chat Message Correction* — Two drivers type text messages with edit/backspace commands (`#`). Determine if the final delivered rider instructions match.
- 🏢 **Meta**: *Real-Time Comment Draft Buffer* — Compare user input keystroke logs containing backspaces to verify if two draft comments render identically.
- 🔍 **Google**: *CLI Telemetry Command Stream* — Process two raw shell telemetry streams where `#` deletes the prior byte. Compare terminal outputs under tight memory constraints ($O(1)$ space).
- 📦 **Amazon**: *Search Bar Query Normalizer* — Clean up raw user keystrokes containing backspaces before querying the e-commerce product index.

---

## Critical Edge Cases (To State Out Loud in Interview)
- **Leading & Excessive Backspaces**: `s = "###a"` $\to$ backspaces on empty buffer/stack should be silently ignored (`st.empty()` check).
- **Strings Cleared Completely**: `s = "a#b#"` and `t = "c#d#"` both evaluate to `""` $\implies$ return `true`.
- **Unequal Lengths with Backspaces**: `s = "bxj##t"` (`"bt"`) vs `t = "bxj###t"` (`"t"`).
- **No Backspaces Present**: Standard string equality comparison.
- **All Backspace Characters**: `s = "####"` vs `t = "#"`.

---

## Follow-up Questions (Round 2 Escalations)
1. **Optimize Space to $O(1)$**: Can you evaluate the equivalence without using $O(N+M)$ extra memory for stacks/strings?
   - *Solution*: Use Two Pointers traversing both strings right-to-left, tracking backspace counters (`skipS`, `skipT`).
2. **Multi-Character Delete / Custom Syntax**: What if `#` deletes $K$ preceding characters or if there are undo commands (`Ctrl+Z`)?
   - *Solution*: Maintain a structured state history stack / state machine.
3. **Streaming Large Files (100GB Log Buffers)**: How to compare two massive keystroke files that cannot fit into RAM?
   - *Solution*: Reverse chunk reading / two-pointer streaming iterator comparing valid non-deleted characters from end to start.

---

## Common Cross-Questions & Probing Q&A

### Q: Why scan Right-to-Left for the $O(1)$ space solution?
- **Forward Scan Problem**: Moving left-to-right, a `#` invalidates past characters. You cannot know if a character will be deleted until you see future `#` symbols, requiring memory storage.
- **Backward Scan Advantage**: Moving right-to-left, when we see `#`, we immediately increment a `skip` counter. When we see a normal character while `skip > 0`, we skip it without needing to store past history.

### Q: What happens if `stack.pop()` is called on an empty stack?
- In C++, calling `.pop()` on an empty `std::stack` results in Undefined Behavior (UB). Always guard with `if (!st.empty()) st.pop();`.

---

## Alternative Solution Approaches & Trade-off Matrix

### Approach 1: Stack Simulation (Implemented)
```cpp
bool StringCompare(string s, string t) {
    auto process = [](const string &str) {
        stack<char> st;
        for (char ch : str) {
            if (ch == '#') {
                if (!st.empty()) st.pop();
            } else {
                st.push(ch);
            }
        }
        string res = "";
        while (!st.empty()) {
            res.push_back(st.top());
            st.pop();
        }
        return res;
    };
    return process(s) == process(t);
}
```

### Approach 2: Two Pointers Right-to-Left (Optimal $O(1)$ Space)
```cpp
bool StringCompareOptimal(string s, string t) {
    int i = s.length() - 1, j = t.length() - 1;
    int skipS = 0, skipT = 0;

    while (i >= 0 || j >= 0) {
        while (i >= 0) {
            if (s[i] == '#') { skipS++; i--; }
            else if (skipS > 0) { skipS--; i--; }
            else break;
        }
        while (j >= 0) {
            if (t[j] == '#') { skipT++; j--; }
            else if (skipT > 0) { skipT--; j--; }
            else break;
        }
        if (i >= 0 && j >= 0 && s[i] != t[j]) return false;
        if ((i >= 0) != (j >= 0)) return false;
        i--; j--;
    }
    return true;
}
```

### Trade-off Matrix

| Approach | Time Complexity | Auxiliary Space | Code Complexity | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Stack Simulation** | $O(N + M)$ | $O(N + M)$ | Low / Readable | Quick implementation in interviews |
| **Two Pointers (Reverse)** | $O(N + M)$ | $O(1)$ | Moderate | Memory-constrained systems & Follow-up |

---

## Pitfalls & Code Bugs to Avoid
1. **Calling `.pop()` on Empty Stack**: Forgetting `!st.empty()` guard when `#` appears at the beginning of the string.
2. **Reusing Uncleared Stack**: Accidental leftover elements in a shared stack between processing `s` and `t`.
3. **Comparing Reversed String Order**: Notice stack pop reverses character order. As long as both `s1` and `s2` are built identically, comparison works, but be mindful if printing output.
4. **Pointer Boundary Mismatch in Two Pointers**: Forgetting `(i >= 0) != (j >= 0)` check when one string runs out of valid characters before the other.

---

## Time & Space Complexity
- **Time Complexity**: $O(N + M)$ — Each character in `s` and `t` is pushed/popped or scanned at most twice.
- **Space Complexity**:
  - **Stack Approach**: $O(N + M)$ auxiliary memory for stack & result strings.
  - **Two Pointer Approach**: $O(1)$ auxiliary space.
