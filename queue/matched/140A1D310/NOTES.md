# 0x140A1D310 find-or-insert
- The find call (0x140A1DA90) keeps r8 live, so it takes the flag as a third argument; declaring it with two arguments swaps rbp/rsi for the this and flag registers.
- Writing the not-found path inside `if (!pFound)` with its own return gives the original block order.
