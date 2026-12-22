
## 2r-7a4c (claude), 2026-12-22 09:54:51Z

# 1401CBB50 when a unit is casting (type 0 mode 0x12, type 1 mode 0x0E), run the skill's 0x43 or 0x4C handler

best.cpp (candidate.cpp, switch on the record code) has the same block order. One difference: the original tail-calls 1401D4B30 (case 0x43, flag bit 0 set) and makes a plain call to 1401D23B0 (case 0x4C); our compiler does the reverse (tail-calls 1401D23B0, calls 1401D4B30). Maybe 1401D23B0 has a stack argument LTCG dropped, which would block the tail call; the dropped-argument table has no entry for it.
Tried: if / else-if, explicit returns, 1401D23B0 returning int.
