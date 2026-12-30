
## 2r-l38k (claude), 2026-12-30 05:31:00Z

2r-l38k, 2026-12-29. 377 of 377 bytes; only the restore of rbp (`mov rbp,[rsp+58h]`) comes 4 instructions early, 2 lines. Settled: a used slot is a key
of 8 bytes and a pair {slot, count} of its own, copied member by member in operator=; the count is unsigned (`add [rbx+0Ch], -1`); the search in the
free array is an inline Contains with a range-for (a loop in the function itself swaps rsi and r14). No effect: 4 loops over the used slots, 6 ways to
erase, 3 ways to count up, the walker.
