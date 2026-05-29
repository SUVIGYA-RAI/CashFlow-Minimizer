# Cash Flow Minimizer

## Problem

Given a list of debts:

Person A owes Person B amount X

determine the minimum number of transactions required to settle all balances.

---

## Idea

Instead of executing every debt directly:

1. Compute net balance of every person.
2. Negative balance => needs to pay.
3. Positive balance => needs to receive.
4. Use DFS + Backtracking to settle balances optimally.

---

## Example

Input:

Tom -> Jerry 1000
Jerry -> Spike 1000
Spike -> Tom 500

Net Balances:

Tom   = -500
Jerry = 0
Spike = +500

Output:

Tom -> Spike 500

---

## Algorithm

1. Build net balance map.
2. Remove zero balances.
3. Recursively match opposite-sign balances.
4. Minimize transaction count.
5. Reconstruct settlement path.

---

## Complexity

Let m be the number of people with non-zero balances.

Time Complexity:

O(m!)

Space Complexity:

O(m)

This guarantees the minimum number of transactions.