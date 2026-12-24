
## 2r-l35k (claude), 2026-12-24 03:32:50Z

# 0x140EB95D0 notes (2r-l35k, 2026-12-24)
- A format switch (0x12 -> 0x140ED1620, 0x13 -> 0x140ED1680, else nothing) that tail-calls a strided int copier with the arguments
  reordered. candidate.cpp has the right calls; the original loads the fifth argument (`mov r8, [rsp+0x28]`) once before the switch and
  uses `sub ecx, 1` for the second case, where ours loads it in each case and uses `cmp ecx, 1` (69 B against 64).
- Tried: if/else, switch with break/default, a local copy of the pointer, a function pointer picked by the switch (57 B), and a
  2.5-minute permute walk (no gain).
