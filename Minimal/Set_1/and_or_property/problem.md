# Bitwise AND & OR Sum Property ($A + B = (A \text{ AND } B) + (A \text{ OR } B)$) — Quick FAANG & Uber Interview Notes

## 1. Summary & Core Pattern

- **Problem Concept**: Bitwise Identity — Sum of two numbers equals the sum of their bitwise AND and bitwise OR.
- **Pattern**: Bit Manipulation / Bitwise Mathematical Identity
- **Goal**: Given the bitwise AND ($A \text{ AND } B$) and bitwise OR ($A \text{ OR } B$) of two unknown numbers, find their sum $A + B$ in $\mathcal{O}(1)$ time.

---

## 2. FAANG & Uber Interviewer Question Variations

- 🚗 **Uber (Driver Shift Bitmask Audit)**: "An Uber telemetry service logs driver active hours as bitmasks. Given only the overlap mask ($A \text{ AND } B$) and combined duty mask ($A \text{ OR } B$) of two drivers, compute total logged hours without unpacking individual shifts."
- 🏢 **Meta (Data Stream Telemetry Reconciliation)**: "Given only the intersection mask (AND) and union mask (OR) of two user feature sets, find the total combined bit capacity (Sum) without reconstructing original sets."
- 🔍 **Google (Lossy Packet Recovery)**: "A network stream transmitted $A \text{ AND } B$ and $A \text{ OR } B$. Compute the exact sum of payload sizes $A + B$ to verify checksum integrity."
- 📦 **Amazon (Inventory Bin Merge)**: "Two warehouse bin capacities $A$ and $B$ report overlapping items ($A \text{ AND } B$) and total unique items ($A \text{ OR } B$). Compute total item count $A + B$."

---

## 3. Critical Edge Cases (State Out Loud First!)

- **$A = B$**: $A \text{ AND } B = A$, $A \text{ OR } B = A$, sum is $2A$.
- **$A$ and $B$ are disjoint (no common bits)**: $A \text{ AND } B = 0$, $A \text{ OR } B = A + B = A \oplus B$.
- **One or both numbers are 0**: $0 \text{ AND } X = 0$, $0 \text{ OR } X = X$, sum is $X$.
- **64-bit Integer Overflow**: Standard 32-bit `int` can overflow if $A, B > 2^{31}-1$. Use 64-bit `long long` (`int64_t`).

---

## 4. Follow-up Questions (Round 2 Escalations)

- **Can you reconstruct the individual values of $A$ and $B$ if given $A \text{ AND } B$ and $A \text{ OR } B$?**
  - Not uniquely in general! Any pair $(A, B)$ such that $A = (\text{AND}) | \text{mask}$ and $B = (\text{AND}) | (\text{diff} \setminus \text{mask})$ where $\text{diff} = (\text{OR}) \oplus (\text{AND})$ is a valid pair. $2^k$ valid pairs exist where $k$ is the number of set bits in $(\text{OR} \oplus \text{AND})$.
- **What if you are given $A \text{ AND } B$ and $A \oplus B$ (XOR)?**
  - $A + B = (A \oplus B) + 2(A \text{ AND } B)$. Reconstructing $A$ and $B$ is also straightforward because $A \text{ OR } B = (A \oplus B) | (A \text{ AND } B)$.
- **How does this identity extend to arrays of $N$ elements?**
  - For array element updates where $A_i + A_j$ is needed, replacing $(A_i, A_j)$ with $(A_i \text{ AND } A_j, A_i \text{ OR } A_j)$ preserves the array sum $\sum A_i$.

---

## 5. Common Interviewer Cross-Questions (Quick Q&A)

**Q: Mathematical proof of $(A \text{ AND } B) + (A \text{ OR } B) = A + B$?**
> **A:** Bit-by-bit proof: For any bit position $i$, consider the bits $a_i, b_i \in \{0, 1\}$.
> - If $a_i = 0, b_i = 0$: $(a_i \text{ AND } b_i) + (a_i \text{ OR } b_i) = 0 + 0 = 0 = a_i + b_i$.
> - If $a_i = 1, b_i = 0$ (or vice versa): $(a_i \text{ AND } b_i) + (a_i \text{ OR } b_i) = 0 + 1 = 1 = a_i + b_i$.
> - If $a_i = 1, b_i = 1$: $(a_i \text{ AND } b_i) + (a_i \text{ OR } b_i) = 1 + 1 = 2 = a_i + b_i$.
> Since equality holds bitwise for all positions, $(A \text{ AND } B) + (A \text{ OR } B) = A + B$.

**Q: What is the relationship between XOR, AND, and OR?**
> **A:** $A \text{ OR } B = (A \oplus B) + (A \text{ AND } B)$ because XOR counts bits set in exactly one number, AND counts bits set in both, and OR counts bits set in at least one.

**Q: Why do we use `long long` for this problem?**
> **A:** In C++, if $A$ and $B$ can be up to $2^{60}$, summing them exceeds 32-bit `int` bounds ($2^{31}-1$). Using 64-bit integers prevents arithmetic overflow.

---

## 6. Alternative Solutions & Trade-offs

### Bitwise Identities Cheat Sheet
```cpp
// Identity 1: Sum using AND and OR
long long sum1 = and_val + or_val;

// Identity 2: Sum using XOR and AND
long long xor_val = or_val - and_val; // since (A OR B) - (A AND B) = A XOR B
long long sum2 = xor_val + 2 * and_val;
```

### Quick Comparison Matrix

| Identity / Approach | Formula | Inputs Required | Overflow Risk |
| :--- | :--- | :--- | :--- |
| **AND + OR (`solution.cpp`)** | $A + B = \text{AND} + \text{OR}$ | $A \text{ AND } B, A \text{ OR } B$ | 🟡 Moderate (use 64-bit int) |
| **XOR + 2*AND** | $A + B = (A \oplus B) + 2(A \text{ AND } B)$ | $A \oplus B, A \text{ AND } B$ | 🟡 Moderate (use 64-bit int) |
| **Bitwise Addition Simulation** | Half adder loop using XOR & AND carry | $A, B$ directly | 🟢 Low (standard adder simulation) |

---

## 7. Common Bugs & Pitfalls

- ❌ **Operator Precedence**: Writing `a & b + c` without parentheses (`+` has higher precedence than `&`).
- ❌ **32-bit Integer Overflow**: Declaring variables as 32-bit `int` instead of 64-bit `long long`.
- ❌ **Confusing AND/OR with LOGICAL &&/||**: Using `&&` or `||` instead of bitwise `&` or `|`.

---

## 8. Time & Space Complexity

- **Time Complexity**: $\mathcal{O}(1)$ — Single addition operation.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space.
