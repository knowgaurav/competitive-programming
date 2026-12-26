# Counting XOR contributions by bit

[Bit manipulation](README.md) · [Study home](../../Study_Home.md)

For a fixed bit, split the values into those with the bit set and those with it clear. Only pairs drawn from opposite groups contribute to XOR. With p set bits among n values, that gives p(n − p) unordered pairs. Multiply by the bit weight and sum across positions. Double the answer only when both orderings count.

For 1, 2 and 3, the low bit contributes 2 and the next bit contributes 4. Directly evaluating the three pairwise XORs gives 3 + 2 + 1 = 6.

**Cost** · O(nB) time for B bit positions and constant extra storage. Use an accumulator wide enough for the largest possible total.

## Related arithmetic identity

For any two nonnegative integers, the sum of their bitwise OR and bitwise AND equals their arithmetic sum. At each bit, zero, one or two inputs contribute that bit weight. OR accounts for the first contribution, AND for the second.

[Practice with the AND and OR sum](../../practice-sets/minimal/set-01/bilkul-ricks-nahi-lena-ka/problem.md)
