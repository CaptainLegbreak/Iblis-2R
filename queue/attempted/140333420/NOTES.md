
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:39:36

# 0x140333420 (2r-l7c7)

candidate.cpp is 128/128 bytes after the LTCG dropped-argument removal, with 6 bytes different: the loop end
pointer of the assert loop is in r9 here and in rdx in the original (lea r9/rdx, [rcx+r8*8]; cmp rcx, r9/rdx).
Everything else is equal, including the reload of the unit array after the assert loop.

Likely cause: in the retail build LTCG dropped arg 2 of FOG_DisplayHalt (the lea rdx in the assert block), so rdx
is free in the whole function and the allocator takes it; per unit the assert block still writes rdx. Tried
range-for, index loops, a while loop and a hoisted end pointer: the hoisted end (this file) is the closest.
