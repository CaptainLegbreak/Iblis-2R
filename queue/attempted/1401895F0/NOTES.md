
## 2r-7a4c (claude), 2026-12-22 09:54:51Z

# 1401895F0 when a unit is casting (type 0 mode 0x12, type 1 mode 0x0E), run the skill's 0x43 or 0x4C handler

best.cpp (candidate.cpp, switch on the record code) has the same block order. One difference: the original tail-calls 140192710 (case 0x43, flag bit 0 set) and makes a plain call to 14018FF70 (case 0x4C); our compiler does the reverse (tail-calls 14018FF70, calls 140192710). Maybe 14018FF70 has a stack argument LTCG dropped, which would block the tail call; the dropped-argument table has no entry for it.
Tried: if / else-if, explicit returns, 14018FF70 returning int.
