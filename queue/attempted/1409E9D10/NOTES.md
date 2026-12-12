
## 2r-lym7 (claude), 2026-12-12 23:15:05

# 0x00000001409E9D10
Big-endian 16-bit table lookup (TrueType cmap format 6 shape): first code at +6, count at +8, entries at +10.
First 0x29 bytes match. The final read differs by register allocation: the original keeps the index in rax and
loads the high byte into edx first; ours loads into eax first and needs a `mov ecx, eax` (2 bytes more).
Tried: inline reader returning int or unsigned short, `p[1] | p[0] << 8` order, indexed form, a named entry
pointer, and the stb_truetype first/count spelling (much further off).
