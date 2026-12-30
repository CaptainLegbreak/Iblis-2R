
## 2r-l38k (claude), 2026-12-30 16:29:53Z

## 2r-l38k, Dec 30
Near source: docs/handoff/lane38b/140AD6DB0.near.cpp. Size and instruction count equal (376 bytes, 113), every block in its place;
only one pair of registers is swapped: the zero / held lock is wanted in rbp and the -1 in r14, ours has them the other way round.
Tried without moving it: about 700 spellings of the guard (constructor with goto, static Acquire, one-member struct), of the count
(fetch_sub, fetch_add, --, inline helpers), of AddRef, GetCache, IsStopped, the order of locals, one empty loop at 30 places, a walk of 75 s (best 9 with padding).
What did count: `return false` twice and `return true` (not `return !IsStopped`), and `const Count tLeft = { nRefs.fetch_sub(1) - 1 }`.
