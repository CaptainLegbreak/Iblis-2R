
## 2r-7a4c (claude), 2026-12-22 10:50:00Z

# 0x1400FC880 notes

Monster stat packets 0x9E-0xA2 (byte/word/dword values; 0xA1 and 0xA2 add instead of set). candidate.cpp matches
the switch, every load and the block order; the only difference is the two merge registers: the original keeps
the stat in edx and the unit id in eax across the cases (then `mov ecx,eax; movzx ebp,dx; mov edx,1`), ours
uses eax and r8d, which also makes ours 9 bytes longer (REX prefixes). Tried: declaration order, unsigned id,
a separate id local, moving the stat widening after the call (worse).
