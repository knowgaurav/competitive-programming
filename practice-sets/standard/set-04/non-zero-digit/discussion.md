---
type: support
title: Non Zero Digit — Discussion
parent_problem: '[[practice-sets/standard/set-04/non-zero-digit/problem]]'
topic: maths
---

# Rightmost Non-Zero Digit of an Array Product

[Non Zero Digit](problem.md) · [Study home](../../../../Study_Home.md)

| | |
|---|---|
| **Source** | Unknown |
| **Difficulty** | Unknown |
| **Pattern** | Factor counting and modular arithmetic |
| **Time** | $O\left(\sum_{i=1}^{N}\log A_i\right)$ |
| **Space** | $O(1)$ |
| **Discussion status** | Approach understood; no C++14 implementation reached |

## Problem Restatement

Given an array $A$ of $N$ non-negative integers, consider the product of all its elements. Find the rightmost digit of that product that is not zero, if such a digit exists.

Sample input:

```text
4
3 23 30 45
```

The product is:

$$
3\times23\times30\times45=279450
$$

After ignoring the trailing zero, the rightmost non-zero digit is $5$.

## Constraints and Expected Complexity

The exact constraints were not provided. Constructing the complete product is unsafe because it may become too large for standard integer types.

Processing each element by repeatedly removing its factors of $2$ and $5$ takes at most $O(\log A_i)$ divisions. Across the array, this gives:

$$
O\left(\sum_{i=1}^{N}\log A_i\right)
$$

If array values are bounded by a common maximum $M$, this can also be written as $O(N\log M)$.

## Brute Force

A direct approach would multiply all elements and then repeatedly divide the product by $10$ while its last digit is zero.

This is not reliable with fixed-width integers because the product can overflow before the trailing zeros are removed. Reducing the running product modulo $10$ does not fix this because it permanently loses all information once the running last digit becomes zero.

## Key Observation

A trailing zero is created by a factor of $10$:

$$
10=2\times5
$$

Therefore, count all factors of $2$ and $5$ separately. Remove these factors from every non-zero array element and multiply only the remaining part modulo $10$.

If the total counts are $c_2$ and $c_5$, then

$$
\min(c_2,c_5)
$$

pairs create trailing zeros. After cancelling those pairs, multiply the unmatched powers of $2$ or $5$ back into the running result modulo $10$.

Every remaining part is indivisible by both $2$ and $5$, so it cannot itself introduce another factor of $10$.

## Algorithm

For every non-zero value $x$:

1. Repeatedly divide $x$ by $2$ and increment $c_2$.
2. Repeatedly divide $x$ by $5$ and increment $c_5$.
3. Multiply the remaining value into `answer`, keeping only `answer % 10`.
4. Cancel $\min(c_2,c_5)$ matched pairs.
5. Multiply the unmatched factors of $2$ or $5$ into `answer`, modulo $10$.

If any array element is zero, the complete product is zero and has no non-zero digit. The required output value for this case was not specified in the discussion.

## Correctness Intuition

Removing one matched pair of factors $2$ and $5$ removes exactly one trailing zero from the product. Removing all such pairs therefore removes every trailing zero.

The factors not belonging to those pairs still determine the rightmost non-zero digit. Multiplication modulo $10$ preserves the last digit of their product, so multiplying the remaining factors modulo $10$ produces the required digit.

## Dry Run

For $A=[3,23,30,45]$:

| value | factors removed | remaining part | $c_2$ | $c_5$ | running answer mod $10$ |
|---:|---|---:|---:|---:|---:|
| $3$ | none | $3$ | $0$ | $0$ | $3$ |
| $23$ | none | $23$ | $0$ | $0$ | $3\times23\bmod10=9$ |
| $30$ | one $2$, one $5$ | $3$ | $1$ | $1$ | $9\times3\bmod10=7$ |
| $45$ | one $5$ | $9$ | $1$ | $2$ | $7\times9\bmod10=3$ |

Cancel one $(2,5)$ pair. This leaves one unmatched factor of $5$:

$$
3\times5\bmod10=5
$$

Thus, the rightmost non-zero digit is $5$.

## Complexity

For each $A_i$, repeated division by $2$ and $5$ performs at most $O(\log A_i)$ operations. Therefore:

$$
\sum_{i=1}^{N}O(\log A_i)
=O\left(\sum_{i=1}^{N}\log A_i\right)
$$

Only the two factor counts and the running last digit are stored, so the auxiliary space is $O(1)$.

## Integer Overflow

The full product should never be constructed. The running product is reduced modulo $10$ after each multiplication.

The factor counters may need `long long` if $N$ or the array values can be very large. Exact constraints are required to determine whether `int` is sufficient.

## Edge Cases

- Any element is $0$: the complete product is $0$, so no non-zero digit exists. The required sentinel or output text is unresolved.
- Every element is $1$: the answer is $1$.
- The product contains no factor pair $(2,5)$: there are no trailing zeros.
- More factors of $2$ than $5$: multiply back the unmatched power of $2$.
- More factors of $5$ than $2$: multiply back the unmatched power of $5$.
- A single non-zero element: return its rightmost non-zero digit after removing its trailing zeros.

## Common Mistakes

- Constructing the complete product and causing integer overflow.
- Keeping only the running product modulo $10$ before accounting for trailing zeros.
- Counting only one factor of $2$ or $5$ from a number instead of removing all occurrences.
- Forgetting to multiply unmatched factors of $2$ or $5$ back into the answer.
- Treating an input zero like an ordinary factor.

## Doubts Raised and Their Answers

### 1. How can the last non-zero digit be found after counting pairs of $2$ and $5$?

Remove every factor of $2$ and $5$ from the input values while counting them. Multiply the remaining parts modulo $10$. Cancel an equal number of $2$s and $5$s, because those pairs correspond to trailing zeros, and then multiply the unmatched factors back modulo $10$.

For the sample, the remaining parts contribute $3$ modulo $10$. There is one unmatched factor of $5$, so:

$$
3\times5\bmod10=5
$$

### 2. Why not simply take modulo $10$ throughout without removing factors of $2$ and $5$?

Modulo $10$ loses the needed information as soon as a trailing zero appears. For example:

$$
20\times3=60
$$

Reducing throughout gives:

$$
20\bmod10=0
$$

and then:

$$
0\times3\bmod10=0
$$

However, the rightmost non-zero digit of $60$ is $6$. Once the state becomes zero modulo $10$, modulo arithmetic alone cannot recover the digit before the trailing zero. Separating factors of $2$ and $5$ prevents this information loss.

## Summary

- Each matched factor pair $(2,5)$ creates one trailing zero.
- Remove and count all $2$s and $5$s before multiplying modulo $10$.
- Cancel matched pairs and multiply unmatched factors back.
- Do not construct the complete product.
- The behavior and output format when the product is zero remain unresolved because they were not provided.
