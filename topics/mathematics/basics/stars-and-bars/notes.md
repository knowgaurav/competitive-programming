---
title: Combinatorics & Stars and Bars — Teacher's Visual Masterclass
aliases:
- Stars and Bars Notes
- Linear Equations Integer Solutions Notes
- Counting with Constraints Notes
- Inclusion-Exclusion Principle Notes
type: support
topic: maths
patterns:
- combinatorics
- stars_and_bars
- inclusion_exclusion
tags:
- dsa/type/support
- dsa/topic/maths
- dsa/pattern/stars_and_bars
- dsa/pattern/inclusion_exclusion
parent_problem: '[[topics/mathematics/basics/stars-and-bars/problem]]'
note_read_min: 15
estimate_basis: Physical divider stars and bars, pre-allocation variable shift, overflow trap, PIE Venn balance, and worked 100-bound-40 trace
---

# Combinatorics & Stars and Bars — Teacher's Visual Masterclass

[Stars and Bars](problem.md) · [Study home](../../../../Study_Home.md)

> **Pattern**: Stars & Bars Divider Partitioning & Principle of Inclusion-Exclusion (PIE)  
> **Difficulty**: Essential Big Tech Foundation (Uber, Meta, Google, Amazon)  
> **Prerequisites**: Basic combinations $\binom{n}{r}$, modular inverse  

---

## 👨‍🏫 A Warm Welcome From Your Mentor

Hello! Welcome to one of the most elegant, fun, and visually satisfying topics in all of computer science and discrete mathematics.

If you have ever felt intimidated by combinatorics formulas with scary names like *"Weak Compositions of an Integer"* or *"Non-Homogeneous Linear Diophantine Systems"*, take a deep breath. 

**Forget the complex math jargon.**

Think of combinatorics simply as:
> *"How many different ways can I share a bag of identical candies among my friends?"*

Once you visualize this with physical objects—actual candies (stars) and wooden divider sticks (bars)—the entire subject clicks instantly. Today, we will walk through every step together at the whiteboard:
1. **The Classic Stars and Bars** (Theorems 1 & 2)
2. **Counting with Lower Bounds** (The "Pre-Paying Minimums" Trick)
3. **The Upper Bound Trap** (Why bucket limits break simple division)
4. **The Principle of Inclusion-Exclusion (PIE)** (The "Cheater Cancellation" Technique)
5. **The Grand Finale**: Solving $X + Y + Z + W = 100$ where $0 \le X, Y, Z, W \le 40$ step-by-step to get the exact answer: **33,551**.

Grab your favorite beverage, and let's jump right into Diagram 1!

---

## 1. The Core Idea: The Physical Divider Trick

![Diagram 1: Stars and Bars Physical Divider](assets/diagram1_stars_and_bars_physical_divider.svg)

### 💡 The Chocolate Bar Analogy
Imagine you have **7 identical chocolates** ($\bigstar$) that you want to distribute among **3 friends**: Alice ($X_1$), Bob ($X_2$), and Charlie ($X_3$).

You want to find how many ways you can solve:
$$X_1 + X_2 + X_3 = 7, \quad \text{where } X_1, X_2, X_3 \ge 0$$

Instead of thinking about numbers, lay all 7 chocolates in a straight line:
$$\bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar$$

Now, ask yourself: **How can you split a line into 3 parts?**
You don't need 3 dividers. **You only need 2 divider sticks ($|$)!**
* Everything to the left of Stick 1 goes to Alice ($X_1$).
* Everything between Stick 1 and Stick 2 goes to Bob ($X_2$).
* Everything to the right of Stick 2 goes to Charlie ($X_3$).

### 🔍 Looking at Diagram 1:
In **Case 1 of Diagram 1**, we place dividers at Slot 3 and Slot 7:
$$\bigstar \quad \bigstar \quad \mathbf{\Big|} \quad \bigstar \quad \bigstar \quad \bigstar \quad \mathbf{\Big|} \quad \bigstar \quad \bigstar$$
* Alice gets: **2**
* Bob gets: **3**
* Charlie gets: **2**
* Sum = $2 + 3 + 2 = 7$.

### 🤔 What if a friend gets ZERO? (Adjacent Dividers)
Look at **Case 2 of Diagram 1**. What happens if we put both divider sticks right next to each other at the very front?
$$\mathbf{\Big|} \quad \mathbf{\Big|} \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar \quad \bigstar$$
* Alice (before Stick 1) gets: **0**
* Bob (between Stick 1 & 2) gets: **0**
* Charlie (after Stick 2) gets: **7**
* Sum = $0 + 0 + 7 = 7$. It handles zero completely naturally!

### 📐 The Master Formula (Theorem 1)
How many total items are in our row?
* We have $N$ stars.
* We have $(K - 1)$ divider bars.
* Total slots in the line = $N + (K - 1)$.

Out of these $N + K - 1$ total positions, all we have to do is **pick $(K - 1)$ positions to place our dividers**:
$$\text{Number of Non-Negative Solutions } (X_i \ge 0) = \binom{N + K - 1}{K - 1}$$

For our 7 chocolates and 3 friends:
$$\binom{7 + 3 - 1}{3 - 1} = \binom{9}{2} = \frac{9 \times 8}{2 \times 1} = \mathbf{36 \text{ ways}}$$

---

## 2. Strictly Positive Solutions & Variable Shifts (Lower Bounds)

![Diagram 2: Variable Shift Pre-allocation](assets/diagram2_lower_bounds_variable_shift.svg)

### 💡 Theorem 2: What if Everyone Must Get at Least 1? ($X_i \ge 1$)
Suppose your friends say: *"Hey, no fair! Nobody should get zero chocolates. Everyone must get at least 1!"*

Here is the easiest way to think about it:
1. Walk up to Alice, Bob, and Charlie and **hand each of them 1 chocolate immediately**.
2. You started with $N = 7$ chocolates. You just handed out 3.
3. How many chocolates do you have left in your hands? $7 - 3 = 4$ chocolates!
4. Now, distribute those remaining 4 chocolates freely among the 3 friends with no restrictions ($Y_i \ge 0$):
   $$Y_1 + Y_2 + Y_3 = 4$$
   $$\binom{4 + 3 - 1}{3 - 1} = \binom{6}{2} = \frac{6 \times 5}{2 \times 1} = \mathbf{15 \text{ ways}}$$

Notice the general formula when each of the $K$ bins gets at least 1:
$$\binom{(N - K) + K - 1}{K - 1} = \binom{N - 1}{K - 1}$$

---

### 🚀 The Variable Shift Trick: Custom Lower Bounds ($X_i \ge L_i$)
Now look at **Diagram 2**. What if each person has their own custom minimum requirement?
> Problem: $X_1 + X_2 + X_3 = 10$, with minimums:
> * Alice needs at least 2 ($X_1 \ge 2$)
> * Bob needs at least 1 ($X_2 \ge 1$)
> * Charlie needs at least 3 ($X_3 \ge 3$)

### 👣 The 2-Step Mentor Strategy:
* **Step 1 (Pre-Pay the Minimums Upfront)**:
  * Hand 2 chocolates to Alice.
  * Hand 1 chocolate to Bob.
  * Hand 3 chocolates to Charlie.
  * Total chocolates paid upfront = $2 + 1 + 3 = 6$.
  * Remaining free chocolates = $10 - 6 = \mathbf{4}$.

* **Step 2 (Define Shifted Variables $Y_i = X_i - L_i \ge 0$)**:
  * Now each friend can receive zero or more additional chocolates!
  * Equation becomes: $Y_1 + Y_2 + Y_3 = 4$, where $Y_1, Y_2, Y_3 \ge 0$.
  * Apply standard Theorem 1:
    $$\binom{\text{Remaining} + K - 1}{K - 1} = \binom{4 + 3 - 1}{3 - 1} = \binom{6}{2} = \mathbf{15 \text{ ways}}!$$

> [!TIP]
> **Golden Rule of Lower Bounds**: Guaranteed minimums are simply pre-allocated upfront. Deduct the sum of all minimums from $N$, then run standard Stars & Bars on the leftover stars.

---

## 3. The Upper Bound Hazard: Bucket Capacity Overflow

![Diagram 3: The Upper Bound Hazard](assets/diagram3_counting_constraints_upper_bound_trap.svg)

Now comes the big question that trips up almost every candidate in technical interviews:

> *"What if variables also have **UPPER BOUNDS**? For example: $0 \le X_i \le 40$."*

### ⚠️ Why We CANNOT Simply "Shift" an Upper Bound
Look at the left side of **Diagram 3**:
* Lower bounds say: *"You MUST take at least 2."* (We can force this by handing them 2 items upfront).
* Upper bounds say: *"You CANNOT take more than 40."*

If you just run standard Stars & Bars on $X + Y + Z + W = 100$, the formula is completely blind to bucket sizes. It will happily assign:
$$X = 70, \quad Y = 10, \quad Z = 10, \quad W = 10$$
This is a massive **bucket capacity overflow**! Bin $X$ has spilled all over the floor because its ceiling was 40.

### 🕵️ The Detective Trick: "Complementary Cheater Counting"
Instead of trying to force variables to stay small, we do something brilliant:
1. First, **count EVERYTHING without any limits** (Universe $S_0$).
2. Then, **catch and subtract the cheaters**!

Who is a "cheater"? 
A variable is a cheater if it takes **41 or more items** ($X_i \ge 41$).

How do we count solutions where variable $X$ cheats?
Look at the right side of **Diagram 3**:
* Intentionally dump **41 items into Bin $X$ upfront**!
* How many items are left to distribute? $100 - 41 = 59$ items.
* Distribute those 59 items freely among all 4 bins:
  $$\binom{59 + 4 - 1}{4 - 1} = \binom{62}{3} = \mathbf{37,820 \text{ ways}}$$

Every single one of those 37,820 outcomes is guaranteed to have $X \ge 41$. We caught the cheater!

---

## 4. The Principle of Inclusion-Exclusion (PIE): Alternating Balance

![Diagram 4: Principle of Inclusion-Exclusion Venn](assets/diagram4_pie_inclusion_exclusion_venn.svg)

Now, here is the catch:
What if **both $X$ and $Y$ cheat at the same time**?
For example: $X = 45, Y = 45, Z = 5, W = 5$ (Sum = 100).

* When we subtract cheaters where $X \ge 41$, this outcome gets removed once.
* When we subtract cheaters where $Y \ge 41$, this outcome gets removed a **second time**!
* We removed it twice! We subtracted too much!

To fix this, we must **add back the double cheaters** ($X \ge 41 \text{ AND } Y \ge 41$).

This is the famous **Principle of Inclusion-Exclusion (PIE)**!
$$\text{Valid} = S_0 - S_1 + S_2 - S_3 + S_4$$

Look at **Diagram 4**:
* **$+ S_0$ (Level 0)**: Add everything with no restrictions.
* **$- S_1$ (Level 1)**: Subtract all cases where at least 1 variable violates its ceiling.
* **$+ S_2$ (Level 2)**: Add back all cases where at least 2 variables violate their ceilings (fixing double subtractions).
* **$- S_3$ (Level 3)**: Subtract all cases where at least 3 variables violate their ceilings (fixing triple additions).
* **$+ S_4$ (Level 4)**: Add back all 4 variables violating.

Look at the **Multiplier Cancellation Table** in Diagram 4. For any invalid outcome that violates $m$ constraints:
$$(1 - 1)^m = 0$$
Its net contribution is canceled out to **exactly 0**! Only solutions that violate $0$ constraints survive with a net multiplier of **1**. Pure mathematical magic!

---

## 5. Masterclass Problem: $X + Y + Z + W = 100$ ($0 \le X, Y, Z, W \le 40$)

![Diagram 5: Full Worked Trace for 100 with bounds 40](assets/diagram5_worked_masterclass_100_bound_40.svg)

Now let's put it all together and solve the exact problem you asked for, step-by-step:
$$X + Y + Z + W = 100, \quad \text{where } 0 \le X, Y, Z, W \le 40$$

Here $N = 100$, $K = 4$ variables, and the upper bound ceiling is $U = 40$.
A variable violates its ceiling if it gets:
$$\text{Violation Threshold} = U + 1 = \mathbf{41}$$

Let's compute each stage like a pro on our whiteboard:

---

### 🔹 Stage 0: Total Unconstrained Solutions ($S_0$)
No restrictions at all ($X, Y, Z, W \ge 0$).
* Formula: $\binom{N + K - 1}{K - 1} = \binom{100 + 4 - 1}{4 - 1} = \binom{103}{3}$
$$\binom{103}{3} = \frac{103 \times 102 \times 101}{3 \times 2 \times 1} = \frac{1,061,106}{6} = \mathbf{176,851}$$
* **Running Ledger: $+ 176,851$**

---

### 🔹 Stage 1: Single Violator ($S_1$)
At least 1 variable gets $\ge 41$.
1. **Choose which variable cheats**: Out of 4 variables, pick 1:
   $$\binom{4}{1} = 4 \text{ choices}$$
2. **Pre-allocate 41 to that variable**:
   $$\text{Remaining items} = 100 - 41 = 59$$
3. **Distribute remaining 59 items into 4 bins**:
   $$\binom{59 + 4 - 1}{4 - 1} = \binom{62}{3} = \frac{62 \times 61 \times 60}{6} = \mathbf{37,820}$$
4. **Total for $S_1$**:
   $$S_1 = 4 \times 37,820 = \mathbf{151,280}$$
* **Running Ledger: $176,851 - 151,280 = 25,571$**

---

### 🔹 Stage 2: Double Violators ($S_2$)
At least 2 variables get $\ge 41$ simultaneously.
1. **Choose which 2 variables cheat**: Out of 4 variables, pick 2:
   $$\binom{4}{2} = \frac{4 \times 3}{2} = 6 \text{ pairs}$$
2. **Pre-allocate 41 to both variables**:
   $$\text{Deduction} = 41 \times 2 = 82$$
   $$\text{Remaining items} = 100 - 82 = \mathbf{18}$$
3. **Distribute remaining 18 items into 4 bins**:
   $$\binom{18 + 4 - 1}{4 - 1} = \binom{21}{3} = \frac{21 \times 20 \times 19}{6} = \mathbf{1,330}$$
4. **Total for $S_2$**:
   $$S_2 = 6 \times 1,330 = \mathbf{7,980}$$
* **Running Ledger: $25,571 + 7,980 = 33,551$**

---

### 🔹 Stage 3: Triple Violators ($S_3$)
At least 3 variables get $\ge 41$ simultaneously.
* What is the minimum number of items needed for 3 variables to cheat?
  $$3 \times 41 = \mathbf{123}$$
* But we only have **100** items in total!
* $123 > 100$, which is physically impossible.
* Therefore:
  $$S_3 = \mathbf{0}$$

---

### 🔹 Stage 4: Quadruple Violators ($S_4$)
All 4 variables get $\ge 41$ simultaneously:
* Minimum items needed = $4 \times 41 = 164 > 100$.
* Therefore:
  $$S_4 = \mathbf{0}$$

---

### 🏆 Final Grand Total:
$$\text{Valid Solutions} = S_0 - S_1 + S_2 - S_3 + S_4$$
$$\text{Valid Solutions} = 176,851 - 151,280 + 7,980 - 0 + 0$$
$$\mathbf{\text{Valid Solutions} = 33,551}$$

Look at how clean that is! In just 3 quick arithmetic steps on a single sheet of paper, you solved a 4-variable constrained Diophantine system that would have required 64,000 iterations in code.

---

## 6. 30-Second Rapid Revision Flashcards

| # | Topic / Scenario | Visual Anchor | The Mental Formula | 30-Second Interview Delivery |
| :-: | :--- | :--- | :--- | :--- |
| **1** | **$N$ stars, $K$ bins ($X_i \ge 0$)** | 7 stars with 2 divider sticks | $\binom{N + K - 1}{K - 1}$ | *"Arranging $N$ stars and $K-1$ bars gives $N+K-1$ slots. Choose $K-1$ bar slots."* |
| **2** | **Everyone gets $\ge 1$ ($X_i \ge 1$)** | Hand 1 star to each bin upfront | $\binom{N - 1}{K - 1}$ | *"Pre-allocate 1 to all $K$ bins. Distribute remaining $N - K$ stars freely."* |
| **3** | **Custom Minimums ($X_i \ge L_i$)** | Pre-pay tickets at the entrance | $N' = N - \sum L_i \implies \binom{N' + K - 1}{K - 1}$ | *"Deduct the sum of all lower bounds from $N$. Run standard Stars & Bars on leftovers."* |
| **4** | **Upper Bounds ($X_i \le U_i$)** | Catching cheaters overflowing buckets | $\text{Violation} = X_i \ge U_i + 1$ | *"Invert the condition: give $U+1$ upfront to force a violation, then apply PIE."* |
| **5** | **Alternating PIE Ledger** | 4-set Venn diagram cancellations | $+S_0 - S_1 + S_2 - S_3 \dots$ | *"Universe minus singles, plus pairs, minus triplets. Multipliers cancel to 0."* |
| **6** | **$X+Y+Z+W=100, U=40$** | Ledger with 3 active terms | $176,851 - 151,280 + 7,980 = \mathbf{33,551}$ | *"Total $\binom{103}{3} - 4\binom{62}{3} + 6\binom{21}{3}$. Stops at stage 2 because $3 \times 41 > 100$."* |

---

## 7. Clean Production C++ Implementation

Here is the clean, self-contained C++ code implementing both the general bitmask PIE and the fast symmetric PIE solver. Notice that we adhere strictly to the rule: **no explicit `std::` prefixes anywhere**, using `using namespace std;` at the top!

```cpp
#include <iostream>
#include <vector>

using namespace std;

// Compute C(n, r) exactly using 64-bit integers
long long nCr(long long n, long long r) {
    if (r < 0 || r > n || n < 0) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n - r) r = n - r; // Symmetry optimization C(n, r) = C(n, n - r)
    long long res = 1;
    for (long long i = 1; i <= r; ++i) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

// Theorem 1: Non-negative integer solutions to x_1 + ... + x_k = n
long long starsAndBars(long long n, long long k) {
    if (n < 0 || k <= 0) return 0;
    return nCr(n + k - 1, k - 1);
}

/**
 * @brief Symmetric PIE solver when all variables share the same upper bound U
 * Runs in O(min(K, N / (U + 1))) time!
 */
long long solveSymmetricUpperBounds(long long n, long long k, long long u) {
    long long total = 0;
    for (int j = 0; j <= k; ++j) {
        long long deduction = (long long)j * (u + 1);
        if (n - deduction < 0) break; // Impossible to violate more bounds!

        long long ways = nCr(k, j) * starsAndBars(n - deduction, k);
        if (j % 2 == 0) {
            total += ways; // Add even terms: +S0, +S2, +S4...
        } else {
            total -= ways; // Subtract odd terms: -S1, -S3...
        }
    }
    return total;
}

/**
 * @brief General Bitmask PIE solver for arbitrary, non-identical upper bounds U_i
 * Runs in O(2^K * K) time.
 */
long long solveArbitraryUpperBoundsPIE(long long n, const vector<long long>& upperBounds) {
    int k = upperBounds.size();
    long long validCount = 0;
    int totalMasks = 1 << k; // 2^k subsets

    for (int mask = 0; mask < totalMasks; ++mask) {
        long long deduction = 0;
        int bitsSet = 0;

        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                deduction += (upperBounds[i] + 1); // Variable i cheats!
                bitsSet++;
            }
        }

        long long remaining = n - deduction;
        if (remaining < 0) continue;

        long long ways = starsAndBars(remaining, k);
        if (bitsSet % 2 == 0) {
            validCount += ways;
        } else {
            validCount -= ways;
        }
    }
    return validCount;
}

int main() {
    // Problem: X + Y + Z + W = 100, 0 <= X, Y, Z, W <= 40
    long long N = 100;
    long long K = 4;
    long long U = 40;

    long long resultSymmetric = solveSymmetricUpperBounds(N, K, U);
    cout << "Symmetric PIE Result: " << resultSymmetric << " (Expected: 33551)" << endl;

    vector<long long> bounds = {40, 40, 40, 40};
    long long resultBitmask = solveArbitraryUpperBoundsPIE(N, bounds);
    cout << "Bitmask PIE Result:   " << resultBitmask << " (Expected: 33551)" << endl;

    return 0;
}
```
