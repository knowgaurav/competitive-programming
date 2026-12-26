---
type: support
title: Random Teams — Notes
parent_problem: '[[topics/mathematics/combinatorics/random-teams/problem]]'
topic: maths
---

# 🤝 Minimum and Maximum Number of Friend Pairs - Notes

[Random Teams](problem.md) · [Study home](../../../../Study_Home.md)

## 📘 Problem Statement

Given `n` participants split into `m` teams such that:

- Each team has **at least one** member.
- All **pairs of participants in the same team** become friends.

You must calculate:

- **Minimum** number of total friend pairs
- **Maximum** number of total friend pairs

A team of size `k` forms:

$$
\binom{k}{2} = \frac{k(k - 1)}{2}
$$

pairs.

---

## 🧠 Key Concepts

### ✅ Maximum Pairs

- To maximize friend pairs:

  - Put `m - 1` teams with **1 person each**
  - Put remaining `n - (m - 1)` in **one large team**

- Only the large team contributes pairs.

$$
\text{maxPairs} = \binom{n - m + 1}{2} = \frac{(n - m + 1)(n - m)}{2}
$$

---

### ✅ Minimum Pairs

- To minimize friend pairs:

  - Distribute people **as evenly as possible**

- Let:

  - `q = n / m` (integer division)
  - `r = n % m` (remainder)

Then:

- `r` teams have size `q + 1`
- `m - r` teams have size `q`

$$
\text{minPairs} = r \cdot \binom{q + 1}{2} + (m - r) \cdot \binom{q}{2}
$$

Expanded:

$$
= \frac{r(q+1)q}{2} + \frac{(m - r)q(q - 1)}{2}
$$

---

## 🔍 Intuition Behind Minimum Distribution

- The function $\binom{k}{2}$ is **quadratic** and **convex**.
- Larger teams produce exponentially more pairs.
- Distributing people evenly **minimizes** the sum of such convex functions.

### Optimization Principle

> For a fixed sum `n`, the sum of squares $\sum x_i^2$ is minimized when all `x_i` are as equal as possible.

Since:

$$
\binom{x}{2} = \frac{x^2 - x}{2}
$$

The total number of friend-pairs is roughly proportional to the **sum of squares**, so minimizing that minimizes total pairs.

---

## 🧪 Test Case to Try

```txt
n = 13, m = 5
```

Try computing:

- Maximum friend pairs
- Minimum friend pairs
  ...using the formulas above.

---

## 📝 Summary of Formulas

### Minimum:

```math
q = n // m
r = n % m
minPairs = (r * (q+1) * q + (m - r) * q * (q - 1)) / 2
```

### Maximum:

```math
maxPairs = ((n - m + 1) * (n - m)) / 2
```
