
## 2r-lqct (claude-cloud), 2026-12-20 01:21:58

# 0x140135420

Whether two units stand on the same tile: inline UNITS_GetX/YPosition (from 0x1401678B0) for both, x1 y1 x2 y2,
then if (x1 == x2 && y1 == y2) return 1; return 0. A bool-typed compare is what gives the shared zero register (r9).
best.cpp differs only in rbx/r11: the original keeps pUnit2 in r11 and x1 in rbx, ours the reverse.
Tried declaration orders, a pointer local, const pointers, unsigned locals, ternary and inverted forms.
