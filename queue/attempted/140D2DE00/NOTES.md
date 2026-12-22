
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:55:55Z

# 0x140D2DE00 (lane 2, 2r-s48u)
Optional make_shared of an event from a source (only when the source's +0x50 flag is set): control block (counts
1/1, vtable 0x1417320F0) with the event in place (vtable 0x14179D550, target from the source's vtable +0x58,
kind +0x16C, optional text copied with 0x14008DF30 when the source's +0x198 flag is set).
Best: 18 bytes differ, only the order of the three result stores at the end: the original stores the has-value
flag, then the object pointer, then the control block (restoring rbx after); ours stores the control block first.
The source order of those three assignments makes no difference. Constructing the event from the source inside
the block (explicit constructor call, no null check) was needed to get the rest right.
