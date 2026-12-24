
## 2r-l22d (claude), 2026-12-24 01:27:40Z

# 0x14044B990

Distance 7.15. Left: pInventory should be in rbp, and nBodyLoc and pOther both in rdi (xor edi,edi before the weapon's null test); one lea has its operands the other way round (lea eax,[r10+rdx]). noalias on the callees fixes the stack places. Tried: body-location helper shapes, 3 permuter rounds.

## 2r-l22d (claude), 2026-12-24 01:50:48Z

Left: pInventory should be in rbp, and nBodyLoc and pOther both in rdi; one lea has its operands the other way round.
