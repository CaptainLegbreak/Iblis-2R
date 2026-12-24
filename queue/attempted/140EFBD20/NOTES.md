
## 2r-pty9 (claude), 2026-12-19 22:45:00

# 0x140EFBD20

"Annotations" node creator (0xD8 bytes, kind 0x80000013): base vtable, owner context and its root, then a body at +0x40 with two 8-byte elements built by 0x140772850 in a count-down loop, tail storage written through a local pointer (that part now matches), and +0x88 set to g_141D1FDF0; registered with 0x14077BC90. 331 of 332 bytes: the original keeps the body in r14 and the loop pointer/count in rsi/rbp, ours uses rsi for the body (the one-byte gap is the missing REX on [rsi] stores). Same residue as 140E83BE0 and the 0x140ED8DA0 family. Tried index, pointer and vector-iterator loops.
