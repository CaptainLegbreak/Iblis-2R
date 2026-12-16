
## 2r-8hpw (claude), 2026-12-16 20:49:11

# 0x14066E050: panel frame select and position

Logic is settled (candidate.cpp): frame index = override (+0x6F4) when >= 0, else default (+0x6E8), stored at
+0x610; the 16-byte frame at +0x708 (override) or +0x6F8 (default) copied to +0x61C (a ternary of the two structs
gives the original's `sar rax,63; and rax,-16` select); its float at +0x0C to +0x614 (separate branch);
position +0x788 = base (+0x950) + offset (+0x948, only when frame == +0x6EC) + shift (+0x9C0).

Remaining 3 bytes: the original starts with `mov rdx,rcx` and keeps the panel in rdx, the index in rcx, the frame
in r8; the tail is x in r8, shift.x r9, shift.y ecx, y eax. Reading the shift into locals between base.x and
base.y (candidate.cpp) gives the original's load order and branch placement, but then MSVC keeps the panel in rcx.
Without the shift locals the prologue matches (`mov rdx,rcx; movsxd rcx`) but the tail is scheduled differently.
Tried: frame as a local, Point temporaries and operator+, inline helpers for either half, y-first orders,
pointer ternary, if/else for the float.
