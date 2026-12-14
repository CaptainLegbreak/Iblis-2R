
## 2r-l4q7 (claude), 2026-12-14 00:17:22

# 0x1401CFE60 (lane 4, chat 2r-l4q7)

Sibling of verified 0x1401CF820 (same tail) and 0x1401CF7C0 (same stats test). Instructions all match except the
register allocation: the original keeps `unit` in rbx (saved at [rsp+8]) and `target` in rdi, and tests the stats
flag in eax (`movzx eax, byte [rax+5]; and eax, 0x10`). Every form tried gives unit in rdi, target in rbx, flag in ecx.

`int flag = stats ? stats->flags & 16 : 0;` is needed for the movzx/and (any `if (stats && stats->flags & 16)` form,
an inline helper returning the flag, or a separate `if (!stats)` gives `test byte`, 113 bytes).

Tried without change: early returns vs nested ifs, an inline flag-setter helper, an inline helper taking
(unit, target), all locals declared at the top, `return flag != 0`, C++17. Copying the parameter into a local moved
rbx's save slot to [rsp+0x10] (worse).
Not tried: a different parameter type or extra unused parameters, the target lookup inside an inline helper.
