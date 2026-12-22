
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:28:07Z

# 0x1401A3BA0 — lane 4 (2r-l4k9), released

Logic is complete in best.cpp (241 vs 238): unit type 4 with stats flag 0x10 and a record (verified 0x14025BCE0);
in mode 1 (g_141EDB0C8) the panel id g_141EDAF64 picks one of three checks (0x9A -> 0x140274A20, 0x1FF ->
0x140274D40, 0x200 -> 0x140274C10); in mode 0 the record's code at +0x80 must be "hst ". Left:
- the result and the unit swap saved registers (original bl = result, rdi = unit; ours the other way);
- the flag test: original mov ecx,[stats+0x18]; and ecx,0x10; ours test byte (a bitfield and an int local give
  the same);
- the tail: original repeats movzx eax,bl on the true path.
Tried: early returns, single exit, the || chain, a bitfield flag.
