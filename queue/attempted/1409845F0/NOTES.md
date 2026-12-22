
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:49:53Z

# 0x1409842A0 and twin 0x1409845F0 (lane 2, 2r-s48u)
For every input pair, writes !lookup(config+0xC0, pair.second, pair.first, value) where value comes from the
channel slice 0x140984890 picked by id g_141E53590 (default g_141D38140 when 0 or not found); lookup is
0x140984DC0 (twin: 0x140984950). Logic matches (220 vs 219).
Differences are register allocation only: the original keeps pResults/config/pPairs in r14/r15/rdi (pushes) and
saves rbx/rbp/rsi lazily; ours uses rbx/rsi/rdi home-slot saves. Tried the id comparison both ways round.
