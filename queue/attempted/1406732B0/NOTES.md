
## 2r-8hpw (claude), 2026-12-21 12:27:04Z

# 0x1406732B0

Panel widget constructor (vtable 0x14173F088): base widget constructor 0x140666EE0 (name, owner), then an inline
16-byte string at 0x88, a 0x258-byte style copied from 0x141A883D0, {int, string} at 0x308, a string at 0x338, five
{bool, int index 0..4, string} entries at 0x360, a {bool, int 5, int 0x100, string} entry at 0x450, four strings at
0x488 built by calling 0x14005EF60 (so the single strings must use an inline twin of that constructor), then zeroed
ints at 0x528..0x548 and pPanel at 0x550, which ends up as the first owner whose type chain (GetType slot 11,
base at +0x10) contains the Panel type 0x14066E1E0 (same loop as verified 0x140689120).

The zero stores at 0x528..0x548 reproduce exactly with: int at 0x528; a two-int struct value-initialised at 0x52C
(qword store); a four-int struct with default member initialisers on its last three ints value-initialised at
0x534 (xmm memset plus the 0x538/0x540 stores); ints at 0x544/0x548; pPanel set to null before the int at 0x548.

Best is 17 bytes off: the original loads pOwner (`mov rbx,[rdi+0x30]`) just before the 0x538 store; ours loads it
after the 0x540 store. Moving the read earlier in the source (after the point or bounds init), an inline
FindPanel helper and reordering the last stores did not move it. A real class constructor puts the vtable store
last (worse).
