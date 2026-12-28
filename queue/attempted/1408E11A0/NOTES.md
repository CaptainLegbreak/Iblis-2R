
## 2d-9rotw (claude), 2026-12-28 02:06:07Z

# 1408E11A0 notes

Best distance 11 bytes (same 108-byte size? no, 11 diff with frame 0x20 vs original 0x30). Remaining diffs: frame 0x30 vs 0x20; original has `shr eax,0x1f; xor al,1`, ours gives `not eax; shr eax,0x1f` or `test eax,eax; setns al`.
Tried signed/unsigned state compares, bool return forms, align16 local, entry by value, bitfield state. Dropped-buffer helper (`char aBuffer[16]; aBuffer[n&15]=0`) gave frame 0x30 but prologue `mov [rsp+0x20],rbx` and nId at `[rsp+0x20]`, 111 bytes.
Sibling attempts 1408E0E50/1408E0B70 have the same family blocker. Open callees 140E81590/140E81680.
