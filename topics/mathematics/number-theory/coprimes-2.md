Sure—let me unpack the idea step by step and show how it connects to what you sketched:

1. **What we need**
   We want all $1\le k\le M$ such that for every input $A_i$, $\gcd(k, A_i)=1$. Equivalently:

   > _“No prime divisor of any $A_i$ may divide $k$.”_

2. **Your high-level thought**

   > “Iterate $k$ from 1 to $M$, factor $k$, and if any of its prime factors appears among the factors of the $A_i$, reject $k$.”

   That absolutely works, but costs up to $O(M\sqrt{M})$ in the worst case (because you’d be factoring each $k$ up to $\sqrt{k}$), which is too big for $M$ up to $10^5$.

3. **The sieve trick**
   Instead of factoring each $k$ individually, we:

   - **Step A: Gather the “bad” primes.**
     Factor each $A_i$ once (using a precomputed smallest-prime-factor table up to $\max A_i$). As we factor, we mark each distinct prime $p$ that divides _some_ $A_i$ in a boolean array `bad[p] = true`.

     - Cost: $O(\max A\log\log\max A)$ to build the SPF table, plus $O\bigl(\sum\log A_i\bigr)$ to factor all $A_i$.

   - **Step B: Sieve out all multiples of those bad primes from $[1\ldots M]$.**
     We create an array `ok[1..M]` initialized to `true`. Then for each prime $p$ with `bad[p]`, we run:

     ```cpp
     for(int j = p; j <= M; j += p)
       ok[j] = false;
     ```

     That marks every $k$ divisible by any bad prime as invalid. By the time we finish, `ok[k]` is `true` exactly when no bad prime divides $k$, i.e. $\gcd(k,A_i)=1$ for all $i$.

   - **Step C: Collect answers.**
     Simply output all $k$ with `ok[k] == true`.

4. **Why it’s fast**

   - Instead of factoring each $k$ separately, we “spread out” the cost: each bad prime $p$ only costs $\lfloor M/p\rfloor$ marks, and $\sum_{p\le P}M/p = M(\log\log P + O(1))$.
   - Total complexity is roughly

     $$
       O\bigl(\max A\log\log\max A + N\log A + M\log\log\max A\bigr),
     $$

     comfortably within limits for $N,M,A_i\le10^5$.

---

**In short:**

- You said “for each $k$, check its prime factors against those in the $A_i$”.
- We instead **invert** that: first find _all_ primes that appear in any $A_i$, then “sieve out” all $k$’s multiples of those primes in one go.

This avoids repeatedly factoring each $k$ and brings the total work down to about $O((N+M)\log\log\max A)$, which is fast enough for $10^5$.
