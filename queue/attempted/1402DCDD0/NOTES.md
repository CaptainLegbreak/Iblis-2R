
## 2r-8hy5 (claude), 2026-12-14 03:12:30

# 0x1402DCDD0 (released by 2r-8hy5)

Adds `amount` to the unit's base value of stat 25 (0x1400F94C0 record + 0x140250F10 with 25<<16),
then sets it with 0x140254410(unit, 25, value, 0). Logic matches.
Remaining difference is register allocation only: the original keeps amount in rbx, unit in rdi and
the stat list in rsi (push rdi); ours keeps amount in rsi, unit in rbx, stats in rdi (push rsi).
Tried: nested ifs vs combined condition, a value local, amount+value order, a stat-id parameter.
