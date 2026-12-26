---
type: support
title: Exponentiation CSES — Notes
parent_problem: '[[topics/mathematics/number-theory/exponentiation-cses/problem]]'
topic: maths
---

[Exponentiation CSES](problem.md) · [Study home](../../../../Study_Home.md)

### **Why Can We Reduce the Exponent Modulo \( P-1 \)?**

This comes directly from **Fermat’s Little Theorem**, which states:

\[
A^{P-1} \equiv 1 \pmod{P}
\]

for any integer \( A \) such that \( A \not\equiv 0 \pmod{P} \), and where \( P \) is a prime.

#### **Key Idea**

If we are computing \( A^{B^C} \mod P \), the exponent \( B^C \) can be extremely large. Instead of working with this huge number directly, we take advantage of Fermat's theorem:

- Since \( A^{P-1} \equiv 1 \pmod{P} \), any exponent can be reduced **modulo \( P-1 \)**.
- This means that for any exponent \( X \):

  \[
  A^X \equiv A^{(X \mod (P-1))} \pmod{P}
  \]

Thus, instead of computing:

\[
A^{B^C} \mod P
\]

we can compute:

\[
Z = B^C \mod (P-1)
\]

and then:

\[
A^Z \mod P
\]

---

### **How Does This Work?**

Let’s break it down:

1. **Property of Modular Exponentiation:**  
   If \( A^{P-1} \equiv 1 \pmod{P} \), then raising it to any integer multiple of \( P-1 \) gives:

   \[
   A^{k(P-1)} \equiv 1^k \equiv 1 \pmod{P}
   \]

2. **Exponent Reduction:**  
   Suppose \( B^C \) can be written as:

   \[
   B^C = X (P-1) + Y
   \]

   where \( Y = B^C \mod (P-1) \).

   Then:

   \[
   A^{B^C} = A^{X(P-1) + Y}
   \]

   Since \( A^{P-1} \equiv 1 \pmod{P} \), we substitute:

   \[
   A^{X(P-1) + Y} = (A^{P-1})^X \times A^Y
   \]

   \[
   \equiv 1^X \times A^Y \equiv A^Y \pmod{P}
   \]

   This means:

   \[
   A^{B^C} \equiv A^Z \pmod{P}
   \]

   where:

   \[
   Z = B^C \mod (P-1)
   \]

---

### **Example Calculation**

Let’s take:

- \( A = 3 \)
- \( B = 5 \)
- \( C = 7 \)
- \( P = 11 \) (a prime)

#### **Step 1: Compute \( Z \)**

We need:

\[
Z = B^C \mod (P-1) = 5^7 \mod 10
\]

Compute \( 5^7 \mod 10 \):

\[
5^2 = 25 \equiv 5 \mod 10
\]

\[
5^3 = 5 \times 5 = 125 \equiv 5 \mod 10
\]

Since every power of 5 cycles to 5 in mod 10:

\[
5^7 \equiv 5 \mod 10
\]

Thus, \( Z = 5 \).

#### **Step 2: Compute \( A^Z \mod P \)**

Now compute:

\[
3^5 \mod 11
\]

\[
3^5 = 243
\]

\[
243 \mod 11 = 1
\]

Thus, the final result is:

\[
A^{(B^C)} \mod P = 1
\]

---

### **Summary**

- Fermat’s theorem allows us to reduce the exponent **modulo \( P-1 \)** because \( A^{P-1} \equiv 1 \mod P \).
- This makes computation much faster because instead of handling huge numbers like \( B^C \), we only work with **\( Z = B^C \mod (P-1) \)**.
- Once we have \( Z \), we simply compute \( A^Z \mod P \) using **fast modular exponentiation**.

Would you like a Python function to implement this? 🚀
