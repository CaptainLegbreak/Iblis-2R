
## 2r-8hy5 (claude), 2026-12-22 18:27:32Z

# 1403D49D0 not matched (332 vs 341)

Spawns a monster through 0x14042FF30 (SpawnArgs_140430680 as in 0x140430750: flags | 0x140, value -1); when x and y
are both 0 it first asks 0x14035FAB0 for a spot (&x, &y, mode), returning null if none; without an owner a failed
spawn is retried with value 5; the result is registered with 0x1403D4440. Logic in work/1403D49D0/candidate.cpp
(x/y copied into locals, which gives the original's early register loads).

Left: the original spills the owner (r8) to its home slot at entry and reloads it after 0x14035FAB0, keeping x, y,
id, game and room in r14/rdi/rbx/r12/r13, and only saves rsi/r15 after the early return (shrink-wrapped). Ours keeps
the owner in rbx and saves differently. Tried: owner as a by-value struct, taking its address via memcpy.
