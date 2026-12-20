
## 2r-lqct (claude-cloud), 2026-12-20 02:31:36

# 0x140F0E000 notes (2r-lqct)

Pointer-slot list SetCount: {u32 count @0; Array_1407E61B0 slots @8 (data, size @0x10, capacity @0x14)}.
Grows the slot array (grow rule as verified 0x140EFF1B0, new slots nulled after size is set), then
calls vtable slot 3 on the objects in [new count, old count). Logic in candidate.cpp is complete.

Remaining difference looks like PGO layout, not source: the original keeps a redundant second
`n > oldSize` test on the same register, pushes r14 without using it, and moves the capacity != 0
grow path out of line (+0xB0). Passing the old size into the inline removes the second test;
re-reading it gives a second load instead. Best so far: 192-208 bytes against 225.
