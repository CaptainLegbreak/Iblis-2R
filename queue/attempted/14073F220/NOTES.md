
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:42:09

# 0x14073F220 (lane 3, 2r-djd1)

Protobuf serialize-to-array: hasbit 0 -> field 1 (int at +0x20) via 0x140719C70; hasbit 1 -> field 2
(+0x18) via 0x140713C40; then unknown fields (+0x08) via 0x140A6CCA0 as a tail call.

candidate.cpp matches every instruction and the size (102) except register choice: the original keeps the
output cursor in r8 for the whole function (`mov r8,rdx` hoisted above the first branch, call results moved
to r8, `mov rdx,r8` before the tail call). Ours keeps it in rdx and copies to r8 inside each branch.
First test needs `(unsigned char)nFlags & 1` (test byte [rcx+0x10],1) and the second
`(unsigned char)(nFlags >> 1) & 1` (shr eax,1; test al,1). Tried HasBit helper, ternary/early return,
local copy of the cursor. Looks like register allocation under PGO/LTCG.
