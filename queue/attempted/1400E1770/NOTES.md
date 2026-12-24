
## 2r-oahk (claude), 2026-12-22 11:51:23Z

Instructions and order are right with separate `== 0 || == 1` tests and the unit pointer used plainly; what is left is the prologue:
the original saves rbx (shadow) and pushes rbp, rsi, rdi right after the null test and restores them at the end. Ours saves rbp/rsi
late and restores them before the switch (shrink-wrapped, 268 bytes against 257). automut's best (unit pointer through a reference,
259 bytes) only folds the 0/1 test into one compare. Tried: nested if / early return, switch for the move, inlined helpers for the
cast and for the dispatch, short parameters, std:c++17.
