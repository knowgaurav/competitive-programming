---
type: support
title: Multiples of 3 and 5 — Notes
parent_problem: '[[topics/mathematics/combinatorics/multiples-of-3-and-5/problem]]'
topic: maths
---

[Multiples of 3 and 5](problem.md) · [Study home](../../../../Study_Home.md)

Absolutely! Let's break down **why** the formula for the **sum of multiples** works using the concept of an arithmetic progression (AP) and a real example. This will help you build deep intuition for it.

---

## 📘 What’s an Arithmetic Progression?

An **arithmetic progression (AP)** is a sequence where each term increases by a fixed amount.
Example:

$$
3, 6, 9, 12, 15, ...
$$

This is an AP of **multiples of 3** where:

- First term $a = 3$
- Common difference $d = 3$
- Last term $\leq n$

---

## 📚 Sum of AP Formula

If an AP has:

- First term $a$
- Last term $l$
- Total number of terms $k$

Then the sum is:

$$
S = \frac{k}{2}(a + l)
$$

Or, equivalently, if the difference between terms is constant:

$$
S = \frac{k(k+1)}{2} \cdot x
$$

Where:

- $x$ is the multiple (e.g. 3, 5, etc.)
- $k = \left\lfloor \frac{n - 1}{x} \right\rfloor$ is how many multiples of `x` exist below `n`.

---

## 🔍 Example: Sum of multiples of 3 less than 20

We want to find the sum of all numbers less than 20 that are divisible by 3.

Multiples of 3 < 20:

```
3, 6, 9, 12, 15, 18
```

That's:

- 6 terms
- Last term: 18

Manually:

$$
3 + 6 + 9 + 12 + 15 + 18 = 63
$$

Now use formula:

- $x = 3$
- $k = \left\lfloor \frac{19}{3} \right\rfloor = 6$

Apply the formula:

$$
\text{Sum} = x \cdot \frac{k(k + 1)}{2} = 3 \cdot \frac{6 \cdot 7}{2} = 3 \cdot 21 = 63
$$

✅ Matches the manual sum!

---

## 🧠 Why This Works

Let’s list the actual terms:

$$
3 \cdot 1, 3 \cdot 2, 3 \cdot 3, ..., 3 \cdot k
$$

So:

$$
\text{Sum} = 3 \cdot (1 + 2 + 3 + \dots + k)
$$

And we know:

$$
1 + 2 + \dots + k = \frac{k(k + 1)}{2}
$$

So:

$$
\text{Sum} = 3 \cdot \frac{k(k + 1)}{2}
$$

That's the reasoning behind the formula:

$$
x \cdot \frac{k(k + 1)}{2}
$$

---

Let me know if you'd like a diagram or visual of how this builds up!

Great question! Let's break this down.

You're solving the classic **"Multiples of 3 and 5"** problem — calculating the sum of all numbers less than `n` that are divisible by 3 or 5.

Your code uses **three loops**:

- One for all multiples of 3 up to `n`
- One for all multiples of 5 up to `n`
- One for all multiples of 15 up to `n` (to subtract overlaps)

### ⚠️ Why It Gives TLE?

The issue is that for **large values of `n`**, each `solve(n)` call is doing **O(n)** work:

- If `n = 10^9`, you'll have \~333M iterations just in the first loop.

If your test cases include large `n`, this becomes very slow.

---

## ✅ Optimal Solution (No Loops)

You can **calculate the sum of multiples directly** using the formula for the sum of an arithmetic progression:

$$
\text{Sum of multiples of } x \text{ less than } n = x \cdot \frac{k(k+1)}{2}
$$

Where:

- $k = \left\lfloor \frac{n-1}{x} \right\rfloor$

---

### ✅ Optimized `solve` Function

```cpp
long long int sumMultiples(int x, int n) {
    long long int k = (n - 1) / x;
    return x * k * (k + 1) / 2;
}

long long int solve(int n){
    return sumMultiples(3, n) + sumMultiples(5, n) - sumMultiples(15, n);
}
```

This version runs in **O(1)** time, avoiding TLE even for huge `n`.

---

Let me know if you'd like the full optimized code.
