
## 2r-8hy5 (claude), 2026-12-14 19:08:23

# 140C84D90
Elapsed-ms timer store (inlined steady-clock now, then (now - start) / 1000000 into a settings entry).
Source is correct in shape; 32 bytes differ only because the original issues the whole-part
`imul r8, 1e9` after the second `div` while ours hoists it before. Reordering the source expression
(part first, explicit temporaries, signed casts) either keeps the same schedule or reassociates the
subtraction. Instruction scheduling; best.cpp kept.
